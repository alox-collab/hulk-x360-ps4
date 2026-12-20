# Project Status and Evidence

**Last updated:** 2026-12-20. The README contains the reader-facing progress dashboard; detailed test notes are in
[`TEST_RESULTS_2026-12-21.md`](TEST_RESULTS_2026-12-21.md).

## Current status

- **Playable Hulk port: 0%.** No Hulk EBOOT/PKG, full-game boot, or gameplay result exists.
- **M0-M2:** toolchain sample, hardware probe, and synthetic PowerPC recompile have PASS results on PS4 9.00.
- **M3:** 22 of 887 kernel entries have Partial real behavior; no XAM functions are implemented. Host tests pass. The
  maintainer-provided PS4 log reports 15/15 checks and 36 ns per single-thread synthetic guest-to-kernel call (earlier
  reported result: 394 ns). This is not a full kernel or game benchmark.
- **G1:** the maintainer-provided PS4 log reports 211 CPU-drawn frames at 59.9 FPS, 0/201 measured frames above 20 ms,
  and 26 controller changes; Cross stopped the run. This does not use GPU rendering or translate Xenos commands.
- **Host suite:** CMake 3.28.3 + GCC 13.3.0 build and all 3 CTest targets passed at commit `6523e7a`.

The M3 and G1 percentages in the README indicate implementation breadth, not whether their milestone tests passed.
Console outcomes are summarized from logs provided by the maintainer; the raw logs and package files are not committed.

## Remaining work

Expand kernel and XAM compatibility; implement PS4 runtime services; establish a documented graphics path and assess
Xenos feasibility; add audio, input, storage, and saves; integrate the generated title; and validate the complete game.
None of these accomplishments should be inferred from passing synthetic tests. The real game code has not been
decrypted, loaded, or recompiled by this project.

## Evidence labels

- **REPRODUCED:** built or tested from repository instructions with environment and steps recorded.
- **MAINTAINER-REPORTED:** the maintainer reports a result, but raw evidence is not committed.
- **UNKNOWN:** not established by available evidence.

Do not turn upstream claims into reproduced facts or claim Hulk compatibility based on a sample app or synthetic test.

## Safety gate

Never commit game images, dumps, XEX/ARC files, copyrighted assets, credentials, machine-specific absolute paths, or
real-game reports. Never implement decryption, protected-key extraction, DRM circumvention, firmware modification,
exploitation, or security bypasses.
