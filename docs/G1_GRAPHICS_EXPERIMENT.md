# G1: first PS4 graphics experiment

Purpose: find out what the public toolchain lets homebrew do on screen, before any Xbox 360 GPU work.
What it does: two 1920x1080 display buffers in direct memory, CPU-drawn colour bars and a moving square, `sceVideoOutSubmitFlip` at vsync for 600 frames, controller read (raw button mask shown), per-frame time and CPU fill time statistics, results in dialogs and `/data/hulk_gfx_log.txt`.
What it does NOT do: use the GPU, translate any Xenos command, or draw Hulk content.
Build: `bash ~/g1-build.sh` after unzipping the package (links `-lSceVideoOut -lScePad -lSceUserService` by editing the copied sample Makefile only).
Status: written, UNKNOWN on PC and PS4.
Questions it answers: does video out work from homebrew; is the frame time steady at 16.7 ms; how long does a CPU fill of 8 MiB take; does the pad return data.
Next after it passes: GPU-side draw (needs a public path to the PS4 GPU: UNKNOWN), then a measurement plan for Xenos-style command translation using synthetic workloads.
