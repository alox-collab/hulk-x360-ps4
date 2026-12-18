# AI handoff — Hulk Xbox 360 to PS4

This file is the durable source of truth for a new developer or AI assistant. It must remain useful if all chat history is deleted.

## 1. User's goal

Port the **complete Xbox 360 version of The Incredible Hulk (2008)** to PS4 homebrew, ultimately producing a carefully engineered EBOOT/PKG and verifying full gameplay.

The user does not want a hello-world EBOOT, launcher, menu-only demo, intro-only result, or generic inspection tool presented as the final result. Do not claim an EBOOT/PKG exists or that the game boots unless logs and console tests prove it.

User prefers Persian-language, concise, one-step-at-a-time instructions. Preferred development environment: MSYS2 CLANG64, Python 3, Git for Windows/Git Bash, Visual Studio Code. Avoid large Visual Studio Build Tools installation unless a specific dependency is proven to require it and the minimum components are identified first.

## 2. Truthful current status

**Playable PS4 port: 0%.** No Hulk EBOOT, PKG, PS4 boot or gameplay has been produced.

Completed research/documentation:
- README and roadmap rewritten around full-game PS4 goal.
- ReXGlue v0.10.0 platform-boundary source audit.
- Previous MSYS2 CLANG64 FFmpeg CRT build failure documented.
- Progress dashboard and this AI handoff / Claude prompt committed.

Not completed:
- No successful full ReXGlue build in tested Windows CLANG64 setup.
- No PS4 toolchain sample build evidenced.
- No PS4 platform target/runtime implementation.
- No PS4 Xenos graphics backend.
- No PS4 audio, input, storage, Xbox service integration.
- No Hulk code generation/link for PS4.
- No EBOOT/PKG, console boot or gameplay.

Percentages in README/status are workstream estimates only. Do not invent a weighted overall percentage.

## 3. Repositories

- User project: https://github.com/alox-collab/hulk-x360-ps4
- Hulk upstream: https://github.com/TekRantGaming/incredible-hulk-recompiled
- ReXGlue SDK: https://github.com/rexglue/rexglue-sdk
- PS4 toolchain candidate: OpenOrbis; verify current maintenance and documentation before relying on it.

Hulk upstream CMake requests the ReXGlue runtime and Xenos GPU plugin using:
    rexglue_setup_target(incredible_hulk GPU_PLUGINS xenos)

A PS4 compiler alone is not enough.

## 4. Source audit — exact ReXGlue paths

Read docs/REXGLUE_PS4_PLATFORM_AUDIT.md first. Important findings from ReXGlue v0.10.0:

| Path | Observed issue | Work required |
|---|---|---|
| CMakeLists.txt | Platform selection covers Windows/Linux/macOS; no PS4 identity | Add explicit PS4 toolchain/platform branch; do not pretend PS4 is Linux |
| include/rex/platform.h | Desktop/Android macros; unsupported target hits error | Add dedicated PS4 macro and audit conditional compilation |
| src/core/CMakeLists.txt | Selects Windows or POSIX implementation families | Add PS4-specific implementations where needed |
| src/core/filesystem_posix.cpp | Uses /proc/self/exe, XDG paths, passwd APIs and POSIX file APIs | Separate generic file operations from desktop executable/user-data paths; implement PS4 equivalents |
| src/ui/CMakeLists.txt | SDL window/context sources; Linux requires X11-XCB and Wayland | Exclude desktop UI initially; later add PS4 display/event/presentation lifecycle if needed |
| include/rex/ui/windowed_app_context_sdl.h | SDL desktop event loop | Keep out of initial headless PS4 slice |
| include/rex/ui/window_sdl.h | SDL desktop window implementation | Keep out of initial headless PS4 slice |
| src/input/CMakeLists.txt | SDL input driver; Windows also XInput | Add PS4-native controller input; avoid desktop SDL driver in console target |
| src/audio/CMakeLists.txt | SDL3/FFmpeg audio dependencies and XMA-related logic | Separate XMA decode from desktop output; add PS4 audio output |
| src/system/CMakeLists.txt | Builds Xbox runtime and links SDL3/graphics dependencies | Separate guest Xbox emulation from host PS4 services; build minimal dependency slice |
| src/kernel/CMakeLists.txt | Xbox kernel/XAM service sources | Inventory title-required imports and validate each service |
| src/graphics/plugin_main.cpp | Plugin factory selects D3D12 or Vulkan | Verify PS4 loader/device/surface/shader support before adapting Vulkan |
| Hulk upstream CMakeLists.txt | Requests GPU_PLUGINS xenos | Requires PS4-compatible runtime and Xenos renderer, not just linker changes |

These findings do not mean every file must be rewritten wholesale. Trace actual target dependencies and required symbols before editing.

## 5. Previous Windows build failure

Observed environment:
- MSYS2 CLANG64
- Clang 23.1.5, target x86_64-w64-windows-gnu
- CMake 4.4.5
- Ninja 1.13.2

Command:
    cmake --build out/build/win-amd64 --config Release --parallel 4

Failure:
    fatal error: 'crtversion.h' file not found

Leading diagnosis: bundled FFmpeg config selected MSVC CRT (HAVE_LIBC_MSVCRT=1) but active compiler targets MinGW/Windows GNU. No fix has been validated. Inspect FFmpeg configuration generation and compiler target before changing third-party macros.

Respect the user's disk-space constraint. First investigate a proper CLANG64/MinGW FFmpeg config or isolate the exact dependency requirement. Do not immediately request Visual Studio installation.

## 6. User's local game dump observations

Previous local inspection reported:
- default.xex
- data/xen
- ARC data
- localized content and movie folders
- approximately 282 files
- Title ID 534507F1

Not independently revalidated in this update. Do not publish local absolute paths or commit proprietary game files. Use local variables and metadata-only reports.

## 7. Recommended sequence

1. Revalidate exact local tool versions and checkout commits.
2. Reproduce FFmpeg CRT error with a minimal test; inspect generated FFmpeg config.
3. Verify current maintained PS4 homebrew toolchain and build its smallest official sample.
4. Create explicit PS4 CMake/platform identity in a fork/branch; initially exclude desktop UI, SDL input/audio and GPU plugin.
5. Trace and build smallest core/runtime slice required by generated PPC code.
6. Implement required PS4 OS services.
7. Port/integrate Xenos graphics and validate small test scenes.
8. Add audio, input, storage, saves and title-specific Xbox services.
9. Generate/link Hulk game code, create EBOOT/PKG, and test actual full-game progression.

For each step, explain what it proves and what it does not prove.

## 8. Required reporting for every change

Report exact files changed, reason, commands, actual exit codes/logs, target architecture, tests passed/failed/not run, remaining blockers, and commit SHA. Never claim final build unless the EBOOT/PKG is generated and target console boot/gameplay is actually tested.

## 9. Claude task prompt

Copy the prompt below into Claude after giving it access to this repository.

---

You are taking over an engineering project to port the **complete Xbox 360 version of The Incredible Hulk (2008)** to PS4 homebrew, culminating in a working EBOOT/PKG and full-game validation.

Read first:
1. README.md
2. docs/PROJECT_STATUS_2026-12-18.md
3. docs/REXGLUE_PS4_PLATFORM_AUDIT.md
4. docs/REXGLUE_PS4_FEASIBILITY.md
5. docs/ROADMAP.md
6. docs/AI_HANDOFF_AND_CLAUDE_PROMPT.md

Repositories:
- https://github.com/alox-collab/hulk-x360-ps4
- https://github.com/TekRantGaming/incredible-hulk-recompiled
- https://github.com/rexglue/rexglue-sdk

### Non-negotiable facts
Playable PS4 port is 0%. No Hulk EBOOT, PKG, console boot or gameplay exists. The ReXGlue v0.10.0 audit is source research only. A hello-world EBOOT is not the game. Do not claim full-game support based on a menu or intro.

### User environment
Preferred tools: MSYS2 CLANG64, Python 3, Git Bash/Git for Windows, VS Code. Avoid Visual Studio Build Tools unless a specific dependency is proven to require it and minimum components are identified. Prior CLANG64 build failed in FFmpeg with missing crtversion.h; likely MSVC CRT config versus MinGW-targeting Clang. Reproduce minimally before proposing a large installation.

### First assignment — source audit, not a giant build
1. Inspect exact Hulk and ReXGlue commits, tags, submodule revisions.
2. Trace CMake dependency graph from Hulk rexglue_setup_target(... GPU_PLUGINS xenos) through runtime and GPU plugin.
3. Identify the smallest generated PPC/guest-memory/dispatch/kernel subset that can compile without SDL desktop UI, desktop input/audio, D3D12, X11 or Wayland.
4. For every PS4 service gap, list exact source/header paths, current abstraction, missing API and proposed narrow adapter files.
5. Verify current PS4 homebrew toolchain status. Record target triple, C++ standard/library support, compiler, linker, SDK headers/stubs and packaging flow. Do not assume OpenOrbis is still the best maintained option without checking.
6. Evaluate Xenos Vulkan backend only after checking actual PS4 loader, presentation/surface, shader compiler, synchronization, memory and extension requirements.
7. Reproduce FFmpeg crtversion.h failure minimally and find smallest ABI-correct fix.
8. Produce phased plan with compile gates and tests.

### Editing constraints
- Never overwrite game data.
- Never commit proprietary game files, keys, credentials or user absolute paths.
- Do not add exploit, DRM bypass, protected-key extraction or security-circumvention code.
- Work on a clearly named branch, with small reviewable commits.
- Explain intended file changes before editing.
- Give exact commands, logs and exit codes after edits.
- Update README, roadmap, status and handoff after milestones.
- Keep unverified work NOT RUN / BLOCKED / UNKNOWN.
- Investigate uncertainty; do not invent facts.

### First deliverables
A. docs/CLAUDE_SOURCE_AUDIT.md with exact commit hashes, source paths, dependency graph and minimal port slice.
B. Machine-readable progress file (JSON or YAML) consistent with README/status.
C. Three smallest experiments ranked by information gained per download/build cost.
D. Concise Persian report and only one next local action if needed.

Do not attempt an unreviewed full port in one patch. Work incrementally toward the complete game.
