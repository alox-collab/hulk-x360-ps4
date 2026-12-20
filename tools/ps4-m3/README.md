# M3: synthetic guest code calling the kernel layer (no game data)

Recompiled synthetic PowerPC code calls Xbox kernel imports (time, virtual memory, critical sections, events, one
deliberately unimplemented import) through thunk addresses; the thunks dispatch into `src/kernel`. Also measures
the guest->kernel call cost.

Results: host (Linux sandbox) PASS, 15 checks, with and without threads. The maintainer-provided PS4 log reports
**15/15 PASS** and measures 1,000,000 single-thread guest-to-kernel calls in 0.036 s (36 ns/call). This is one cheap
synthetic function, not a general kernel-call performance claim. The captured log has a stale parenthetical calling
the ordinal lookup a linear scan; the current registry uses direct ordinal indexing.
Build on Windows: copy `m3-build.sh` to `~/m3-build.sh`, run `bash ~/m3-build.sh` (needs SIMDe from your XenonRecomp tree).
The PS4 build uses `-DHULK_NO_THREADS` (threads on the PS4 come later through scePthread; ExCreateThread then returns NOT_IMPLEMENTED).
Regenerate sources: `python3 make_synthetic_m3.py out/` then the patched XenonRecomp (needs the output folder to exist).
