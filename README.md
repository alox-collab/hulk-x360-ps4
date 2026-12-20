# The Incredible Hulk (2008) — Xbox 360 to PS4

**Goal:** full-game port of the Xbox 360 version to PS4 homebrew, culminating in a purpose-built EBOOT/PKG and verified gameplay.

> **Current status (2026-12-20):** playable PS4 port remains 0%. No Hulk EBOOT/PKG or full-game boot/gameplay has been produced. M0-M2 are complete; the maintainer reports successful PS4 runs of the synthetic M3 kernel-call test and G1 graphics experiment. These validate prototype milestones only, not a Hulk build.

## Latest PS4 proof

| Milestone | PS4 result | Measured result |
|---|---|---|
| M0 — OpenOrbis toolchain | **PASS** | Hello-world/dialog sample built, packaged, installed and ran on PS4 9.00 |
| M1 — hardware probe | **PASS** | 1.6 GHz CPU; no AVX2/FMA; 6 threads; direct memory and fixed guest mappings verified |
| M2 — synthetic recompile | **PASS, 12/12 checks** | XenonRecomp generated code ran synthetic guest memory, calls and big-endian operations |
| M3 — synthetic kernel call | **PASS, 15/15 checks** | 1,000,000 calls in 0.036 s: **36 ns/call**; previous 394 ns/call, about **10.9× faster** |
| G1 — CPU graphics and input | **PASS, 211 frames** | 59.9 FPS; average frame 16.68 ms, max 17.05 ms, zero frames over 20 ms; CPU fill 2.69 ms average / 3.58 ms max; 26 pad changes; Cross stopped frame 210 |

The M2/M3 values are synthetic test results, and M3 is a single-thread benchmark for one cheap kernel function. G1 is CPU-drawn `sceVideoOut` presentation: it confirms video output, controller input and vsync timing, but it is not GPU/Xenos rendering.

Both M3 and G1 PKGs rebuilt successfully with exit code 0. The M3 PKG hash prefix changed from `b91704d2…` to `87f59910…`. Raw console logs and package files are not committed.

## Progress dashboard

| Workstream | Progress | State |
|---|---:|---|
| Repository documentation and AI handoff | 100% | Recorded |
| ReXGlue v0.10.0 platform source audit | 100% | Audit only; no port code |
| MSYS2 CLANG64 build failure diagnosis | 100% | Failure recorded; fix unverified |
| XenonRecomp hardening patches (bounds checks, tests) | 100% | Done; 7/7 tests pass on Windows (synthetic data) |
| Read-only XEX metadata inspector (`XexReport`) | 100% | Done; real Hulk header passes both stages (metadata only) |
| PS4 toolchain validation (M0) | 100% | Done 2026-12-20: OpenOrbis built, packaged, installed and run on PS4 9.00 (sample app only; [results](docs/TEST_RESULTS_2026-12-19.md)) |
| PS4 hardware probe (M1) | 100% | Done 2026-12-20 (v0.4 on PS4 9.00): 1.6 GHz, no AVX2/FMA, 6 threads run in parallel, about 3.8 GiB direct memory allocated, fixed mappings work at `0x82000000` and six other 32-bit test addresses, clock id 4 (not 1) tracks real time. [Results](docs/TEST_RESULTS_2026-12-19.md) |
| Synthetic recompile test on PS4 (M2) | 100% | Done 2026-12-20: PowerPC test code converted by XenonRecomp ran correctly on PS4 9.00 (12 of 12 checks). Synthetic code only. [Results](docs/TEST_RESULTS_2026-12-21.md) |
| Xbox kernel compatibility layer (M3) | 3% | 22/887 kernel functions Partial, 0 XAM functions; host suite pass. PS4 synthetic test PASS, 15/15; guest-to-kernel call 36 ns/call on the synthetic single-thread path (394 ns before fast lookup). [Details](docs/M3_KERNEL_LAYER.md) |
| PS4 graphics experiment (G1) | 5% | PS4 PASS: 211 CPU-drawn frames at 59.9 FPS; average frame 16.68 ms, max 17.05 ms, zero frames over 20 ms; 26 pad changes and Cross stopped frame 210. No GPU rendering or Xenos path. [Details](docs/G1_GRAPHICS_EXPERIMENT.md) |
| ReXGlue PS4 platform layer | 0% | Not implemented |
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

Percentages describe implementation breadth, not test completion. A milestone can pass while the larger workstream remains at low implementation coverage.

## Latest verified and reported progress

- M0 (OpenOrbis sample), M1 (hardware probe), and M2 (synthetic recompile): PASS on PS4 9.00 as recorded in the test results.
- M3 synthetic kernel-call test: PASS, 15/15 checks. The PS4 log reports 1,000,000 single-thread calls in 0.036 s, or 36 ns/call, compared with the earlier reported 394 ns/call. This is a repeated cheap function, not a workload-wide benchmark.
- G1 first graphics experiment: PASS, 211 frames at 59.9 FPS; average frame time 16.68 ms, max 17.05 ms, zero frames above 20 ms, CPU fill average 2.69 ms. Pad input was read; Cross stopped the run. Raw mask mapping beyond the logged Cross bit is not confirmed.
- Both PS4 packages rebuilt with exit code 0. M3 package hash prefix changed from `b91704d2…` to `87f59910…`; raw logs and package files are not committed.
- Local host build and test at commit `6523e7a`: CMake 3.28.3 + GCC 13.3.0; all 3 CTest targets pass.

## Research and implementation history (see [test results](docs/TEST_RESULTS_2026-12-21.md))

- A second route was evaluated beside ReXGlue: upstream **XenonRecomp** (MIT). Hardening patches for it live in [`tools/xenonrecomp-hardening/`](tools/xenonrecomp-hardening/README.md). They were applied and tested on the maintainer's Windows 10 / MSYS2 CLANG64 machine: **7/7 tests pass**, using synthetic data only.
- `XexReport` reads XEX metadata only. On the real retail `default.xex` it reports title `534507F1`, entry `0x824C6710`, base `0x82000000`, normal encryption, basic compression, 637 import records (`xam.xex` 294, `xboxkrnl.exe` 343). Both structural stages PASS. This found and fixed one over-strict check (patch 0005).
- **Decryption policy:** this project implements no decryption and does not run the real game code through any loader. The real payload is encrypted, so the code inside is still unseen. A maintainer decision is open: see [status](docs/PROJECT_STATUS_2026-12-19.md).
- Remaining work: more kernel/XAM compatibility, PS4-native runtime services, a Xenos graphics path, audio/input/storage/saves, full title integration, and full-game testing. Xenos graphics feasibility remains UNKNOWN.

## Repository layout

| Path | Contents |
|---|---|
| `src/`, `include/`, `tests/` | Windows-native inspector (read-only inventory); no game data is read or stored |
| `tools/xenonrecomp-hardening/` | XenonRecomp patch sets (phases 1-3), scripts, `XexReport`, `ps4-probe/hulk_probe.c`, reports |
| `tools/ps4-m0/` | Read-only host check for PS4 milestone M0 |
| `tools/ps4-m1/` | `hulk_probe_ps4` (PS4 hardware probe) and a script that builds its project from a pristine OpenOrbis sample |
| `docs/` | Status, roadmap, test results, audits, M0 guide, AI handoff |

## Test environment (maintainer)

Windows 10 22H2, MSYS2 CLANG64 (CMake, Ninja, Clang). Target console: PS4 CUH-11xx on firmware 9.00 with GoldHEN (9.00 is in GoldHEN's published list of supported firmware). Free tools only. Personal-use research; no game files, keys or console identifiers are stored in this repository.

## Findings so far

1. Hulk upstream CMake requests the ReXGlue runtime and Xenos GPU plugin. It is not a PS4 port.
2. ReXGlue v0.10.0 currently selects Windows, Linux, and macOS platform families, not PS4.
3. ReXGlue UI/input paths use SDL desktop facilities; Linux UI requires X11-XCB and Wayland. POSIX filesystem code includes desktop assumptions.
4. Vulkan source exists, but this does not prove compatibility with the PS4 Vulkan loader, presentation, shaders, synchronization, or memory requirements.
5. The previous MSYS2 CLANG64 build configured but failed in FFmpeg with missing crtversion.h. The likely cause is MSVC CRT configuration being compiled with a MinGW-targeting Clang. No fix is verified.

## Status and continuation documents

- [Current project status](docs/project-status.md)
- [Test results (2026-12-20 / 2026-12-21)](docs/TEST_RESULTS_2026-12-21.md)
- [M3 kernel layer](docs/M3_KERNEL_LAYER.md)
- [G1 graphics experiment](docs/G1_GRAPHICS_EXPERIMENT.md)
- [Roadmap](docs/ROADMAP.md)
- [Earlier status (2026-12-19)](docs/PROJECT_STATUS_2026-12-19.md)
- [Earlier test results (2026-12-19)](docs/TEST_RESULTS_2026-12-19.md)
- [M0 guide: OpenOrbis hello_world](docs/M0_OPENORBIS_GUIDE.md)
- [XenonRecomp hardening tools](tools/xenonrecomp-hardening/README.md)
- [PS4 toolchain and milestones M0-M3](tools/xenonrecomp-hardening/phase2/docs/PS4_TOOLCHAIN_AND_MILESTONES.md)
- [Status 2026-12-18 (earlier)](docs/PROJECT_STATUS_2026-12-18.md)
- [ReXGlue PS4 source audit](docs/REXGLUE_PS4_PLATFORM_AUDIT.md)
- [Feasibility notes](docs/REXGLUE_PS4_FEASIBILITY.md)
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
