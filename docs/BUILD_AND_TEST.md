# Build and test

## Current known interface

The repository uses CMake and C++20. Inspect the checked-in `CMakeLists.txt` and available presets before selecting a build command.

## Recommended clean build procedure

Run from a fresh build directory and record the exact commands:

```bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

These are generic CMake commands, not a claim that the current checkout has already passed them. If configuration requires dependencies or options, document those exact requirements rather than silently changing the project.

## CLI smoke checks

After a successful build, run:

```text
hulk_x360_ps4 --version
hulk_x360_ps4 --inventory <path-to-a-small-test-fixture>
```

Use a synthetic fixture, not a copyrighted game dump, for automated tests.

## Evidence to attach to a change

- Operating system and version.
- Compiler identification and version.
- CMake version and generator.
- Exact configure/build/test commands.
- Exit codes and relevant output.
- Tests skipped and reasons.
- Whether the run used synthetic fixtures.

## Current evidence status

A small, separate D3D12 header/link experiment in a local MSYS2 environment is not a build test for this repository. The repository's complete build/test status remains unverified until its own CMake build and tests are run.

## XenonRecomp hardening tests (added 2026-12-19)

Patch sets and scripts are in `tools/xenonrecomp-hardening/`. On a clean upstream checkout they are applied with the `check-patches` / `apply-patches` scripts (all-or-nothing, no commit). Tests live in the patched `XenonTests/` and use synthetic data only. Result on the maintainer's Windows machine: 7/7 pass (see `docs/TEST_RESULTS_2026-12-19.md`). Note: on a Windows checkout with CRLF line endings, use the `crlf` patch sets.
