# G1: first PS4 graphics experiment

Purpose: find out what the public toolchain lets homebrew do on screen, before any Xbox 360 GPU work.
What it does: two 1920x1080 display buffers in direct memory, CPU-drawn colour bars and a moving square, `sceVideoOutSubmitFlip` at vsync for 600 frames, controller read (raw button mask shown), per-frame time and CPU fill time statistics, results in dialogs and `/data/hulk_gfx_log.txt`.
What it does NOT do: use the GPU, translate any Xenos command, or draw Hulk content.
Build: `bash ~/g1-build.sh` after unzipping the package (links `-lSceVideoOut -lScePad -lSceUserService` by editing the copied sample Makefile only).
Status: **PS4 PASS, reported by the maintainer on 2026-12-20**. The console output/log was not included with the
report, so details such as measured frame timing and pad values are not asserted here. This result is for the
CPU-drawn graphics experiment only, not GPU rendering or Xenos translation.
Questions it answers: does video out work from homebrew; is the frame time steady at 16.7 ms; how long does a CPU fill of 8 MiB take; does the pad return data.
Next: investigate a documented, public GPU-side rendering path (currently UNKNOWN), then define a measurement plan
for Xenos-style command translation using synthetic workloads.
