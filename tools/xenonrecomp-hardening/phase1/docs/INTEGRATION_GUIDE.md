# Integration guide (MSYS2 CLANG64)

Your tree is not pristine: every file uses CRLF line endings and you have 66 lines of your own edits in 6 files.
Three patch sets exist. The check script picks the one that fits:
- `user-state-crlf`: built against YOUR real edits (the diff you pasted) with Windows CRLF line endings. Expected to apply.
- `user-state-lf`: same, for LF files (if you ever normalise line endings).
- `upstream`: for a pristine `ddd128b` checkout.
Nothing below resets, cleans, stashes or deletes anything. Your edits stay.

## 1. Dry run (changes nothing)
```
cd ~/XenonRecomp
bash ~/hulk-xenonrecomp-hardening/scripts/check-patches.sh
```
## 2. Apply (only if the check printed "applies completely")
```
bash ~/hulk-xenonrecomp-hardening/scripts/apply-patches.sh --set user-state-crlf
```
It refuses unless EVERY patch in the set passes. It saves `git diff` of your current changes to `~/xenonrecomp-before-hulk-patch-<time>.diff` first. Nothing is committed.
## 3. Build and test
```
bash ~/hulk-xenonrecomp-hardening/scripts/test.sh
```
Equivalent to `cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-include stdlib.h" .`, `cmake --build . --parallel 4`, `ctest --test-dir XenonTests --output-on-failure`. Expect `100% tests passed, 0 tests failed out of 4`.

## What the merge changed relative to your edits
- `XenonAnalyse/main.cpp`: your empty-file and invalid-image checks are kept as they are (exit code 1). Added: usage error exits 1, bounds fixes in `ReadTable`/`SearchMask`/`ScanTable`, output write errors exit 3.
- `XenonRecomp/recompiler.cpp`: your size/overflow checks are kept. Changed: `println` -> `fmt::println` (your version wrote the error text into the generated C++ code), `Find(base)` -> `Find(base, fn.size)` (checks the whole range), extra guard for the word before the first instruction, `.pdata` null guard.
- `XenonUtils/image.cpp`: your `Find(address)` and `ParseImage` guard kept exactly; added `Find(address, length)` and ELF bounds checks.
- `XenonUtils/image.h`: your declaration kept, documentation added.
- `XenonUtils/xex.h`: not touched.
- `XenonTests/CMakeLists.txt`: replaced by a per-test-executable version (still `-march=x86-64`). Your old file is saved in the backup diff.

## If something fails
Send me the full output. Do not use `--partial` unless asked. Undo one patch: `git apply -R <patch>`.
## Notes
- `XenonTests/.gitignore` contains `*.cpp`: commit new tests with `git add -f XenonTests/*_test.cpp`.
- Untracked files in your tree (`securityOffset`, `test_output.toml`, `test_ppc/`, build outputs) are not touched; do not commit them.
- Do not push until the maintainer approves.
