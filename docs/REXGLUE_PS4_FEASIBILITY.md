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
