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

## M0: OpenOrbis toolchain, build and run on a real PS4 (2026-12-20)

Host: Windows 10, MSYS2 CLANG64, clang/lld 23.1.5, OpenOrbis release `toolchain-llvm-18.tar.gz` (v0.5.4; SHA-256 checked against the release page).
Target: PS4 CUH-11xx, firmware 9.00, GoldHEN.

| Step | Result | Evidence |
|---|---|---|
| Compile and link `hello_world` with clang 23 | PASS | `make` exit 0, `eboot.bin` 1,211,200 bytes |
| Package `hello_world` (`PkgTool` via .NET 6 with `DOTNET_ROLL_FORWARD=Major`) | PASS | 6,619,136-byte PKG |
| Install `hello_world` on the PS4 | PASS | Home-menu tile and "Ready to use" notice (photo) |
| Run `hello_world` | UNKNOWN | Only the console's first-launch "Adjust display area" screen was seen. The sample may log only to a debug channel |
| Build, install and run `dialogs` sample | PASS (maintainer report) | The app started and showed its own Yes/No dialog ("Do you like OpenOrbis?", default focus on No). The maintainer remembers the second message as "User doesn't like OpenOrbis" (the No branch), then a black screen (the sample loops forever); left with the PS button. Photos show the install notice and the console's display-area prompt, not the dialogs |

Build notes:
- A source checkout of OpenOrbis is not enough: the release package supplies `lib/` (crt1.o, libc, libc++) and `include/c++/v1`.
- The sample Makefile knows only Linux and macOS. On MSYS2 pass `CC=clang CCX=clang++ LD=ld.lld CDIR=windows`.
- Copy `samples/_common` next to the sample (the sample includes `../../_common/log.h`).
- `PkgTool.Core` asks for .NET Core 3.0. `DOTNET_ROLL_FORWARD=Major` let it run on an installed .NET 6.

This proves the PS4 homebrew toolchain works on this PC and console. It says nothing about Hulk.
