# Milestone M1: measure the PS4 with `hulk_probe_ps4`

Status (2026-12-20): **v0.4 built with OpenOrbis and run on a PS4 (firmware 9.00); all probe questions answered. Results are in `docs/TEST_RESULTS_2026-12-19.md`.**
Checks done so far (sandbox, Linux): the portable logic compiles without warnings and runs (`-DHULK_PROBE_HOST`); the console branch passes a syntax check against stand-in headers only. The real OpenOrbis build and a first console run have since succeeded (see the status line above).

## What it measures
CPU feature flags (Jaguar should report no AVX2/BMI), page size, large anonymous `mmap` sizes (64 MiB to 2048 MiB, only the first 64 MiB touched), whether the address hint `0x82000000` is honoured, memory copy speed, a rough integer loop speed. Threads are off by default (`-DHULK_PROBE_THREADS=1`, untested).

## Output
- Message dialogs in pages on the TV (read them, then leave with the PS button).
- A log file `/data/hulk_probe_log.txt` with a `STEP n` line written before each risky step. If the app crashes, the last line shows where. Copy it with FTP.

## Build (MSYS2 CLANG64, OpenOrbis release installed)
```
export OO_PS4_TOOLCHAIN=/path/to/OpenOrbis/PS4Toolchain   # your own install folder
export PATH="$PATH:/c/Program Files/dotnet"
export DOTNET_ROLL_FORWARD=Major
bash tools/ps4-m1/make-probe-project.sh            # creates ~/m1/probe from the pristine dialogs sample
cd ~/m1/probe/samples/hulk_probe
make CC=clang CCX=clang++ LD=ld.lld CDIR=windows
```
Result: `IV0000-BREW00099_00-HULKPROBE0000000.pkg`. Install it like the earlier samples.

## Running
The screen stays black or on the console's display prompt while the tests run (expected tens of seconds; the integer loop is the longest). If nothing appears after about 2 minutes, leave with the PS button and read the log: the last `STEP`/`try mmap` line is where it stopped.

## Licence note
`main.c` is written for this project. It uses the same OpenOrbis dialog API calls as the toolchain's sample, but its code is not copied from the sample.

## Not claimed
Numbers from this probe describe the PS4 test environment only. They are not a Hulk result.

## Version 0.2 (M1b, 2026-12-20): direct memory and thread scaling
Status: **written, NOT yet built with OpenOrbis or run on the PS4.** Checked so far: portable part compiled and run on Linux (2-core sandbox, no warnings), console branch syntax-checked against stand-in headers that copy the declarations from the maintainer's `libkernel.h`.

New in 0.2:
- Kernel info: total direct memory, raw CPU frequency value, CPU mode, flexible memory available (this call's header declaration differs from the real function, so its result is UNVERIFIED).
- Direct memory: allocate, map, write and read back a pattern, in 256 MiB steps up to 3 GiB; stops at the first failure and prints the return code in hex. Memory type 0 and protection 3 are numeric guesses until the first run.
- Thread scaling: 1, 2, 4 and 6 threads each do the same fixed integer work; wall time shows how many cores really run in parallel. Started with `scePthreadCreate`, no join (not found in the header listing); completion is counted atomically.
- Results so far are shown in dialogs BEFORE the thread test, so a crash in the thread test keeps the first numbers. The log file gets a `STEP n` line before each step.

Run: `bash tools/ps4-m1/make-probe-project.sh ~/m1/probe2` (a new target folder; the script refuses an existing one), then the same `make` line as above.
Risks: a failed direct-memory call returns a code and the probe stops that step; a crash would end the app (not the console) and the log shows the last step.

## Version 0.3 (M1c, 2026-12-20): explain the thread timing, test the guest address space
Status: **written, NOT yet built with OpenOrbis or run on the PS4.** Host-tested on a 2-core Linux sandbox (thread times scale as expected there); console branch syntax-checked against stand-in headers.

Why: the 0.2 run on the PS4 gave thread timings that grow much faster than the thread count (1: 0.03 s, 2: 0.29 s, 4: 1.10 s, 6: 1.55 s) and are unexplained.

New in 0.3:
- Clock check: a 0.5 s `usleep` measured with `clock_gettime` and the CPU tick counter. If the clock is wrong, the old timings are explained.
- Thread test: the main thread sleeps while waiting (it no longer spins), each thread reports its own run time, and the thread counts run as 1, 2, 4, 6, 1, 6 to expose ordering effects.
- Virtual reservation: 1, 2, 4 and 8 GiB `PROT_NONE` reservations.
- Guest base: 512 MiB of direct memory mapped at `0x82000000` with `MAP_FIXED` (value 0x10 UNVERIFIED), 8 MiB written and read at each end.
- Suggested extra run: build with `EXTRAFLAGS="-O2"` as well, because the sample Makefile builds without optimisation.

## Version 0.4 (M1d, 2026-12-20): correct clock, thread parallelism, more fixed regions
Status: **written, NOT yet built with OpenOrbis or run on the PS4.** Host-tested on a 2-core Linux sandbox; console branch syntax-checked against stand-in headers.

Why: the 0.3 run showed that `clock_gettime(1)` did not advance during a 0.5 s sleep on the console, so thread timings were CPU-time numbers and could not show whether threads run in parallel.

New in 0.4:
- Clock selection: ids 1, 4 and 0 are each measured across `usleep(200000)` next to the CPU tick counter. The first clock that reads about 0.2 s is used. If none does, the tick counter at an assumed 1.6 GHz is used and the log says so.
- The thread test then runs with that clock (counts 1, 2, 4, 6, 1, 6, per-thread times). Real parallelism shows as roughly equal times for all counts up to the number of usable cores.
- Fixed 32 MiB direct-memory mappings at 0x10000000, 0x40000000, 0x70000000, 0x90000000, 0xA0000000, 0xC0000000 and 0xE0000000 (common 32-bit test addresses, no claim about any layout), each with a pattern check at both ends.
