# The Incredible Hulk (2008) — Xbox 360 to PS4

**Goal:** full-game port of the Xbox 360 version to PS4 homebrew, culminating in a purpose-built EBOOT/PKG and verified gameplay.

> **Truth today:** playable PS4 port is 0%. No Hulk EBOOT, PKG, console boot, or gameplay has been produced. Research and documentation are real progress, but are not a working port.

## Progress dashboard

| Workstream | Progress | State |
|---|---:|---|
| Repository documentation and AI handoff | 100% | Recorded |
| ReXGlue v0.10.0 platform source audit | 100% | Audit only; no port code |
| MSYS2 CLANG64 build failure diagnosis | 100% | Failure recorded; fix unverified |
| PS4 toolchain validation | 10% | Candidate identified; sample not built |
| ReXGlue PS4 platform layer | 0% | Not implemented |
| Xbox runtime/kernel services on PS4 | 0% | Not implemented |
| Xenos graphics on PS4 | 0% | Not implemented |
| PS4 audio, input, storage, saves | 0% | Not implemented |
| Hulk code generation and PS4 integration | 0% | Not demonstrated |
| Hulk EBOOT/PKG and full-game testing | 0% | Not started |

Percentages are workstream estimates, not a weighted overall score. **Playable-game progress remains 0%.**

## Actual target

The deliverable is the complete game, not a hello-world EBOOT, launcher, menu-only demo, or intro-only result. A complete result requires:
- PS4 executable and installable package.
- ReXGlue-derived runtime and required Xbox kernel/XAM services.
- Working Xenos graphics translation and PS4 presentation.
- Audio, controller, filesystem, saves, timing, threading.
- Boot and documented tests across the full game.

## Findings so far

1. Hulk upstream CMake requests the ReXGlue runtime and Xenos GPU plugin. It is not a PS4 port.
2. ReXGlue v0.10.0 currently selects Windows, Linux, and macOS platform families, not PS4.
3. ReXGlue UI/input paths use SDL desktop facilities; Linux UI requires X11-XCB and Wayland. POSIX filesystem code includes desktop assumptions.
4. Vulkan source exists, but this does not prove compatibility with the PS4 Vulkan loader, presentation, shaders, synchronization, or memory requirements.
5. The previous MSYS2 CLANG64 build configured but failed in FFmpeg with missing crtversion.h. The likely cause is MSVC CRT configuration being compiled with a MinGW-targeting Clang. No fix is verified.

## Continuation documents

- [Current status](docs/PROJECT_STATUS_2026-12-18.md)
- [ReXGlue PS4 source audit](docs/REXGLUE_PS4_PLATFORM_AUDIT.md)
- [Feasibility notes](docs/REXGLUE_PS4_FEASIBILITY.md)
- [Roadmap](docs/ROADMAP.md)
- [AI handoff and Claude prompt](docs/AI_HANDOFF_AND_CLAUDE_PROMPT.md)
- [Build and test notes](docs/BUILD_AND_TEST.md)

## Intended development environment

MSYS2 CLANG64, Python 3, Git for Windows/Git Bash, and Visual Studio Code. Do not install Visual Studio Build Tools just because the previous build failed. First isolate the dependency and prove whether a compatible CLANG64/MinGW configuration exists. If MSVC is genuinely required for a specific dependency, identify the exact component and smallest installation before asking the user.

## Engineering rules

- Preserve original game data; never commit game files, keys, credentials, or personal absolute paths.
- Separate host-toolchain validation from PS4-target validation.
- Never map PS4 to Linux just to bypass platform checks.
- Prefer small compile gates and source inspection before large downloads.
- Record exact commands, versions, logs, exit codes, changed paths, and commit hashes.
- Mark untested items NOT RUN, BLOCKED, or UNKNOWN.
- Use only legally obtained game data and documented interfaces.

## Definition of done

A sample EBOOT is not completion. Completion means the Hulk game itself boots on the target PS4 and passes documented full-game tests for levels, rendering, audio, input, saves, stability, and performance.
