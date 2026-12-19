# XenonRecomp hardening: engineering report

Baseline: upstream hedge-dev/XenonRecomp commit `ddd128b`. Date of work: 2026-12-18/19.
Rule used throughout: nothing here was applied to the user's MSYS2 machine, no game file was ever opened,
no decryption code was written or changed. "Sandbox" = my Linux container. "Windows/MSYS2" = not run by me.

## 1. Verified facts
Verified by me (sandbox, read-only upstream clone at `ddd128b`):
- `Image::Find(address)` upstream has no bounds check (`std::prev(upper_bound)` on a possibly-begin iterator, no size or null check).
- Unchecked `Find` uses: `ReadTable` (5 calls), `.pdata` dereference in `Recompiler::Analyse`, `Recompiler::Recompile(fn)`, import thunk in `Xex2LoadImage`.
- `Xex2LoadImage` upstream reads `securityOffset`/`imageSize` before validating anything; subtracts `dataSize - headerSize` unchecked;
  casts PE headers from decompressed data unchecked; passes the 8-byte non-terminated PE section name to a `string_view` constructor (over-read);
  walks the NORMAL-compression block chain without bounds; indexes `fileFormatInfo`/imports from unvalidated sizes.
- `XenonAnalyse`: `SearchMask` reads `src[i+c]` past the buffer end and asserts `size % 4 == 0`; `ScanTable` reads up to 31 words before the match (can start before the section); the usage path and unreadable input returned exit code 0.
- `ElfLoadImage` trusts all header offsets; `ParseImage` reads 4 bytes without a size check.
- Optional-header size rule cross-checked with Free60 (https://free60.org/System-Software/Formats/XEX/): low byte 0x01 = value inline; 0xFF = data holds its own size; any other low byte = size in DWORDs.
  Free60 does not state 0x00; upstream `getOptHeaderPtr` treats 0x00 as inline, and the known entry-point key 0x00010100 is inline. Sizes agree with known keys: 0x40006 = 6 DWORDs (24 bytes), 0x18002 = 2 DWORDs (8 bytes).
- The 1 GiB image cap, 8 MiB header cap and 512 optional-header cap are POLICY limits chosen by this project, not format rules (all XEX fields are 32 bit). They are configurable via `Xex2PreflightLimits`.
Supplied by the user (NOT verified by me): the local state described in the task (Find(address) hardened; overload declared but not implemented; `-march=x86-64`; existing `image_find_test.cpp`; user edits in `XenonAnalyse/main.cpp`, `XenonRecomp/recompiler.cpp`, `image.cpp/.h`, `xex.h`, tests CMake). The Hulk numbers (entry 0x824C6710, base 0x82000000, 637 imports, normal encryption/basic compression) are the user's preliminary values and are UNVERIFIED by me.

### Update 2026-12-19: facts from the maintainer's real tree (pasted `git diff`, source only)
- Verified from the paste: the working tree uses CRLF line endings on every file (`core.autocrlf` unset), repository blobs are LF. That is why LF patches failed (1/6 OK).
- Real edits are 66 added / 6 removed lines in 6 files (`XenonAnalyse/main.cpp`, `XenonRecomp/recompiler.cpp`, `XenonTests/CMakeLists.txt`, `XenonUtils/image.cpp`, `image.h`, `xex.h`). `xex.cpp` is NOT edited (line endings only).
- I reconstructed that exact state in the sandbox (its stats match the paste exactly) and built the `user-state-crlf` set against it.
- BUG in the maintainer's tree, found by review: the new guards in `Recompiler::Recompile(fn)` call `println(...)`, which appends to the generated-code buffer `out` (see `recompiler.h`), not the console. An error would inject `Error: ...` text into the generated C++ file. The merged patch uses `fmt::println` instead.
- Maintainer's exit-code contract adopted: `XenonAnalyse` returns 1 for missing/empty/invalid input (my earlier code 2 was dropped); 3 stays for output write failure.
- The maintainer's `xex.h` static_asserts (`sizeof(Xex2SecurityInfo) == 388` etc.) agree with the sizes my preflight uses.

## 2. Source changes completed (6 patches, file-disjoint)
1. `XenonUtils/image.h/.cpp`: `Find(address)` kept exactly as the user's hardened version; new `Find(address, length)` (rejects length 0, before first section, gaps, offset >= size, null data, length > size-offset without overflow, ranges crossing sections). `ParseImage` returns empty for null/size<4. ELF loader validates header, table extents, string table, section contents, name termination.
2. `XenonUtils/xex.cpp`, new `xex_preflight.{h,cpp}`, `XenonUtils/CMakeLists.txt`:
   - Stage 1 (header): magic, headerSize, headerCount, option table, security block extent, imageSize, every optional-header payload extent.
   - Stage 2 (still metadata only): file-format descriptor (known encryption/compression values only), BASIC compression table (count, sums with 64-bit math, payload and image-size consistency), NONE (image <= payload), NORMAL (descriptor size), import library table (string table, names, library records, descriptor counts).
   - Loader: both stages run FIRST, before any key/decrypt/decompress code. Added: NORMAL-compression block/chunk bounds, null/short result check, DOS/NT/section-table bounds, section extent check, bounded section name, import thunk `Find(addr, 4)` + null check.
   - The AES/LZX code is unchanged.
3. `XenonAnalyse/main.cpp`: `ReadTable` returns bool with complete code and table range checks; `SearchMask` pattern must fit; `ScanTable` limited to words that exist; exit codes: 1 usage/missing/empty, 2 invalid image, 3 output failure; output stream errors checked.
4. `XenonRecomp/recompiler.cpp`: missing `.pdata` is a warning; `Recompile(fn)` rejects size 0, size%4, address overflow, ranges not inside one section; first-instruction `data - 1` read guarded.
5. `XenonTests/CMakeLists.txt`: one executable per `*_test.cpp`, CTest, `-march=x86-64`.
6. New synthetic tests: `image_find_range_test`, `xex_preflight_test`, `xex_loader_synthetic_test`, `analyse_cli_test`. The loader test builds fully unencrypted fixtures and its fixture builder aborts if asked for encryption type 1.

## 3. Tests actually run
All in the Linux sandbox, Ubuntu clang version 18.1.3 (1ubuntu1), upstream `ddd128b` + patches, synthetic data only:
- Configure + build (Debug) of everything; Release build; repeated on a simulated "your local state" tree using the local-aware set.
- `ctest --test-dir XenonTests` in each of those.
- valgrind (memcheck, no leak check) on the four test binaries.
- Mutation checks: removing the Find length check, preflight security-extent check, section extent check (tests FAIL), NT-header bound, import descriptor check, BASIC zero-fill cap (test binary SEGFAULTS, i.e. caught).
- Script dry-run/apply behaviour on a pristine tree and on a simulation of the maintainer's real tree (CRLF working files + their 66-line edit set): LF sets fail like on the real machine (1/6), `user-state-crlf` 6/6, apply keeps CRLF endings, build and 4/4 tests pass.

## 4. Exact test results (sandbox)
```
1/4 analyse_cli_test ............ Passed
2/4 image_find_range_test ....... Passed
3/4 xex_loader_synthetic_test ... Passed
4/4 xex_preflight_test .......... Passed
100% tests passed, 0 tests failed out of 4
```
Binary outputs: `PASS: XenonAnalyse CLI error-handling tests (synthetic inputs)`, `PASS: Image::Find range tests`, `PASS: XEX loader synthetic tests (unencrypted fixtures only)`, `PASS: XEX preflight tests (synthetic data only)`.
valgrind: exit 0 for all four. Scripts: pristine tree: upstream set 6/6 clean, apply + build + ctest pass. Simulated real user tree (CRLF): `user-state-crlf` 6/6, `user-state-lf` and `upstream` 1/6 (same pattern the maintainer saw on the real machine), apply + build + ctest pass.

## 5. Tests NOT run
- Anything on Windows or MSYS2 (clang 23.1.5 CLANG64). In particular `analyse_cli_test` uses `std::system` with cmd.exe quoting (extra outer quote pair added for `_WIN32`); this is untested on Windows.
- ASan/UBSan (gcc cannot compile upstream `xbox.h`; clang sanitizer runtime unavailable here). valgrind was used instead.
- The user's real tree (I cannot see it), the user's real `image_find_test.cpp`, real `XenonAnalyse`/`recompiler.cpp` edits.
- Any real XEX, ISO, ARC. Any real Hulk analysis. A valid NORMAL-compressed synthetic fixture (needs a correct SHA-1/LZX stream), so the new NORMAL block/chunk bound checks beyond the descriptor are covered only by code review, not by a test.
- `Recompile(fn)`, `.pdata` and `ReadTable` multi-section behaviour: no dedicated unit test (needs a Recompiler harness). Covered by build only.
- Real XEX false-positive risk: UNKNOWN whether a genuine retail header passes every new check (e.g. the 1 GiB cap, security block after the option table, section extents). This is a policy risk, not a proven problem.

## 6. Known limitations
- A successful build of XenonRecomp is not a Hulk port. Synthetic XEX tests are not a real-game test. No EBOOT, PKG or PS4 build exists.
- Stage checks are structural; they cannot prove a file is a valid XEX.
- Policy limits can reject unusual but legitimate files; they are configurable (`Xex2PreflightLimits`) but the loader currently uses the defaults.
- `Xex2LoadImage` still contains the upstream decryption path, which this work did not touch. Using it on a real XEX is the maintainer's separate decision.

## 7. Remaining XEX loader validation gaps
- Content after decryption/decompression is checked only structurally (DOS/NT/section table/section extents). Not validated: PE optional-header semantics, relocations, TLS/export directories, section overlap, `SizeOfImage` vs `imageSize`.
- LZX: `windowSize` is not validated by us (delegated to libmspack); decompressed size is trusted as `imageSize`.
- NORMAL compression: block/chunk bound checks added but untested with a valid stream. SHA-1 block hash verification is upstream behaviour and unchanged.
- Import records: `names->find(ordinal)` is safe, but thunk contents and ordinals are trusted; `descriptors[im].firstThunk` is checked only for lying in a section.
- Patch (delta) XEX files (`XEX_COMPRESSION_DELTA`) are now rejected rather than mishandled.
- `Recompiler::Analyse()` (recompiler.cpp ~L200-250) still reads `*(uint32_t*)data` when a section size is not a multiple of 4, and advances by `fnSymbol->size` / `invalidInstr->second` / `fn.size` without checking size 0 or overrun; `Function::Analyze` bounds are unreviewed. Not patched.
- `Recompiler::Recompile` per-instruction code (the huge opcode switch) was not audited line by line.
- `XenonUtils/xex_patcher.cpp` and `xdbf_wrapper.cpp` were not reviewed.

## 8. Windows/MSYS2 integration instructions
See `INTEGRATION_GUIDE.md`. Short form, from your XenonRecomp folder:
```
bash /path/to/hulk-xenonrecomp-hardening/scripts/check-patches.sh        # read-only
bash /path/to/hulk-xenonrecomp-hardening/scripts/apply-patches.sh --set <upstream|local-aware>
bash /path/to/hulk-xenonrecomp-hardening/scripts/test.sh
```

## 9. Next steps toward a first Hulk analysis (no PS4 claims)
1. Run check/apply/test on MSYS2 and paste the output. GATE: 4/4 tests pass on Windows.
2. Maintainer decision on whether XenonRecomp's decrypting loader may be used on the real Hulk XEX. Without a yes, stop at metadata (the project's read-only inspector, a separate milestone).
3. If yes: run only `Xex2PreflightPayload` logic first (metadata only) to see whether the real header passes; fix policy limits if it fails.
4. Then XenonAnalyse on the real file, saving output locally; review the TOML for skipped-table warnings. Do not publish any generated output derived from game code.
5. Hand-grow function/jump-table lists, recompile, compile generated C++ on a capable machine.

## 10. What is still required for a real PS4 build
Everything below is missing today:
- A PS4 homebrew toolchain that runs on the maintainer's setup (ps4-kit needs Linux; the maintainer rejects WSL/VMs) and a verified exploit/loader route for firmware 9.00 (GoldHEN support for 9.00 is unverified by me).
- A PS4 platform layer: GPU (Xenos to GNM/Vulkan-like), audio, input, filesystem, threading, memory (Jaguar, no AVX2).
- A complete, compiling Hulk recompilation and a runtime library compatible with it.
- A first PS4-side milestone such as a homebrew "hello world" logging to a file, tested on the actual console. No EBOOT or PKG exists.
