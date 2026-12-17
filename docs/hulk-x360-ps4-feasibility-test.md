# The Incredible Hulk (2008) Xbox 360 — PS4 Feasibility Test

Status: INVESTIGATION READY — GAME NOT EXECUTED ON PS4

## Objective
Determine whether a legitimate, technically supportable path exists to run the Xbox 360 edition of The Incredible Hulk (2008) on this PS4. An Xbox 360 ISO, extracted game directory, or `default.xex` is not a native PS4 application. Renaming, wrapping, or packaging those files does not provide Xbox 360 CPU, GPU, audio, system-call, or operating-system compatibility.

## Inputs to inventory (read-only)
- Original ISO: filename, byte size, and SHA-256.
- Extracted game directory: file count, total bytes, and SHA-256 manifest.
- `default.xex`: byte size and SHA-256.
- Supporting directories and archives: names, sizes, and hashes.
- Any available legitimate documentation identifying the game build and media format.

Do not modify, patch, decrypt, unpack protected content, or execute the ISO/XEX. Do not upload copyrighted game files to GitHub or CI.

## Feasibility gates
### Gate A — Input integrity
Record whether the ISO and extracted directory are present and whether their hashes can be calculated. A screenshot or filename alone does not prove completeness or integrity.

### Gate B — Existing compatibility implementation
Identify a publicly documented implementation that explicitly supports this exact Xbox 360 title and PS4 hardware/software target. Record:
- Project and exact version/commit
- Explicit title-specific compatibility evidence
- Supported PS4 model and system software
- Required lawful toolchain and licensing
- Known graphics, audio, input, memory, threading, and storage limitations

A general Xbox 360 research project or a launcher is not evidence that this game works.

### Gate C — Legal and technical viability
Confirm that all required components can be obtained and used lawfully, that the implementation has a documented build path, and that no protected keys, copyrighted binaries, firmware modifications, or security bypasses are required.

### Gate D — Controlled validation
Only after Gates A–C pass, define a separate, lawful, reproducible test plan. Do not attempt to launch the Xbox 360 ISO/XEX directly on PS4 as a compatibility test.

## Current known facts
- Target console reported by user: PS4 Fat, CUH-11xx series.
- GoldHEN reported by user: 2.4b18.3 loaded.
- Game folder screenshot previously showed `default.xex`, `SystemUpdate`, `data`, language folders, `xenon`, ARC archives, and USM movie files.
- User reports that the ISO is valid; this has not been independently verified.
- No demonstrated PS4 build or successful execution of this game has been established.

## Result record
- ISO present: YES / NO / UNKNOWN
- ISO size and SHA-256:
- Extracted directory present: YES / NO / UNKNOWN
- XEX size and SHA-256:
- Inventory completed: YES / NO
- Exact-title compatibility evidence:
- Supported PS4 target:
- Lawful toolchain and license verified:
- Gates A/B/C: PASS / FAIL / UNKNOWN
- Decision: FEASIBLE FOR FURTHER STUDY / NOT FEASIBLE ON CURRENT EVIDENCE / UNKNOWN
- Evidence and notes:

## Decision rule
Do not claim the game runs on PS4 unless there is reproducible, title-specific evidence from the target hardware. If no exact-title implementation and lawful build path can be verified, the correct result is UNKNOWN or NOT FEASIBLE ON CURRENT EVIDENCE — not PASS.
