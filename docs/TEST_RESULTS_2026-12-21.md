# Test results 2026-12-20 / 2026-12-21 (M2, M3, G1)

Labels: PASS / FAIL / UNKNOWN. "Sandbox" = Linux, clang 18 / g++ 13, synthetic data. "PC" = maintainer's Windows 10 + MSYS2 CLANG64. "PS4" = real console, firmware 9.00, GoldHEN. "Maintainer-reported" means the console result was reported by the maintainer but its raw console output is not included here. No real game code was used anywhere.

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
- **PS4 run of M3: PASS (maintainer-reported 2026-12-20).** The synthetic guest-to-kernel test ran successfully; the report did not include the exact console check count or raw output. This does not mean the kernel layer is complete or that Hulk imports are covered.
- Registry coverage against the real Hulk import list (294 XAM + 343 kernel): UNKNOWN (not cross-checked).

## G1: graphics experiment
- **PS4 run of G1: PASS (maintainer-reported 2026-12-20).** The graphics experiment ran successfully on the console. Exact frame-time measurements, pad values, and raw console output were not supplied, so none are claimed here. The test uses CPU-drawn frames; no GPU or Xenos work is validated.
- Facts taken from the maintainer's grep of the OpenOrbis headers: pixel format `A8B8G8R8_SRGB = 0x80002200`, tiling `TILE = 0`, `LINEAR = 1`, flip `VSYNC = 1`, `ORBIS_VIDEO_USER_MAIN = 0xFF`, bus main `0`; pad and user-service functions as declared. The `OrbisPadData` body was not visible in the grep, so the experiment treats its first 32-bit word as the button mask and prints raw values.

## Still not done (no claims)
No Hulk EBOOT or PKG. The real game code has never been decrypted, loaded or recompiled by this project. More than 600 imports remain outside the 22 partial kernel handlers (all XAM functions remain unimplemented). Xenos graphics translation: feasibility UNKNOWN. No measured 60 FPS claim is established by G1.
