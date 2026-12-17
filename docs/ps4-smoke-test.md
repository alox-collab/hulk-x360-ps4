# PS4 Smoke Test Procedure

Status: READY TO RUN — NOT EXECUTED

## Purpose
Verify that a minimal, independently built PS4 homebrew application can be built with a legitimately obtained and licensed PS4 development toolchain, installed through its documented workflow, launched, displayed, and exited cleanly.

This test does not test Xbox 360 compatibility.

## Preconditions
- Record the exact PS4 model and system software version.
- Record the GoldHEN version shown by the console.
- Confirm that a known-good homebrew application already launches, if one is available.
- Have a documented, legitimately obtained and licensed PS4 development toolchain.
- Do not use unknown prebuilt packages or tools of unclear provenance.
- Do not modify firmware, exploit security, bypass protections, or extract protected keys.

## Test procedure
1. Record the toolchain name, version, source, and applicable license.
2. Build a minimal test application whose only purpose is to display the text `HULK PS4 TEST` and provide a clean exit.
3. Record the build command and complete build result.
4. Verify the generated package is the output of that documented toolchain.
5. Install and launch it using the toolchain's documented, authorized workflow.
6. Confirm the message appears.
7. Exit the application normally and confirm the console returns to its normal interface.
8. Record any error text exactly. Do not retry with unknown packages or security-bypass steps.

## Result record
- Console model:
- System software:
- GoldHEN version:
- Existing known-good homebrew launches: YES / NO / UNKNOWN
- Toolchain and version:
- Toolchain provenance/license:
- Build: PASS / FAIL / NOT RUN
- Package validation: PASS / FAIL / NOT RUN
- Install: PASS / FAIL / NOT RUN
- Launch and message display: PASS / FAIL / NOT RUN
- Clean exit: PASS / FAIL / NOT RUN
- Evidence (photo/log, with personal data removed):
- Notes:

## Pass criteria
PASS only if the documented toolchain builds the app, the resulting package is validated, the app launches and displays the exact message, and it exits cleanly. Otherwise report FAIL or NOT RUN. Never report PASS based only on GoldHEN being loaded.

## Scope and safety
This procedure is not an exploit guide and does not provide firmware modification, security bypass, decryption, or DRM circumvention instructions. Do not include proprietary game files in the test package or repository.
