# Project Status and Evidence

**Last reviewed:** 2026-12-18

## Current verified repository state

- The repository has `main` and `develop` branches.
- `develop` contains the CMake/C++ starter, a version-printing executable, a read-only extracted-directory inventory API/CLI, and synthetic version/inventory tests.
- The README and architecture proposal describe the intended read-only inspection scope.
- The CI workflow is configured to build and test on Ubuntu and Windows. Configuration is not proof that either job has passed.
- The CLI supports `--version` and read-only extracted-directory inventory via `--inventory <directory>`.
- Inventory records relative paths, file sizes, and extensions; symbolic links are skipped.
- A synthetic inventory test covers nested files, deterministic ordering, sizes, and missing input handling.

## Not implemented yet

- Streaming file hashing
- ISO/XDVDFS reader
- XEX metadata parser
- Archive candidate inventory
- JSON and Markdown inspection reports
- Local version manager
- Desktop GUI
- PS4-side runtime or game port

## Evidence labels

Use these labels in issues, pull requests, and documentation:

- **DOCUMENTED:** stated by an upstream project's own documentation.
- **REPRODUCED:** independently built or tested, with environment and steps recorded.
- **UNKNOWN:** not established by available evidence.

Do not turn upstream claims into reproduced facts. Do not claim PS4 compatibility based on a launcher, toolchain sample, or another game's port.

## Next engineering sequence

1. Confirm successful Linux and Windows CI runs.
2. Expand inventory tests for symlinks, permissions, and filesystem edge cases.
3. Add streaming SHA-256 and known-answer tests.
4. Define the shared report model and JSON/Markdown output.
5. Evaluate ISO reader options and implement only after format and license review.
6. Add bounded, read-only XEX metadata parsing.
7. Keep PS4 feasibility research separate from desktop inspection.

## Safety gate

Never commit ISO images, dumps, XEX/ARC files, copyrighted assets, credentials, machine-specific absolute paths, or real-game reports. Never implement decryption, protected-key extraction, DRM circumvention, firmware modification, exploitation, or security bypasses.
