# Test evidence matrix

| Area | Required evidence | Current status |
|---|---|---|
| CMake configure | Clean configure log and exit code | NOT VERIFIED |
| Full build | Build log and exit code | NOT VERIFIED |
| Unit tests | CTest output | NOT VERIFIED |
| CLI version | Captured `--version` output | NOT VERIFIED |
| Directory inventory | Synthetic fixture and expected output | PARTIAL FEATURE DESCRIBED; execution not verified here |
| Symlink handling | Fixture proving links are skipped | DOCUMENTED; test not verified |
| Hashing | Known test vectors and large-file test | PLANNED |
| XEX metadata (synthetic) | Synthetic valid/invalid fixtures | PASS: `xex_preflight_test`, `xex_loader_synthetic_test`, `xex_report_test` on Windows MSYS2 (2026-12-19) |
| XEX metadata (real Hulk header) | `XexReport` output | PASS stage 1 and 2, metadata only; no decryption (see TEST_RESULTS) |
| XenonRecomp hardening patches | ctest on maintainer machine | PASS 7/7 (synthetic data) |
| Image bounds, Analyse CLI, Function::Analyze | ctest | PASS (same run) |
| ASan/UBSan, `Recompiler::Analyse()` unit tests | sanitizer run / unit tests | NOT RUN |
| PS4 hello_world (M0) | Build log, install, launch result | NOT RUN |
| PS4 hulk_probe (M1) | Log from console | NOT RUN |
| Archive identification | Signature fixtures and false-positive tests | PLANNED |
| PS4 runtime | Console test evidence | NOT DEMONSTRATED |

Update this table only when evidence is committed. Do not convert `NOT VERIFIED` into `PASS` based on a different project's build or a standalone compiler smoke test.
