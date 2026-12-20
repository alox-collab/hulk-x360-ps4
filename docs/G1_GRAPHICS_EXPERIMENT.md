# G1: first PS4 graphics experiment

Purpose: find out what the public toolchain lets homebrew do on screen, before any Xbox 360 GPU work.
What it does: two 1920x1080 display buffers in direct memory, CPU-drawn colour bars and a moving square, `sceVideoOutSubmitFlip` at vsync for up to 600 frames, controller reads (raw button mask shown), per-frame time and CPU fill time statistics, results in dialogs and `/data/hulk_gfx_log.txt`. Cross ends the run early.
What it does NOT do: use the GPU, translate any Xenos command, or draw Hulk content.
Build: `bash ~/g1-build.sh` after unzipping the package (links `-lSceVideoOut -lScePad -lSceUserService` by editing the copied sample Makefile only).
Status: **PS4 PASS**, from the maintainer-provided console log (package run `run-20261221-012626`). The log reports
211 frames shown; 16.68 ms average, 15.95 ms minimum, and 17.05 ms maximum frame time; 0 of 201 measured frames over
20 ms; average 59.9 FPS; and CPU fill time of 2.69 ms average / 3.58 ms maximum. It records 26 controller button
changes, with Cross (`0x4000`) stopping the test at frame 210. Other observed masks (`0x400`, `0x800`, and
combinations) are not mapped to button names. The raw console log is not committed. This result is for the CPU-drawn
graphics experiment only, not GPU rendering or Xenos translation.
Questions it answers: does video out work from homebrew; is the frame time steady at 16.7 ms; how long does a CPU fill of 8 MiB take; does the pad return data.
Next: investigate a documented, public GPU-side rendering path (currently UNKNOWN), then define a measurement plan
for Xenos-style command translation using synthetic workloads.
