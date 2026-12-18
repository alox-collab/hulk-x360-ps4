# Hulk X360 PS4

Research and development of a standalone Xbox 360 inspection toolchain focused on **The Incredible Hulk (2008)**. The project currently prioritizes safe, read-only inspection of user-provided ISO images and extracted dumps. PlayStation 4 work is a separate feasibility-research track.

> **Current status:** research and architecture phase. No Xbox 360-to-PS4 compatibility, PS4 executable, installable package, or console gameplay has been demonstrated by this repository.

## Scope

- Register and inspect user-provided ISO images and extracted game directories.
- Inventory files without modifying source data.
- Calculate streaming hashes and produce reproducible reports.
- Parse supported XEX metadata with explicit `UNKNOWN` results for unsupported fields.
- Identify archive candidates without silently extracting or changing them.
- Keep desktop inspection tools separate from any future console runtime.

## Current command-line interface

```text
hulk_x360_ps4 --version
hulk_x360_ps4 --inventory <directory>
```

The inventory command reports relative paths, file sizes, and extensions. Symbolic links are skipped. It does not extract, modify, or upload game files. A successful inventory is not proof that an ISO is authentic or that the game is compatible with another platform.

## Build

This repository uses CMake and C++20. Build instructions must match the actual compiler and dependencies available on the host; see [docs/BUILD_AND_TEST.md](docs/BUILD_AND_TEST.md). Do not report a successful build unless the exact command and result have been recorded.

## Documentation

- [Project status](docs/PROJECT_STATUS_2026-12-18.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Build and test](docs/BUILD_AND_TEST.md)
- [Roadmap](docs/ROADMAP.md)
- [ReXGlue and PS4 feasibility notes](docs/REXGLUE_PS4_FEASIBILITY.md)
- [Security and data handling](docs/SECURITY_AND_DATA.md)
- [Test evidence matrix](docs/TEST_MATRIX.md)

## Safety, privacy, and legal boundaries

- Only inspect game material you are legally entitled to use.
- Keep original ISO images and extracted dumps unchanged.
- Never commit game images, proprietary assets, credentials, console keys, or machine-specific absolute paths.
- Do not add DRM circumvention, unauthorized decryption, protected-key extraction, firmware modification, exploitation, or security-bypass functionality.
- Treat parser output as untrusted input and enforce file-size, offset, and bounds checks.
- Review third-party licenses before adopting code or dependencies.

## Contribution standard

Every change should include:
1. A concise description of the change.
2. Exact build and test commands.
3. Actual output or a clear statement that a test was not run.
4. Synthetic fixtures for parser tests; never use proprietary game files in CI.
5. A note about compatibility, portability, and security implications.

See [CONTRIBUTING.md](CONTRIBUTING.md) before submitting changes.

## License

The original project's license remains subject to maintainer decision. Do not assume that dependencies or external projects share this repository's licensing terms.
