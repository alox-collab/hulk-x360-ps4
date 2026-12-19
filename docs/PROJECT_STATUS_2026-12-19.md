# Project status, 2026-12-19

**Playable PS4 port: 0%.** No EBOOT, PKG or PS4 run of any kind exists.

## Done and verified (Windows 10, MSYS2 CLANG64, synthetic data)
- XenonRecomp hardening, 11 patches in 3 phases, applied and tested by the maintainer: 7/7 tests pass.
- `XexReport`: read-only metadata inspector. It never decrypts, decompresses or loads.
- Real retail `default.xex` header passes stage 1 and 2 (after patch 0005): title 534507F1, entry 0x824C6710, base 0x82000000, normal encryption, basic compression, 637 imports (`xam.xex` 294, `xboxkrnl.exe` 343).

## Lessons so far
- Windows trees may be CRLF while repo blobs are LF; patches need CRLF variants.
- MSYS2 headers are stricter than Linux (`<cstdlib>` for `std::abort`).
- A synthetic-only test suite can encode a wrong rule: running the real header found an over-strict size check.

## Open decisions (maintainer)
1. **Decryption policy.** The Hulk payload is encrypted. This project implements no decryption and has not run the real payload through any loader. Options: A never (stop at metadata and tooling); B the maintainer supplies a file they prepared themselves; C use upstream tooling on their own copy (not implemented or guided here).
2. Which recompiler route to keep: ReXGlue (existing audit, desktop-oriented) or XenonRecomp (MIT, smaller, PS4-neutral generated C++).

## Next gates
- **M0:** build OpenOrbis `hello_world`, install on PS4 9.00 + GoldHEN, record result.
- **M1:** run `hulk_probe`, record CPU/memory numbers from the console log.
- Then M2 (synthetic PPC program through the recompiler, host vs PS4) and M3 (colour and controller).

## Honest outlook
A full playable port needs recompiled game code, replacements for all 637 imports, a Xenos-to-PS4 GPU path, audio, input and saves. That is very large. Each milestone gives a checkable result; none of them promises the full game.
