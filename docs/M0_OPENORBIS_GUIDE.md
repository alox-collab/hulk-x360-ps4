# Milestone M0: build and run the OpenOrbis `hello_world` on the PS4

Status (2026-12-20): **NOT RUN.** Only the environment check script exists. It was run in a Linux sandbox, not yet on the maintainer's Windows machine.

Goal: prove that this PC can build a PS4 program and that the PS4 (firmware 9.00, GoldHEN) can run it. This proves the toolchain only. It says nothing about Hulk.

## What is public and what is not
- OpenOrbis PS4 Toolchain: public, free, works without the Sony SDK. GPLv3, bundled LLVM tools Apache 2.0. BETA. Source: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- The official Sony SDK is under NDA and is not used here.
- Do not copy OpenOrbis code into this repository (licence differs). Only install it and use it.

## Prerequisites (from the OpenOrbis README, retrieved 2026-12-19)
| Item | Note |
|---|---|
| Clang and LLD (LLVM) | Installed separately. The README names no version. Maintainer has MSYS2 clang 23.x. Whether that works is UNKNOWN until M0 runs. |
| Python 3 | The README says the scripts target 3.7.x. Newer 3.x is UNKNOWN. |
| .NET Core 3.0 runtime | Needed by LibOrbisPkg (creates `param.sfo` and the PKG). |
| `OO_PS4_TOOLCHAIN` | Environment variable pointing to the toolchain folder. The Windows installer sets it. |

## Steps
1. Run the read-only check: `bash tools/ps4-m0/check-m0-env.sh` (in MSYS2 CLANG64). Fix each FAIL row.
2. Install the toolchain (release zip or Windows installer from the project's Releases page). Open a NEW shell so the variable is visible. Run the check again.
3. Build the sample `samples/hello_world` following the sample's own instructions and `scripts/README.md` in the toolchain. Exact Windows commands are not published on the pages reviewed, so none are given here. Record the real commands you use.
4. Produce the PKG with the toolchain's own tools (`create-fself`, `create-gp4`, LibOrbisPkg). The maintainer also has third-party fake-PKG tools; whether they accept the output on 9.00 is UNKNOWN.
5. Install on the PS4 and run it. Record: success or failure, what was shown on screen, and any error code.

## Record the result (copy into `docs/TEST_RESULTS_*.md`)
- Host: Windows version, clang version, Python version, .NET runtime, toolchain version.
- Exact commands and their exit codes.
- Artifact names produced (never commit them if they contain console data).
- Console result: PASS / FAIL, with what happened.

## Not claimed
No PS4 artifact, PKG or run exists yet. Completing M0 would still not be a Hulk port.
