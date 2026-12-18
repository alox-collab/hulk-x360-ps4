# Project status — 2026-12-18

## Executive status

Goal: full-game port of Xbox 360 The Incredible Hulk (2008) to PS4, ending in a purpose-built EBOOT/PKG and verified gameplay.

**Playable PS4 port: 0%.** No Hulk EBOOT, PKG, console boot, or gameplay exists. Repository groundwork, a Windows build failure diagnosis, and ReXGlue source-level portability research are documented, but no game port is working.

## Progress dashboard

Percentages are estimates per workstream, not a weighted overall completion metric.

| Workstream | Progress | Evidence |
|---|---:|---|
| README, roadmap, AI handoff | 100% | Committed documentation |
| ReXGlue v0.10.0 source/platform audit | 100% | Source audit; no port code |
| MSYS2 CLANG64 failure diagnosis | 100% | Failure recorded; fix unverified |
| PS4 toolchain validation | 10% | Candidate identified; no sample build evidence |
| ReXGlue PS4 platform abstraction | 0% | Not implemented |
| Xbox kernel/XAM runtime on PS4 | 0% | Not implemented/validated |
| Xenos graphics on PS4 | 0% | Not implemented/validated |
| PS4 audio/input/storage/saves | 0% | Not implemented |
| Hulk code generation and PS4 integration | 0% | Not demonstrated |
| Hulk EBOOT/PKG, boot and full-game test | 0% | Not started |

## Repository baseline

This repository originally began as a read-only Xbox 360 inspection and feasibility-research project. The documented CLI includes --version and --inventory. Do not describe this repository as a functioning game port or a complete XEX recompiler.

## Local game-data observations (not revalidated in this update)

Previous local investigation reported:
- default.xex, data/xen, ARC data, localized folders and movie folders.
- Approximately 282 files.
- Title ID 534507F1.
These are local observations, not committed test fixtures or proof of compatibility. Do not publish the user's absolute local paths or game data.

## ReXGlue / Hulk findings

- ReXGlue SDK v0.10.0 was inspected.
- Hulk upstream CMake requests rexglue_setup_target(incredible_hulk GPU_PLUGINS xenos) and links the ReXGlue runtime.
- ReXGlue top-level CMake platform detection currently supports Windows, Linux and macOS families, not PS4.
- UI uses SDL desktop window/context code; Linux UI requires X11-XCB and Wayland. Input links SDL3. POSIX filesystem code includes desktop assumptions such as /proc/self/exe, XDG paths and passwd APIs.
- Vulkan and D3D12 renderer code exists, but this does not establish PS4 Vulkan loader, surface, shader, synchronization or memory compatibility.
- Hulk upstream desktop recompilation progress is not evidence of a PS4 build or complete-game support.

Detailed source evidence: [ReXGlue PS4 platform audit](REXGLUE_PS4_PLATFORM_AUDIT.md).

## Previous Windows/MSYS2 build attempt

Observed environment:
- MSYS2 CLANG64
- Clang 23.1.5 targeting x86_64-w64-windows-gnu
- CMake 4.4.5
- Ninja 1.13.2

Command:
    cmake --build out/build/win-amd64 --config Release --parallel 4

Failure:
    fatal error: 'crtversion.h' file not found

Leading diagnosis: bundled FFmpeg Windows configuration selected an MSVC CRT path (HAVE_LIBC_MSVCRT=1), while active compiler targets MinGW/Windows GNU. This is a plausible explanation from the include/config path, not a validated fix.

CMake configure/generate succeeded. Full SDK build did not. No workaround was tested. This is a Windows dependency/toolchain mismatch, not proof Visual Studio is the only route to PS4. Fixing it would not supply missing PS4 runtime, graphics, audio, input, storage, or title integration.

## Next actions

1. Revalidate exact local checkout commits and environment versions.
2. Reproduce FFmpeg CRT failure minimally; determine if proper CLANG64/MinGW config exists.
3. Independently validate the maintained PS4 homebrew toolchain with its smallest documented sample.
4. Create explicit PS4 target in a ReXGlue fork, excluding desktop UI, SDL input/audio and GPU initially.
5. Build a minimal diagnostic EBOOT from a small runtime slice.
6. Implement native PS4 services and Xenos graphics, then integrate Hulk-generated code.

## Evidence standard

Every result needs date, host OS, repository commit, compiler/linker/CMake/Ninja/Python/SDK versions, exact commands, exit code, relevant logs, artifact names/hashes, and whether it is host build, PS4 cross-build, console boot or gameplay.

Never promote NOT RUN, BLOCKED or UNKNOWN to PASS without evidence.

## Continuation

Start with [AI_HANDOFF_AND_CLAUDE_PROMPT.md](AI_HANDOFF_AND_CLAUDE_PROMPT.md), then read [REXGLUE_PS4_PLATFORM_AUDIT.md](REXGLUE_PS4_PLATFORM_AUDIT.md). Do not rely on deleted chat history.
