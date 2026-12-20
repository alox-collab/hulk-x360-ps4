# Test results 2026-12-20 / 2026-12-21 (M2, M3, G1)

Labels: PASS / FAIL / UNKNOWN. "Sandbox" = Linux, clang 18 / g++ 13, synthetic data. "PC" = maintainer's Windows 10 + MSYS2 CLANG64. "PS4" = real console, firmware 9.00, GoldHEN. Latest M3/G1 results below are summarized from console logs provided by the maintainer; raw logs and package files are not committed. No real game code was used anywhere.

## M2: synthetic PowerPC through XenonRecomp, run on PS4
- Sandbox: PASS, 12 checks.
- PC build: PASS after one fix. First build failed in the PS4 libc++ `<cmath>` (no global `abs(int)`); fixed by a force-included `ps4_compat.h`.
- **PS4: PASS, 12 of 12 checks** (reported by the maintainer from the on-screen pages): guest memory 16 MiB at `0x82000000`, function table, loop, direct and indirect call, link register, big-endian loads/stores, results equal to hand-computed numbers and to a native C++ model.
- The "speed" line (about 1.7 G loop iterations per second) is NOT a benchmark: the compiler may shortcut the loop.
- Found by this test: upstream XenonRecomp crashes if `out_directory_path` does not exist (null `FILE*`). A fix exists in the sandbox; the test scripts create the folder instead.

## M3: kernel layer tranche 1 (source in `src/kernel/`, tests in `tests/test_kernel.cpp`)
- Sandbox: 89 checks PASS (g++ ASan+UBSan, no warnings). The four-thread critical-section test ran clean under TSan (3 runs). Both threaded and `HULK_NO_THREADS` builds compile and pass the synthetic M3 run (15 checks).
- Synthetic M3 run (guest code calling imports through thunks): sandbox PASS. Measured on the sandbox only: 62 ns per guest-to-kernel import call with threads, 81 ns without (single thread, previous linear registry lookup). This is not a PS4 number.
- Host verification on 2026-12-21: CMake 3.28.3 + GCC 13.3.0 build and test PASS; all 3 CTest targets passed. Kernel registry now uses ordinal direct-index lookup and name hash lookup instead of a linear scan.
- PC build of the PS4 M3 package needed three fixes, each from a real compiler error on the PC: `nanosleep` undeclared in libc++ threading support, then `usleep` and `CLOCK_REALTIME` missing from the PS4 headers. After the third fix a build folder `m3-test-<time>` was produced on the PC.
- **PS4 run of M3: PASS, 15/15 checks** (maintainer-provided log; package run `run-20261221-012626`). The log measures 1,000,000 single-thread calls from synthetic guest code through the thunk and ordinal dispatch in 0.036 s (**36 ns/call**), versus the earlier reported PS4 result of 394 ns/call (about 10.9x faster). This is a repeated call to one cheap function; it is not a representative kernel workload or an end-to-end game benchmark. The captured output contains stale text claiming the lookup is a linear scan; current registry source uses direct ordinal indexing, and the maintainer reports correcting that output text separately. M3 PKG build exited 0; new hash prefix `87f59910…`, earlier prefix `b91704d2…`.
- Registry coverage against the real Hulk import list (294 XAM + 343 kernel): UNKNOWN (not cross-checked).

## G1: graphics experiment
- **PS4 run of G1: PASS** (maintainer-provided log; same package run). 211 frames shown; average 16.68 ms, min 15.95 ms, max 17.05 ms; 0/201 frames over 20 ms; 59.9 FPS; CPU fill average 2.69 ms, max 3.58 ms. The pad reported 26 button changes; Cross (`0x4000`) stopped the run at frame 210. Other raw masks (`0x400`, `0x800`, and combinations) are not assigned button names. G1 PKG build exited 0. This test is CPU-drawn presentation/input/timing only; no GPU rendering or Xenos work is validated.
- Facts taken from the maintainer's grep of the OpenOrbis headers: pixel format `A8B8G8R8_SRGB = 0x80002200`, tiling `TILE = 0`, `LINEAR = 1`, flip `VSYNC = 1`, `ORBIS_VIDEO_USER_MAIN = 0xFF`, bus main `0`; pad and user-service functions as declared. The `OrbisPadData` body was not visible in the grep, so the experiment treats its first 32-bit word as the button mask and prints raw values.

## Still not done (no claims)
No Hulk EBOOT or PKG. The real game code has never been decrypted, loaded or recompiled by this project. More than 600 imports remain outside the 22 partial kernel handlers (all XAM functions remain unimplemented). Xenos graphics translation: feasibility UNKNOWN. G1's 59.9 FPS is a vsync-limited result for simple CPU-drawn content, not a game-performance or Xenos benchmark.
