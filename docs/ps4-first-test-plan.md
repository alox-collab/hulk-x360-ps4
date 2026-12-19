# PS4 First-Test Plan

**Status:** Planned; no console test has been performed.
**Target:** PS4 Fat CUH-11xx, system software 9.00, GoldHEN.
**Host:** Windows 10, older Intel graphics hardware.
**Game:** The Incredible Hulk (2008), Xbox 360 edition.

> **Update 2026-12-19:** toolchain selected: OpenOrbis (see [milestones](../tools/xenonrecomp-hardening/phase2/docs/PS4_TOOLCHAIN_AND_MILESTONES.md)). Test 1 is milestone M0; the hardware probe is M1. Neither has been run yet.

## Purpose

Establish whether the target PS4 can run a minimal, independently built PS4 homebrew application in the user's existing supported environment. This is an environment smoke test only. It does not test or imply Xbox 360 game compatibility.

## Important compatibility boundary

An Xbox 360 ISO, extracted game directory, or `default.xex` is not a native PS4 application. A PS4 launcher or package wrapper cannot make the Xbox 360 executable compatible. A game-specific recompilation or compatibility implementation would be a separate, substantial engineering project. No direct XEX execution is expected in this first test.

## Test sequence

### Test 0 — Record the environment (read-only)

Record the following from the console's normal system-information screens and the existing GoldHEN status display:

- PS4 model family: CUH-11xx (record the complete model suffix privately if desired).
- System software version: 9.00.
- GoldHEN version and whether it reports active.
- Available free storage.
- Whether the console currently launches any known-good, legally obtained homebrew application.

Do not publish console identifiers, account details, network identifiers, or screenshots containing personal information.

**Pass:** The recorded environment matches the intended target and GoldHEN is already active.
**Unknown:** Any value cannot be confirmed.
**Fail:** The console does not match the intended target configuration.

### Test 1 — Homebrew runtime smoke test

Use only a minimal test application built from its own source with a documented, legally obtained PS4 homebrew SDK/toolchain. The test application should do no more than display a short message and exit cleanly. It must not include game assets, exploit code, firmware modifications, protected keys, or security-bypass functionality.

Before installing anything, verify the toolchain's current license, provenance, build instructions, and package format. Do not use an untrusted prebuilt package.

Record:

- Exact toolchain name and pinned version/commit.
- Build command and build result.
- Package hash.
- Installation result.
- Launch result.
- Whether the message appears.
- Whether the application exits normally or crashes.
- Relevant error text, with personal identifiers removed.

**Pass:** The independently built minimal application installs and launches, displays its message, and exits normally.
**Fail:** A reproducible build, install, or launch error occurs.
**Unknown:** No test package has been built or run on the console.

### Test 2 — Game-port feasibility gate (not an execution test)

Do not attempt to install or launch the Xbox 360 ISO, extracted directory, or `default.xex` on the PS4.

Before any game-specific port work, research and document:

- Whether a suitable ReXGlue-based route exists for this exact game.
- The exact upstream revisions and licenses of all required components.
- Whether the existing PC recompilation provides reusable, legally compatible source and what platform-specific assumptions it makes.
- Whether the required PS4 toolchain supports the target firmware and hardware.
- The work needed for graphics, audio, input, memory, threading, file I/O, and asset loading.
- Which claims are documented, independently reproduced, or still unknown.

**Pass to a later feasibility milestone:** A lawful, technically credible, license-reviewed route and a small measurable prototype are identified.
**Stop / blocked:** The route depends on prohibited decryption, protected-key extraction, DRM circumvention, firmware modification, exploitation, or an unreviewed incompatible license.

## Evidence template

| Field | Result |
|---|---|
| Date | Not run |
| Console model | Not recorded |
| System software | Not recorded |
| GoldHEN version/status | Not recorded |
| Toolchain and revision | Not selected |
| Build result | NOT RUN |
| Install result | NOT RUN |
| Launch result | NOT RUN |
| Runtime message observed | NOT RUN |
| Crash/error details | NOT RUN |
| Overall status | UNKNOWN |

## Safety and data handling

- Keep the original ISO and extracted game directory unchanged.
- Do not upload game files, console identifiers, account information, or private logs to the repository.
- Use synthetic or independently authored test content only.
- Do not modify console firmware or attempt security bypasses.
- A successful homebrew smoke test proves only that the minimal test application runs; it does not prove The Incredible Hulk compatibility.
- Never mark a test PASS without recording the observed result.

## Immediate next action

The user should first confirm the console's displayed model, system software version, and GoldHEN version/status. Then select and verify a legitimate PS4 homebrew development toolchain before building the minimal smoke-test application.
