# XenonRecomp hardening and XEX inspection tools

Patches and helpers for upstream XenonRecomp (MIT, base `ddd128b`). Synthetic-data tests only. No decryption code, no game files.

| Folder | Contents |
|---|---|
| `phase1/` | 6 patches: image bounds, XEX preflight (metadata/bounds, before any crypto), `XenonAnalyse` reads, `Recompiler` guards, test architecture, tests. Sets: `upstream`, `user-state-lf`, `user-state-crlf`. |
| `phase2/` | 4 patches: `Function::Analyze` and `Recompiler::Analyse()` hardening, `XexReport` (read-only metadata report), tests. Also `ps4-probe/hulk_probe.c` and docs (analysis report, PS4 toolchain and milestones M0-M3). |
| `phase3/` | Patch 0005: relax the basic-compression size check (found by running `XexReport` on a real retail header). |

Known defect in the phase 1 package: `xex_loader_synthetic_test.cpp` needs `#include <cstdlib>` on MSYS2.
Apply order: phase1, phase2, phase3. Windows CRLF working trees need the `crlf` sets; a file added by a patch may be LF (check with `file`).

Results: `docs/TEST_RESULTS_2026-12-19.md`. Status: `docs/PROJECT_STATUS_2026-12-19.md`.
