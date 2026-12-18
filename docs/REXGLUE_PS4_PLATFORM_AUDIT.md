# ReXGlue v0.10.0 platform-boundary audit for PS4

Audit date: 2026-12-18
Audited upstream tag: `rexglue/rexglue-sdk@v0.10.0`
Game consumer: `TekRantGaming/incredible-hulk-recompiled`

This is a source inspection only. No PS4 SDK was installed and no PS4 binary was built.

## Executive result

The current ReXGlue SDK is not presently a PS4-targetable project with a simple compiler switch. It explicitly supports Windows, Linux and macOS. Its platform detection rejects the FreeBSD-derived target environment used by the OpenOrbis sample toolchain, and several source lists select Linux desktop facilities (X11, Wayland, /proc, SDL windowing) rather than PS4 facilities.

The Hulk project also links the complete ReXGlue runtime and requests the Xenos GPU plugin. A successful PS4 homebrew hello-world build would therefore validate only OpenOrbis, not the game port.

## Source evidence and blockers

| Area | Evidence in v0.10.0 | PS4 consequence |
| --- | --- | --- |
| Top-level platform detection | Root `CMakeLists.txt` accepts WIN32, UNIX non-Apple as Linux, or APPLE; otherwise fatal error. Platform labels under `UNIX` are set to `linux-*`. | No PS4 platform preset or supported platform identity. A FreeBSD-like target can be mislabelled Linux or rejected depending on toolchain configuration. |
| Platform macros | `include/rex/platform.h` recognizes macOS, Windows, Android, and GNU/Linux; its final branch is `#error Unsupported target OS.` | The OpenOrbis sample uses target triple `x86_64-pc-freebsd12-elf`; that does not define GNU/Linux or Android. A PS4 platform macro/abstraction is required. |
| Core OS implementation | `src/core/CMakeLists.txt` selects only Windows or UNIX source families. POSIX implementation in `src/core/filesystem_posix.cpp` uses Linux `/proc/self/exe`, XDG environment variables and passwd APIs outside its macOS branches. | The POSIX family cannot be assumed to work unchanged on PS4. Executable path, user-data path, memory mapping, threading, timing, sockets and dynamic-library behavior need PS4 implementations or verified shims. |
| UI/window system | `src/ui/CMakeLists.txt` always compiles SDL window/context sources. On non-Windows/non-Apple it selects `surface_gnulinux.cpp`; on UNIX it requires X11-XCB and Wayland. | The desktop window/presenter layer is a major blocker. PS4 needs a console display/event/presentation path, not Linux X11/Wayland. |
| Input | `src/input/CMakeLists.txt` compiles the SDL input driver and links SDL3. | Controller input must be routed through PS4-native input APIs or a proven compatible abstraction. |
| Audio | `src/audio/CMakeLists.txt` links SDL3 and FFmpeg libavcodec/libavutil, while XMA decoding is part of the Xbox 360 audio emulation. | Need a PS4 audio output driver and a tested XMA decode/output path; desktop SDL audio cannot be presumed available. |
| Runtime | `src/system/CMakeLists.txt` builds `rexruntime` and links SDL3, and conditionally links the selected graphics stack. | The Xbox kernel/XAM emulation is not itself a PS4 kernel port; host services beneath it must be implemented for PS4. |
| Xenos GPU | `src/graphics/CMakeLists.txt` has a Vulkan backend and D3D12 backend. Vulkan code is selected with `REXGLUE_USE_VULKAN`; the plugin is runtime-loaded. | Vulkan source existing does not prove PS4 Vulkan loader, surface, synchronization, shader or memory compatibility. A PS4 graphics integration and presentation backend must be demonstrated. |
| Hulk consumer | Upstream Hulk `CMakeLists.txt` calls `rexglue_setup_target(incredible_hulk GPU_PLUGINS xenos)`; generated `rexglue.cmake` links `rex::runtime` and the generated recompilation object. | The target needs both a PS4-capable runtime and a working Xenos plugin; changing only the executable linker is insufficient. |

## What is reusable in principle

These are candidates for an early portability slice, not yet proven PS4-ready:

- PPC instruction semantics, guest register/context definitions and generated guest code.
- Xenos register/format definitions and stateless texture-format conversion code.
- Xbox kernel/XAM emulation logic where it does not depend on host desktop APIs.
- Filesystem container parsing (XISO/STFS) after separating parsing from host file/device APIs.
- XMA decoding logic after separating decode from SDL/desktop audio output.

## What should not be ported first

- SDL windowing, ImGui desktop overlays, X11/Wayland surfaces.
- D3D12 backend and Windows launcher.
- Desktop settings, crash UI, achievements overlay and other nonessential shell features.
- Full runtime build before the platform abstraction has a compilable PS4 target.

## Recommended implementation sequence

1. **Toolchain smoke test (independent):** build the OpenOrbis hello-world sample with the documented Linux Makefile. This validates compiler/linker/packager only.
2. **Platform compile gate:** add a dedicated PS4 platform identity to a private ReXGlue fork and make the smallest core target compile, without the UI, input, audio or GPU plugin. Do not silently map PS4 to Linux.
3. **Headless runtime slice:** separate generated PPC code, guest memory/dispatcher and required kernel stubs from desktop UI dependencies; link a minimal diagnostic EBOOT.
4. **Native services:** implement PS4 file paths/storage, threads/synchronization, controller input, audio output and application lifecycle.
5. **Graphics:** integrate the Xenos Vulkan renderer only after confirming the actual PS4 Vulkan loader/surface/device features and required shader support; otherwise this is a substantial renderer port.
6. **Hulk integration:** enable game codegen and add the game-specific runtime services incrementally. Only then attempt a game EBOOT/PKG and console boot test.

## Immediate next experiment

Do not build the full ReXGlue SDK. First use the existing OpenOrbis toolchain sample as a small independent smoke test, then create a minimal ReXGlue PS4 compile target that intentionally excludes SDL/UI/input/audio/GPU. The first expected failure is the platform macro/source selection boundary; fix that explicitly before expanding the target.

## Claims not made

- No PS4 EBOOT or PKG has been produced.
- No ReXGlue runtime or Xenos plugin has been built for PS4.
- No Hulk game code has been linked for PS4.
- No console boot or gameplay test has occurred.
