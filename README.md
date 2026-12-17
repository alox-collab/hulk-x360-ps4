# Hulk X360 PS4

Research and development of a standalone Xbox 360 game inspection and compatibility toolchain focused on The Incredible Hulk (2008). The project investigates ISO and extracted-dump management, read-only validation, and experimental PlayStation 4 feasibility.

> **Status: Research and architecture phase.** This project has not demonstrated Xbox 360-to-PS4 compatibility and does not claim a playable PS4 build.

## Target Environment

- Original platform: Xbox 360
- Game under study: The Incredible Hulk (2008)
- Target console: PlayStation 4 Fat, CUH-11xx
- Target firmware: 9.00
- Homebrew environment: GoldHEN
- Development host: Windows 10 on older Intel graphics hardware
- Initial engineering focus: portable C++20 core, CLI, and automated tests

These details identify the intended test environment only; they do not establish compatibility.

## Project Goals

1. Manage user-provided Xbox 360 ISO images and extracted dumps.
2. Inspect inputs without modifying original files.
3. Inventory files and calculate hashes.
4. Validate supported XEX metadata and report unavailable fields honestly.
5. Identify and inventory archive candidates without extraction or modification.
6. Generate JSON and Markdown reports from one shared data model.
7. Keep desktop inspection separate from any future PS4 runtime work.
8. Investigate ReXGlue-related approaches and PS4 toolchain requirements without assuming compatibility.

## Current CLI

The initial CLI supports a read-only inventory of an extracted directory:

```sh
hulk_x360_ps4 --version
hulk_x360_ps4 --inventory <directory>
```

The inventory prints relative file paths, sizes, and extensions. Symbolic links are skipped. The command does not extract, modify, hash, or upload source files. A non-zero exit status indicates an incomplete scan or invalid input.

## Planned Components

- Input manager for ISO and extracted-directory registration.
- Read-only inspection core for inventory, hashing, XEX metadata, and archive identification.
- Validation engine with bounded parsing and explicit PASS/FAIL/WARNING/UNKNOWN results.
- Local version manager for multiple input copies.
- JSON and Markdown report generator.
- CLI as the first usable interface.
- Desktop GUI after core interfaces are stable and framework choices are tested locally.
- Separate PS4 feasibility research track.

## Safety and Legal Boundaries

- Inputs must be material the user is legally entitled to inspect.
- Original ISO images and dumps remain unchanged.
- Game images, dumps, copyrighted assets, credentials, and machine-specific absolute paths must never be committed.
- DRM circumvention, unauthorized decryption, protected-key extraction, firmware modification, exploitation, and security bypasses are out of scope.
- Inspection results are not proof of authenticity or runtime compatibility.
- Third-party code and dependencies require license review before adoption.

## Development Principles

- C++20 and CMake for the portable core.
- Read-only input handling by default.
- Explicit bounds checks for binary parsing.
- Streaming hashes for large files.
- Structured, privacy-conscious logs.
- Synthetic fixtures for parser tests; no proprietary game files in CI.
- Linux and Windows CI where practical.
- Never claim build, test, or console success without recorded results.

## Roadmap

1. Architecture and repository foundation.
2. ISO and extracted-dump registration with safe inventory.
3. Hashing, XEX metadata inspection, archive inventory, and reports.
4. Desktop GUI framework evaluation and implementation.
5. Separate PS4 feasibility study and, only if justified, controlled compatibility experiments.

## Licensing

The license for original project code is not finalized in this research phase. MIT is the preferred starting point for independently written code, subject to dependency and contribution review. Do not copy GPL-licensed source unless the maintainer explicitly accepts the resulting obligations.

## Repository

- Default branch: main
- Active development branch: develop
- Source code, filenames, commit messages, and repository documentation are maintained in English.

## Project Health and Contribution

- [Current implementation status](docs/project-status.md)
- [Architecture proposal](docs/architecture-proposal.md)
- [Contribution guide](CONTRIBUTING.md)
- [Security policy](SECURITY.md)

Use the GitHub issue templates for bugs and feature proposals. Pull requests should include exact test commands and results.
