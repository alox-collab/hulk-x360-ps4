# Contributing

Thank you for helping improve Hulk X360 PS4.

## Current project status

The repository is in its foundation stage. The first engineering track is a portable, read-only inspection tool for user-provided Xbox 360 ISO images and extracted directories. PS4 compatibility is a separate research question and is not established.

## Development setup

Requirements:
- CMake 3.20 or newer
- A C++20 compiler
- Git

Configure, build, and test:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

On multi-configuration generators such as Visual Studio, use:

```sh
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

## Contribution rules

- Keep source code, filenames, commit messages, and documentation in English.
- Prefer small, reviewable changes with tests.
- Use synthetic fixtures; never add proprietary game files to tests or CI.
- Treat all binary inputs as untrusted and bounds-check every read.
- Keep source ISO and dump inputs read-only.
- Do not add large dependencies or SDKs without maintainer approval.
- Do not copy GPL-licensed code unless the maintainer explicitly accepts the license obligations.
- Review exact dependency licenses and provenance before adoption.
- Do not claim a build, test, or console result unless it was actually run and recorded.

## Out of scope

Decryption, protected-key extraction, DRM circumvention, firmware modification, exploitation, security bypasses, and redistribution of copyrighted game assets are not accepted contributions.

## Pull requests

Use the pull request template. Include exact validation commands and explain any limitations. Changes to `main` must go through maintainer review; do not force-push shared branches.
