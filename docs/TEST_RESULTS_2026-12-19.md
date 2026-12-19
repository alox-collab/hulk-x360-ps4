# XenonRecomp hardening: test results (2026-12-19)

Scope: patches in `tools/xenonrecomp-hardening/` against upstream XenonRecomp
(base `ddd128b`). All automated tests use **synthetic data only**. No
decryption, no decompression and no code loading was done on any game file.

## Windows / MSYS2 CLANG64 (run by the maintainer, real results)

| Step | Result |
|---|---|
| Phase 1 patches (6) applied | PASS |
| Phase 1 tests | PASS 5/5 after adding `#include <cstdlib>` to `xex_loader_synthetic_test.cpp` (a defect in the first package; fixed in a later package revision) |
| Phase 2 patches (4) applied on branch `hulk/phase2-analysis` | PASS |
| Phase 2 tests | PASS 7/7 |
| Patch 0005 (relax basic-compression size check) applied | PASS |
| Tests after 0005 | PASS 7/7 |

## XexReport on the retail Hulk `default.xex` (metadata only)

The tool reads headers only. It never decrypts, decompresses or loads.

- Before 0005: stage 1 PASS, stage 2 FAIL ("output smaller than declared image
  size"). Cause: the check was stricter than the loader, which sizes the image
  from the basic-compression block sums (here 21594112 vs declared 21626880,
  difference 32768). Fixed by 0005; overflow and size-limit checks kept.
- After 0005: stage 1 PASS, stage 2 PASS. 0 FAIL, 1 WARNING.

| Field | Value |
|---|---|
| Title ID | 534507F1 |
| Entry point / image base | 0x824C6710 / 0x82000000 |
| Original PE name | bruce.exe |
| Encryption / compression | normal / basic (5 blocks) |
| Imports | xam.xex 294, xboxkrnl.exe 343, total 637 |

WARNING: payload uses normal encryption. Anything beyond metadata needs a
maintainer decision. No code from the game has been read.

## Not done (UNKNOWN)

- No PS4 build or run of any kind. No EBOOT, PKG or PS4 test exists.
- `ps4-probe/hulk_probe.c` was compiled and run on Linux only.
- No ASan/UBSan run; no direct unit tests for `Recompiler::Analyse()`.
- The NORMAL-compression block bounds are code-reviewed, not fixture-tested.
