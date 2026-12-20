# Roadmap — full-game Hulk Xbox 360 to PS4

A checkbox is complete only when code and reproducible evidence exist.

## Phase 0 — project truth and handoff
- [x] Define full-game PS4 goal; distinguish it from a sample EBOOT.
- [x] Record MSYS2 CLANG64 / FFmpeg CRT failure.
- [x] Audit ReXGlue v0.10.0 platform boundaries.
- [x] Create durable AI handoff and Claude prompt.
- [x] Publish progress dashboard.
- [ ] Revalidate local environment versions and exact checkout commits.

## Phase 0b — XenonRecomp track (added 2026-12-19)
- [x] Harden upstream XenonRecomp loader/analyser with bounds checks (patch sets in `tools/xenonrecomp-hardening/`).
- [x] Tests on Windows MSYS2 CLANG64: 7/7 pass (synthetic data).
- [x] Read-only `XexReport`; real Hulk header passes metadata stages.
- [ ] Maintainer decision on decryption policy (A: never, B: user-supplied prepared file, C: upstream loader on own copy; not implemented here).
- [ ] Sanitizer run; unit tests for `Recompiler::Analyse()`.

## Phase 1 — host build reproducibility
- [ ] Record Windows, MSYS2 packages, Python, Git, VS Code, CMake, Ninja, Clang and LLD versions.
- [ ] Record exact Hulk and ReXGlue commits and submodule revisions.
- [ ] Reproduce ReXGlue configure/build from clean checkout.
- [ ] Isolate FFmpeg CRT failure in a minimal compile test.
- [ ] Determine whether supported CLANG64/MinGW FFmpeg configuration exists.
- [ ] If MSVC is unavoidable, document exact component and minimum install before requesting it.

## Phase 2 — PS4 toolchain validation
- [x] Toolchain chosen: OpenOrbis (public, no Sony SDK); guide in `docs/M0_OPENORBIS_GUIDE.md`.
- [ ] Verify current maintained PS4 homebrew toolchain, host support, target triple, compiler, linker, headers/stubs and packager.
- [x] Build its smallest documented sample (hello_world and dialogs built, packaged, installed; dialogs ran on PS4 9.00).
- [ ] Record artifact type and exact logs.
- [ ] State clearly that a sample proves toolchain only, not Hulk compatibility.

## Phase 3 — ReXGlue PS4 platform foundation
- [ ] Add dedicated PS4 platform identity and CMake toolchain.
- [ ] Separate platform-independent PPC generated code from desktop UI/host services.
- [ ] Exclude SDL desktop UI, X11/Wayland, D3D12 and desktop-only utilities from initial target.
- [ ] Implement/validate PS4 lifecycle, memory, threads, synchronization, timing, filesystem and logging as required.
- [ ] Build minimal diagnostic EBOOT from smallest compatible core slice.

## Phase 4 — Xbox runtime services
- [ ] Inventory Hulk-required imports/exports and Xbox kernel/XAM services.
- [ ] Classify each as implemented, partial, missing, or not required.
- [ ] Implement and test required guest memory, exceptions, threads, files, content and timing.
- [ ] Add synthetic unit tests; never silently report success for missing services.

## Phase 5 — Xenos graphics
- [ ] Trace Xenos GPU plugin and renderer dependencies.
- [ ] Verify actual PS4 graphics API, surface, shader, synchronization, memory and extension requirements.
- [ ] Separate Xenos command translation from D3D12/Vulkan host-specific code.
- [ ] Implement PS4-compatible graphics path and validate small scenes.
- [ ] Compare rendering against upstream reference.

## Phase 6 — audio, input, storage
- [ ] Separate XMA decoding from desktop audio output.
- [ ] Implement PS4 audio output and streaming.
- [ ] Implement PS4 controller mapping.
- [ ] Implement game content access, saves and persistence.
- [ ] Test suspend/resume, memory pressure and long-running stability.

## Phase 7 — Hulk integration
- [ ] Record exact Hulk and ReXGlue revisions.
- [ ] Verify local lawful game dump metadata without committing assets.
- [ ] Run code generation with exact manifest and input paths.
- [ ] Resolve generated-code compile/link issues against PS4 runtime.
- [ ] Implement title-specific missing services.
- [ ] Link complete game target and Xenos plugin.

## Phase 8 — EBOOT/PKG and full-game validation
- [ ] Produce debug EBOOT and package.
- [ ] Verify package metadata and lawful homebrew deployment requirements.
- [ ] Boot on target console and capture logs.
- [ ] Test startup, intro, menus, save/load, all levels, bosses, audio, controls and rendering.
- [ ] Profile frame pacing, memory, loading and stability.
- [ ] Publish only with full-game results and known limitations.

## Historical gate (superseded 2026-12-20)

The following was the earlier Phase 1 / Phase 2 status; see the current gate below for completed PS4 milestones.


## Current gate (updated 2026-12-20)

- M0 toolchain, M1 hardware probe, M2 synthetic recompile on PS4: done.
- M3 synthetic kernel-call test: PASS, 15/15 on PS4; 36 ns/call in a single-thread synthetic loop. Implementation remains limited to 22 Partial kernel imports and 0 XAM functions.
- G1 first graphics experiment: PASS on PS4; 211 CPU-drawn frames at 59.9 FPS with 26 pad changes. GPU rendering and Xenos translation remain unimplemented.
- Next: expand file access and kernel-object imports, implement XAM basics, investigate PS4-native runtime services and GPU feasibility. Treat the M3/G1 figures as measurements of their small tests only, not game performance.
- Raw logs are not committed; the result summaries and limitations are in `docs/TEST_RESULTS_2026-12-21.md`.
