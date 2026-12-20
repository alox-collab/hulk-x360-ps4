# XenonRecomp hardening: test results (2026-12-19)

Scope: patches in `tools/xenonrecomp-hardening/` against upstream XenonRecomp
(base `ddd128b`). All automated tests use **synthetic data only**. No
decryption, no decompression and no code loading was done on any game file.

## Windows / MSYS2 CLANG64 (run by the maintainer, real results)

| Step | Result |
|---|---|
| Phase 1 patches (6) applied | PASS |
| Phase 1 tests | PASS 5/5 after adding `#include <cstdlib>` to `xex_loader_synthetic_test.cpp` (a defect in the first package; fixed in a later package revision) |
| Phase 2 patches (4) applied on branch `hulk/phase2-analysis` | PASS |
| Phase 2 tests | PASS 7/7 |
| Patch 0005 (relax basic-compression size check) applied | PASS |
| Tests after 0005 | PASS 7/7 |

## XexReport on the retail Hulk `default.xex` (metadata only)

The tool reads headers only. It never decrypts, decompresses or loads.

- Before 0005: stage 1 PASS, stage 2 FAIL ("output smaller than declared image
  size"). Cause: the check was stricter than the loader, which sizes the image
  from the basic-compression block sums (here 21594112 vs declared 21626880,
  difference 32768). Fixed by 0005; overflow and size-limit checks kept.
- After 0005: stage 1 PASS, stage 2 PASS. 0 FAIL, 1 WARNING.

| Field | Value |
|---|---|
| Title ID | 534507F1 |
| Entry point / image base | 0x824C6710 / 0x82000000 |
| Original PE name | bruce.exe |
| Encryption / compression | normal / basic (5 blocks) |
| Imports | xam.xex 294, xboxkrnl.exe 343, total 637 |

WARNING: payload uses normal encryption. Anything beyond metadata needs a
maintainer decision. No code from the game has been read.

## Not done (UNKNOWN)

- No PS4 build or run of any kind. No EBOOT, PKG or PS4 test exists.
- `ps4-probe/hulk_probe.c` was compiled and run on Linux only.
- No ASan/UBSan run; no direct unit tests for `Recompiler::Analyse()`.
- The NORMAL-compression block bounds are code-reviewed, not fixture-tested.

## M0: OpenOrbis toolchain, build and run on a real PS4 (2026-12-20)

Host: Windows 10, MSYS2 CLANG64, clang/lld 23.1.5, OpenOrbis release `toolchain-llvm-18.tar.gz` (v0.5.4; SHA-256 checked against the release page).
Target: PS4 CUH-11xx, firmware 9.00, GoldHEN.

| Step | Result | Evidence |
|---|---|---|
| Compile and link `hello_world` with clang 23 | PASS | `make` exit 0, `eboot.bin` 1,211,200 bytes |
| Package `hello_world` (`PkgTool` via .NET 6 with `DOTNET_ROLL_FORWARD=Major`) | PASS | 6,619,136-byte PKG |
| Install `hello_world` on the PS4 | PASS | Home-menu tile and "Ready to use" notice (photo) |
| Run `hello_world` | UNKNOWN | Only the console's first-launch "Adjust display area" screen was seen. The sample may log only to a debug channel |
| Build, install and run `dialogs` sample | PASS (maintainer report) | The app started and showed its own Yes/No dialog ("Do you like OpenOrbis?", default focus on No). The maintainer remembers the second message as "User doesn't like OpenOrbis" (the No branch), then a black screen (the sample loops forever); left with the PS button. Photos show the install notice and the console's display-area prompt, not the dialogs |

Build notes:
- A source checkout of OpenOrbis is not enough: the release package supplies `lib/` (crt1.o, libc, libc++) and `include/c++/v1`.
- The sample Makefile knows only Linux and macOS. On MSYS2 pass `CC=clang CCX=clang++ LD=ld.lld CDIR=windows`.
- Copy `samples/_common` next to the sample (the sample includes `../../_common/log.h`).
- `PkgTool.Core` asks for .NET Core 3.0. `DOTNET_ROLL_FORWARD=Major` let it run on an installed .NET 6.

This proves the PS4 homebrew toolchain works on this PC and console. It says nothing about Hulk.

## M1: `hulk_probe_ps4` first run on the PS4 (2026-12-20)

Built with OpenOrbis on the maintainer's Windows PC, installed as a fake PKG on PS4 firmware 9.00 with GoldHEN, run once. Numbers were copied by the maintainer from the on-screen dialog pages (two pages). One run only. Threads were off. The log file `/data/hulk_probe_log.txt` opened ("log: ok"); its contents were not copied.

| Measurement | Result |
|---|---|
| CPU vendor | AuthenticAMD |
| SSE2 / SSE3 / SSSE3 / SSE4.1 / SSE4.2 / POPCNT | all present |
| AVX / F16C | present (CPUID bit; whether the OS enables AVX state is UNKNOWN) |
| FMA / AVX2 / BMI2 | absent |
| BMI1 | present |
| Page size | 16384 bytes |
| Anonymous `mmap` via the C library | 64, 128, 256 MiB ok; 512, 1024, 1536, 2048 MiB FAILED |
| `mmap` hint `0x82000000` (16 MiB) | returned the exact address |
| `memcpy` (rough, 8 x 32 MiB) | 2782 MiB/s |
| Integer loop (rough) | 144 M iterations/s |

Reading (see limits):
- The feature set is consistent with a Jaguar-class CPU: no AVX2, no FMA. Generated code must not assume AVX2 or FMA.
- The page size is 16 KiB, not 4 KiB. Host code that assumes 4 KiB pages needs checking.
- The 256 to 512 MiB `mmap` limit is a limit of this allocation path (C library `mmap`). It is NOT the console's total memory. The PS4 also has direct memory, which this probe did not use. Total usable memory is UNKNOWN until a direct-memory probe runs.
- The Xbox 360 base address `0x82000000` can be mapped at its exact address (16 MiB tested, only that address checked).
- The speed numbers are rough single runs. The integer loop uses a `volatile` variable, so it measures load/store plus multiply latency, not general CPU speed. Do not compare them with other machines as a benchmark.

Not a Hulk result. No game code or data was involved.

## M1b: `hulk_probe_ps4` 0.2 on the PS4 (2026-12-20)

Same setup as the first run. The maintainer copied the log text and the four dialog pages; they match. One run.

| Measurement | Result |
|---|---|
| Direct memory total reported by the kernel | 4608 MiB |
| Direct memory allocated, mapped, written and read back | 3072 MiB in 12 steps of 256 MiB, no failure (the probe's cap; real limit is between 3072 and 4608 MiB, not measured). Pattern checked in the first 8 MiB of each chunk only (bad=0) |
| Flexible memory available (call used with a pointer passed as an integer; header declaration differs) | 440 MiB, return code 0 |
| C-library `mmap` | 64/128/256 MiB ok, 512 MiB failed (consistent with the 440 MiB flexible budget) |
| CPU frequency (raw value) | 1600000000 |
| CPU mode | 2 (meaning UNKNOWN) |
| `memcpy` (rough) | 2834 MiB/s |
| Thread test, same fixed work per thread | 1 thread 0.03 s; 2 threads 0.29 s; 4 threads 1.10 s; 6 threads 1.55 s; all threads were created |

Reading and limits:
- At least 3 GiB of direct memory can be allocated and used by the CPU on this setup. That is enough in principle for a 512 MB Xbox 360 guest address space plus host data. Not tested: mapping it at a fixed guest address, GPU access, what happens when a game also needs video memory.
- The thread timings are **UNRELIABLE and UNEXPLAINED**. If cores ran in parallel the four times should be similar. Candidates: threads sharing one core, the spinning main thread taking time, clock behaviour, unoptimised code. The 1-thread time is also faster than expected for unoptimised code at 1.6 GHz. No conclusion about core count is drawn.

## M1c: `hulk_probe_ps4` 0.3 on the PS4 (2026-12-20)

Same setup. Log text and five dialog pages copied by the maintainer. One run.

| Measurement | Result |
|---|---|
| Fixed mapping of 512 MiB direct memory at `0x82000000` (flag 0x10, value unverified) | return code 0, returned address exactly `0x82000000`; 8 MiB at each end written and read back, 0 errors |
| Direct memory after that mapping | another 3072 MiB allocated, mapped and checked (first 8 MiB of each chunk), no failure |
| PROT_NONE reservation through C-library `mmap`: 1, 2, 4, 8 GiB | all FAILED (this route is limited by the 440 MiB flexible budget) |
| `mmap` hint at `0x82000000` | "other address" (expected: the fixed mapping already occupies it) |
| Clock check | `usleep(500000)` measured as 0.000 s by `clock_gettime(CLOCK_MONOTONIC)`; computed tick-counter rate 798189914 "MHz" |
| Thread test (per-thread and total times) | 1 thread 0.27 s; 2: 0.53; 4: 1.06; 6: 1.60 (about n x 0.27) |

Reading and limits:
- The clock result shows the timer used so far does NOT measure wall time on this console: it did not advance during a half-second sleep. Inference: the tick counter advanced about 0.5 s worth at 1.6 GHz while that clock advanced about 1 microsecond. Leading hypothesis (UNVERIFIED): clock id 1 means a CPU-time clock on the console's kernel. A fix is in the next probe version.
- Consequence: all time-based numbers so far (thread timings, memcpy, integer loop) are CPU-time numbers. For one busy thread they should be close to wall time; the thread timings cannot say whether threads ran in parallel. The earlier statement that thread timing was "unexplained" is now partly explained (clock), but parallelism is still UNKNOWN.
- Guest address space: a fixed 512 MiB mapping at the Xbox 360 image base works. Whether other guest address ranges can be mapped at identity addresses is not yet tested.

## M1d: `hulk_probe_ps4` 0.4 on the PS4 (2026-12-20)

Same setup. Log text and seven dialog pages copied by the maintainer (one dialog line was clipped on page 2; the log has it in full). One run.

| Measurement | Result |
|---|---|
| Clock ids across `usleep(200000)` | id 1: 0.0000 s; id 4: 0.2010 s; id 0: 0.2009 s. CPU tick counter: 0.1995 to 0.2002 s at 1.6 GHz. Probe used id 4 |
| Thread test with clock 4 (same fixed work per thread) | 1, 2, 4 and 6 threads: wall 0.27 s in every case; every thread 0.26 to 0.27 s; repeated 1 and 6: same |
| Fixed 32 MiB direct-memory mappings (flag 0x10) at `0x10000000`, `0x40000000`, `0x70000000`, `0x90000000`, `0xA0000000`, `0xC0000000`, `0xE0000000` | all mapped at the exact address; 1 MiB written and read back at each end; 0 errors |
| Fixed 512 MiB at `0x82000000` | exact address, 0 errors (as in 0.3) |
| Direct memory after those mappings | 3072 MiB more allocated and checked; no failure (about 3.8 GiB in total of the 4608 MiB reported) |
| C-library `mmap` / PROT_NONE reservations | unchanged: 512 MiB fails; 1, 2, 4, 8 GiB reservations fail |
| `memcpy` (single thread, rough) | 2790 MiB/s |

Reading and limits:
- Confirmed: on this console `clock_gettime` id 1 does not advance during sleep (it behaves like a CPU-time clock); id 4 and id 0 track real time. The C library's `CLOCK_MONOTONIC` constant is 1, so code that uses it, possibly including `std::chrono::steady_clock` in libc++, may measure CPU time here. UNTESTED for `steady_clock`. Runtime code for this project should use clock id 4 explicitly.
- Threads: at least 6 threads run in parallel with default attributes. Limits: 7 or more not tested; the work was register-only integer code, so memory and cache contention are not covered.
- Address space: the console accepts fixed mappings at the exact addresses tested. Not tested: the full size of each region, addresses below `0x10000000`, how much the GPU needs, behaviour under sustained load.
- A single 4 GiB reservation is not available through `mmap`. Identity mapping (guest address equals host address) with fixed direct-memory mappings is the route that works so far.
- The 7-page dialog text matches the log.

M1 conclusion: the console facts needed to plan a first runtime are now measured. This is not a Hulk result.
