# ReXGlue and PS4 feasibility notes

## Important distinction

ReXGlue is an Xbox 360 recompilation-related SDK/toolchain. Its existence does not make a Windows/D3D12 game build directly executable on PlayStation 4.

## Platform gaps to investigate

- PowerPC/Xenon CPU behavior and generated-code assumptions.
- Xbox 360 system services and title-specific APIs.
- Xenos graphics translation and shader/resource behavior.
- D3D12-specific renderer assumptions versus the target graphics API.
- Audio, controller, storage, threading, timing, and save behavior.
- PS4 compiler, linker, SDK, ABI, packaging, and runtime requirements.

## Local investigation notes

A separate local environment cloned ReXGlue SDK v0.10.0 and inspected its Windows preset and dependencies. A minimal D3D12 compile/link smoke test succeeded using MSYS2 headers and libraries. The SDK's Windows configuration is D3D12-oriented; the presence of a Vulkan backend elsewhere in the SDK is not evidence of PS4 support.

The SDK submodules were observed as uninitialized at the time of the earlier inspection. No successful full SDK configure/build was established in that investigation.

## OpenOrbis PS4 toolchain assessment (2026-12-18)

OpenOrbis is a real open-source PS4 homebrew toolchain candidate. Its documented build flow uses Clang/Clang++, LLD, PS4-specific headers and library stubs, and tools to create an EBOOT and package. It does not require the Sony official SDK for ordinary homebrew builds.

However, this is only a target-platform toolchain, not a ready-made ReXGlue port. The current Hulk upstream project calls `rexglue_setup_target(incredible_hulk GPU_PLUGINS xenos)` and builds its executable against the ReXGlue runtime plus the Xenos GPU plugin. The OpenOrbis hello-world sample demonstrates a different PS4 executable/package flow; it does not provide those ReXGlue runtime components or an Xenos-to-PS4 graphics implementation.

The Hulk upstream README currently describes a Windows build using Visual Studio's Clang and Direct3D 12. It reports reaching the first story mission, while explicitly saying the project is incomplete and gameplay systems have not been fully tested. That is not evidence of a working PS4 build.

### Decision

- Do not install Visual Studio Build Tools for the PS4 investigation.
- Keep OpenOrbis as the candidate PS4 compiler/linker/packaging toolchain.
- Do not attempt to compile the full Hulk target against OpenOrbis yet: the missing PS4 ReXGlue runtime and graphics backend are blocking dependencies.
- The next low-cost technical test is to inspect the ReXGlue runtime's platform boundaries and identify the smallest platform-independent/generated-code subset that could be compiled separately. In parallel, a tiny OpenOrbis sample can validate the PS4 toolchain independently; passing that test would validate only the toolchain, not Hulk compatibility.

## Required evidence before claiming progress

- Exact SDK commit and initialized dependency list.
- Successful SDK configure/build logs.
- Exact game executable metadata and analysis logs.
- Generated code build results.
- Renderer/runtime implementation status.
- Target-platform toolchain validation.
- Actual console test logs for any console-compatibility claim.

## Current conclusion

PS4 support remains an open feasibility question. No PS4 EBOOT, PKG, boot test, or gameplay result is claimed by this document.
