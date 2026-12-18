# Test evidence matrix

| Area | Required evidence | Current status |
|---|---|---|
| CMake configure | Clean configure log and exit code | NOT VERIFIED |
| Full build | Build log and exit code | NOT VERIFIED |
| Unit tests | CTest output | NOT VERIFIED |
| CLI version | Captured `--version` output | NOT VERIFIED |
| Directory inventory | Synthetic fixture and expected output | PARTIAL FEATURE DESCRIBED; execution not verified here |
| Symlink handling | Fixture proving links are skipped | DOCUMENTED; test not verified |
| Hashing | Known test vectors and large-file test | PLANNED |
| XEX metadata | Synthetic valid/invalid fixtures | PLANNED |
| Archive identification | Signature fixtures and false-positive tests | PLANNED |
| PS4 runtime | Console test evidence | NOT DEMONSTRATED |

Update this table only when evidence is committed. Do not convert `NOT VERIFIED` into `PASS` based on a different project's build or a standalone compiler smoke test.
