# M2: synthetic PowerPC -> recompiler -> PS4 test (no game data)

A tiny hand-assembled PowerPC program (loop, direct call, indirect call, loads/stores) is converted
by XenonRecomp and run by `runtime/m2_runtime.cpp`. It checks results against fixed numbers and a native model.

- Host (Linux sandbox) reference run: PASS, 12 checks (not a PS4 result).
- PS4 run: UNKNOWN until the log `/data/hulk_m2_log.txt` is sent back.
- Windows/MSYS2 build of the PKG: UNKNOWN until run.

Files: `make_synthetic_ppc.py` (makes `synthetic/`), `generated/` (recompiler output; SIMDe is NOT included, use your own copy),
`runtime/m2_runtime.cpp`, `make-m2-project.sh`, `m2-build.sh` (one command on the user's PC).
No game code, no decryption. Known open point: the recompiler (upstream) crashes if `out_directory_path` does not exist; create it first.
