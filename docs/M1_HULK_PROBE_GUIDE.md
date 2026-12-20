# Milestone M1: measure the PS4 with `hulk_probe_ps4`

Status (2026-12-20): **built with OpenOrbis and run once on a PS4 (firmware 9.00). Results are in `docs/TEST_RESULTS_2026-12-19.md`. Direct memory and threads are not measured yet.**
Checks done so far (sandbox, Linux): the portable logic compiles without warnings and runs (`-DHULK_PROBE_HOST`); the console branch passes a syntax check against stand-in headers only. The real OpenOrbis build and a first console run have since succeeded (see the status line above).

## What it measures
CPU feature flags (Jaguar should report no AVX2/BMI), page size, large anonymous `mmap` sizes (64 MiB to 2048 MiB, only the first 64 MiB touched), whether the address hint `0x82000000` is honoured, memory copy speed, a rough integer loop speed. Threads are off by default (`-DHULK_PROBE_THREADS=1`, untested).

## Output
- Message dialogs in pages on the TV (read them, then leave with the PS button).
- A log file `/data/hulk_probe_log.txt` with a `STEP n` line written before each risky step. If the app crashes, the last line shows where. Copy it with FTP.

## Build (MSYS2 CLANG64, OpenOrbis release installed)
```
export OO_PS4_TOOLCHAIN=/d/job-stuff-fun/OpenOrbis/PS4Toolchain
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
