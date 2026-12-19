# Phase 2: analysis hardening, safe XEX inspection, PS4 groundwork

Prepared 2026-12-19. Base: your tree with the phase-1 hardening package applied (not yet confirmed by you on Windows).
Nothing here was applied to your machine. All test results are Linux SANDBOX results on synthetic data. No game file was opened.
No PS4 package, EBOOT or port exists.

## 1. Recompiler::Analyse() and Function::Analyze: what was unsafe (verified by reading the code, upstream `ddd128b`)
| # | Location | Problem | Effect |
|---|---|---|---|
| 1 | `Analyse()` symbol step `data += fnSymbol->size` | size 0 never advances | infinite loop. Real trigger: a `.pdata` entry with `FunctionLength` 0 (padding) or a configured function with size 0 |
| 2 | same, `invalidInstructions` step | step 0 from TOML | infinite loop |
| 3 | same | step larger than the section or not a multiple of 4 | pointer leaves the buffer; later `*(uint32_t*)data` reads outside it |
| 4 | both scan loops | `*(uint32_t*)data` when `section.size % 4 != 0` | reads up to 3 bytes past the section |
| 5 | `Function::Analyze` loop `data <= dataEnd` | visits `dataEnd` itself | reads one word past the buffer |
| 6 | `Function::Analyze` first line | reads word 1 without checking `size >= 8`; no check for size 0/null | out-of-bounds read |
| 7 | `Function::Analyze` conditional branch | target before the function start wraps to a huge `size_t`; `RESTORE_DATA` then forms a pointer far outside the buffer | crash, hang or runaway memory |
| 8 | `Function::Analyze` | `assert(!PPC_BA)` only in Debug; Release treats an absolute branch as relative | wrong target followed |
| 9 | `Analyse()` | a `Function::Analyze` result with size 0 or beyond the section is used as the step | stall or overrun |
| 10 | `Analyse()` first scan | `address` not checked for 4-byte alignment | misaligned analysis start |
Fixes (patches 0001, 0002): all steps are forced to a positive multiple of 4 and clamped to the section; only whole words are read; the end-of-buffer visit now uses a local zero word (it keeps the original "end padding" behaviour without any out-of-bounds read); branch targets outside the buffer or before the function start are not followed; absolute branches are not followed; blocks are clamped to the buffer; zero-length `.pdata` entries and invalid configured functions are skipped with a warning.
Evidence (SANDBOX, synthetic PPC words, Linux, clang):
- Differential test, original vs patched `Function::Analyze`, 40,000 random functions whose branches all stay inside the buffer: 40,000 identical sizes (the original's over-read was modelled as a zero word, and sizes beyond the buffer were clamped to the buffer for the comparison).
- 60,000 random garbage buffers: the original crashed, hung or ran out of memory in 2 cases and returned a size beyond the buffer or not a multiple of 4 in thousands; the patched version never did. Results differ from the original only on branches that leave the buffer, which is the intended change.
- `function_analyze_test` (17 hand-written cases + 20,000 random buffers, exact-size heap buffers) passes, and is clean under valgrind.
NOT tested: `Recompiler::Analyse()` itself (no unit-test harness: the Recompiler is only built into the executable). Its fixes are covered by compilation and code review only.
Behaviour change to know about: functions that run to the very end of a section are now closed by the zero word and clamped, exactly as before except the size never exceeds the section.

## 2. Can the real Hulk `default.xex` pass the new checks?
UNKNOWN. I have not seen the file and must not decrypt it. What I can say:
- The values you reported (entry 0x824C6710, base 0x82000000, 294 + 343 = 637 import records, normal encryption, basic compression) are internally consistent and do not by themselves conflict with any check. They are unverified by me.
- Checks most likely to matter on a real file, and why they could fail: (a) stage 2 requires the basic-compression expanded total to be >= the declared image size and the compressed data total to fit in the payload; (b) the security block must lie after the option table and inside `headerSize`; (c) the import table must have the layout the loader assumes; (d) the 1 GiB image cap is my own policy value, a real title is far below it.
- If a check fails on the real file, that is information, not an attack on the file. The fix is to change the check (or make the limit configurable), never to skip security.
How to find out safely: build and run `XexReport` (section 3). It performs exactly the same structural checks, prints which pass, and never decrypts or loads anything.
Important: normal encryption means that XenonRecomp's loader (`Xex2LoadImage`) would decrypt the payload with its built-in key. That step is NOT part of this work and is your decision. `XexReport` is the way to keep working without it.

## 3. Safe XEX inspection workflow (new tool `XexReport`)
Read-only; no writes; does not call `Xex2LoadImage`; never reads the encrypted key or signature fields; does not print the media id or any absolute path.
```
cd ~/XenonRecomp
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-include stdlib.h" .
cmake --build . --parallel 4 --target XexReport
./XenonAnalyse/XexReport.exe "/path/to/default.xex" > ~/hulk-xex-report.txt
echo "exit code: $?"
cat ~/hulk-xex-report.txt
```
Exit codes: 0 structural checks pass; 1 cannot read / empty; 2 a check failed. Paste the report text back (it contains the file name, title id, entry point, base, sizes, import library names and counts; no keys). It also lists features XenonRecomp cannot handle: update/patch modules, delta compression, unknown encryption/compression, and flags that normal encryption would need decryption.
Limits: a structural report is not proof that the file is valid.

## 4. Missing components between the current codebase and a minimal PS4 homebrew test
Already done (sandbox/synthetic only): safer image/XEX/analysis code, a read-only inspector, synthetic tests.
Missing, in dependency order (none of these exist yet):
A. PS4 side (independent of the game): working toolchain on your Windows machine; a first homebrew that runs; a log channel to read results; knowledge of the real memory limits (see `hulk_probe`).
B. Recompiler pipeline (needs the decryption decision): decrypted/loaded image; TOML config (function list, switch tables from `XenonAnalyse`, `restgprlr/savegprlr/...` addresses); generated C++ files; the PPC context/runtime header. A full title produces a very large amount of generated C++; compile time and binary size on the target are UNKNOWN.
C. Runtime library (the largest block): guest memory model with big-endian access and the 32-bit guest address space; the Xbox kernel/XAM functions the title imports (637 import records reported by you, not all used); threading, TLS, exceptions/setjmp-longjmp; file system layer for the title's archives (the ARC format is UNKNOWN); a GPU path (Xenos command stream -> PS4 graphics API) and shader translation; audio (XMA decoding); input. The reference PC recompilation of this title (ReXGlue-based, D3D12 only, incomplete) is the closest available base; it has no PS4 backend.
D. Performance/memory fit: Jaguar ~1.6 GHz and no AVX2 (a base PS4 is much weaker than the PCs these projects were tested on); the PS4 memory available to a homebrew is UNKNOWN until measured.
E. Packaging and installation of the build on your console.
Realistic reading: A can be done now; B-D are each substantial and unstarted. A "launch" of the game is not near.

## 5-6. See `PS4_TOOLCHAIN_AND_MILESTONES.md`.

## What changed in the code (4 patches, file-disjoint; CRLF and LF sets)
0001 `XenonAnalyse/function.cpp`; 0002 `XenonRecomp/recompiler.cpp` (Analyse); 0003 `XenonAnalyse/xex_report.cpp` + `XenonAnalyse/CMakeLists.txt`; 0004 `XenonTests/CMakeLists.txt` + `function_analyze_test.cpp` + `xex_report_test.cpp`.

## Tests run (SANDBOX, Linux, clang 18.1.3, synthetic data)
- Build of everything; `ctest`: 6/6 pass (analyse_cli, function_analyze, image_find_range, xex_loader_synthetic, xex_preflight, xex_report).
- valgrind: no errors for function_analyze_test and xex_report_test (earlier four tests also clean).
- Simulation of your tree (CRLF, phase 1 applied, on a new branch): check 4/4, apply, build, 6/6 pass.
## Tests NOT run
Windows/MSYS2 (anything), `XexReport` on a real XEX, ASan/UBSan, `Recompiler::Analyse()` directly, any PS4 hardware, any OpenOrbis build.
