# Project status — 2026-12-18

## Repository state

The public repository describes a standalone Xbox 360 inspection and compatibility-research toolchain. Its stated phase is research and architecture. The current documented CLI includes `--version` and read-only `--inventory <directory>`.

## Verified project goals

- ISO and extracted-directory management.
- Read-only file inventory.
- Hashing and structured reports.
- Bounded XEX metadata inspection.
- Archive candidate identification.
- Separation of desktop inspection from future PS4 feasibility work.

## External development notes (not repository build evidence)

A separate local investigation previously established the following environment facts:

- The local game dump was reported to contain `default.xex`, data directories, localized content, movie directories, and approximately 282 files.
- The extracted game's Title ID was identified as `534507F1`.
- ReXGlue SDK v0.10.0 was cloned locally for evaluation.
- MSYS2 CLANG64 provided Clang 23.1.5, CMake, and Ninja.
- A tiny standalone D3D12 header/link test compiled successfully against MSYS2 libraries.

These observations are **not** proof that this repository builds, that ReXGlue builds, that the game has been recompiled, or that any output runs on PS4. They should be revalidated before being promoted to release claims.

## Not demonstrated

- Complete project build and test pass.
- Full game XEX analysis or code generation.
- ReXGlue SDK integration into this repository.
- Xbox 360 graphics/runtime compatibility on PS4.
- PS4 executable (EBOOT), PKG, installation, boot, or gameplay.
- Audio, controller, save, performance, or full-level compatibility on PS4.

## Evidence rule

For each claimed result, record host OS, compiler version, exact command, exit code, relevant log, and date. Keep unverified items marked `NOT RUN` or `UNKNOWN`.

## Update — 2026-12-18: external ReXGlue SDK evaluation

A local build attempt was made in a separate checkout of the ReXGlue SDK used to assess the PS4 feasibility track. This is external investigation evidence, not a build of this repository.

### Observed result

- CMake configuration/generation completed successfully for the Windows x64 target.
- Environment: Windows host, MSYS2 CLANG64, Clang 23.1.5 targeting `x86_64-w64-windows-gnu`, CMake 4.4.5, Ninja 1.13.2.
- Build command: `cmake --build out/build/win-amd64 --config Release --parallel 4`.
- Build stopped while compiling the bundled FFmpeg `libavutil` sources with: `fatal error: 'crtversion.h' file not found`.
- Investigation indicates the checked-in FFmpeg Windows configuration selects an MSVC CRT path (`HAVE_LIBC_MSVCRT=1`), while the active compiler targets MinGW/Windows GNU. This is the current leading explanation; no source workaround has been applied or validated.

### Impact and next action

- ReXGlue SDK build: **BLOCKED / NOT BUILT** in the tested CLANG64 configuration.
- This repository's own build and tests: **NOT RUN** as part of this investigation.
- No game recompilation, EBOOT, PKG, PS4 installation, boot, or gameplay has been produced or demonstrated.
- Next step is to use a supported MSVC toolchain for the SDK build, or independently validate a proper MinGW-specific FFmpeg configuration before changing third-party sources.

The local game-directory inventory and Title ID noted above remain user-reported/local observations, not repository test fixtures or proof of platform compatibility.

