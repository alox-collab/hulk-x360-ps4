# PS4 toolchain requirements and a minimal first milestone

Facts below come from the project pages listed under Sources (fetched 2026-12-19; page snapshots may be a few weeks old). Anything not on those pages is marked UNKNOWN. I could not install or run any PS4 tool in my workspace, so nothing here was built.

## Public / open tools (no Sony SDK licence)
| Tool | What it is | Notes from its page |
|---|---|---|
| OpenOrbis PS4 Toolchain | Open-source homebrew toolchain: headers, library stubs, `create-fself`, `create-gp4`, `LibOrbisPkg`, `orbis-lib-gen`, musl libc and libc++ forks | GPLv3 (bundled LLVM binaries Apache 2.0). Works without Sony's SDK (own headers/stubs). Needs Clang and LLD installed separately, Python 3, `OO_PS4_TOOLCHAIN` env variable. Windows: installer provided; .NET Core 3.0 runtime needed for LibOrbisPkg. Linux and macOS also supported. Has a `hello_world` sample (Visual Studio templates for Windows). Described as BETA. For jailbroken consoles. |
| GoldHEN | Console-side loader/enabler on a jailbroken PS4 | Release v2.4b18 (pre-release) lists supported firmware: 5.05, 6.71/6.72, **9.00**, 9.60, 10.00/10.01, 10.50, 10.70/10.71, 11.00. So your 9.00 is listed. Stable "Latest" is v2.3 with no firmware list on the page. Check the exact release you run. |
| ps4-kit (the-drk) | Larger kit with Vulkan/vkd3d layers and packaging (earlier research) | Built on Linux/WSL2 per its docs: does not fit your no-WSL rule. Claims about it are unverified by me. |
## Proprietary / not available to you
- The official PlayStation SDK (compilers, GNM/GNMX graphics libraries, tools, devkit support): licensed developers only, under NDA. It is NOT used and must not be assumed. Without it, OpenOrbis provides its own stubs; real system libraries come from your console's firmware at run time. Do not copy Sony files.
- Anything that needs signing keys or developer hardware: out of scope.
UNKNOWN: whether OpenOrbis' graphics support is enough for a Xenos-to-PS4 GPU path; how much memory a homebrew can allocate on a given firmware; real performance of generated code on Jaguar.
Practical Windows facts (from the page): you would install LLVM (clang+lld), Python 3, the .NET runtime and the OpenOrbis installer. These are large downloads: I will not install or request them without your approval. All are free.

## Minimal first milestones (each independent of the Hulk recompilation)
| # | Milestone | Proves | Needs | Pass condition |
|---|---|---|---|---|
| M0 | OpenOrbis `hello_world` sample built unmodified, packaged and started on your PS4 | The toolchain works on your Windows machine and your console runs homebrew | Your approval to install the toolchain; your PS4 | The sample's own output is visible (screen or log) |
| M1 | `hulk_probe` built from `ps4-probe/hulk_probe.c`, run on the PS4 | Facts instead of guesses: CPU features (AVX2/BMI absent?), thread creation, how large a memory mapping can be, whether a mapping hint at 0x82000000 is honoured, rough memory and integer speed, whether a log file can be written | M0; a writable log path (to be found: the source takes the path as its first argument or uses the current directory) | A log with all lines up to `done` is read back |
| M2 | A tiny synthetic PPC program (hand-made, NOT game code) run through XenonRecomp, the generated C++ compiled for the PS4, result compared with the host result | The recompiler output runs correctly on Jaguar with big-endian memory helpers | M1; a synthetic PPC ELF generator (I can write it); a PS4 build of the PPC context header | Same checksum on host and PS4 |
| M3 | Draw a solid colour and read one controller input | Minimal video/input path | M0; OpenOrbis samples | Colour visible, input logged |
Only after M0-M3 would any game-specific step be worth starting. None of these produces a playable game, and none should be described as one.

## `hulk_probe` status (honest)
- Portable C11/POSIX source, no game data, no Sony headers.
- Compiled and run on Linux only (sandbox). It printed all sections and wrote its log.
- NOT compiled with OpenOrbis, NOT run on a PS4. On the console some calls may be missing or behave differently (for example `mmap` flags, `sysconf`, `pthread`, the log path); the first run is expected to need small fixes, which is why you send me the output.
- Do not run it as a "PKG". Building a package for it is part of M1 and has not been done.

## Sources
- OpenOrbis PS4 Toolchain: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- OpenOrbis SDK overview: https://consolemods.org/wiki/PS4:OpenOrbis_SDK
- GoldHEN releases: https://github.com/GoldHEN/GoldHEN/releases
