# Roadmap

## Phase 1 — repository foundation

- [x] Establish repository layout and project scope.
- [x] Document read-only inspection principles.
- [ ] Confirm reproducible clean build on Windows.
- [ ] Confirm reproducible clean build on Linux where supported.
- [ ] Record baseline unit-test results.

## Phase 2 — input and inventory

- [ ] Register ISO and extracted-directory inputs.
- [ ] Add safe path normalization and symlink policy tests.
- [ ] Add deterministic inventory output.
- [ ] Add streaming hashes and cancellation/error handling.

## Phase 3 — format inspection

- [ ] Add bounded XEX metadata parser for explicitly supported fields.
- [ ] Add archive signature identification (identification only).
- [ ] Add malformed-input and fuzz tests.
- [ ] Generate JSON and Markdown reports from one shared model.

## Phase 4 — usability

- [ ] Stabilize CLI options and exit codes.
- [ ] Add local configuration/version management.
- [ ] Evaluate desktop GUI frameworks only after core APIs stabilize.

## Phase 5 — PS4 feasibility research

- [ ] Write a platform-gap analysis for CPU, graphics, audio, input, storage, and OS services.
- [ ] Identify lawful, documented toolchain requirements.
- [ ] Evaluate whether a technically and legally viable path exists.
- [ ] Do not start a runtime port or claim compatibility without evidence.

A roadmap checkbox means work is complete only when the change and its test evidence are present in the repository.
