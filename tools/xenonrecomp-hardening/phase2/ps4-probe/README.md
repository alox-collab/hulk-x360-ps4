# hulk_probe (diagnostic only)
Not the game, not a port. One C file. Tested on Linux only.
Optional host test (Linux or the plain MSYS shell with gcc; NOT the CLANG64/mingw shell, which has no mmap):
    gcc -std=c11 -O2 -Wall -Wextra -pthread hulk_probe.c -o hulk_probe
    ./hulk_probe probe_log.txt
For the PS4 it must be built with the OpenOrbis toolchain (milestone M1). That has not been done. Do not install anything for this without agreeing first.
