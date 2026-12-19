# Using PowerShell instead of MSYS2 (UNTESTED: I have no PowerShell in my sandbox)

MSYS2 stays untouched. The script only adds `C:\msys64\clang64\bin` to PATH inside the PowerShell window you run it in.
Building uses a separate folder `build-hulk-ps` in the repo (your in-tree MSYS2 build is not touched, nothing is deleted).
Using `--parallel 2` to keep the load low while your other MSYS2 project runs.

1. Unzip the package, e.g. to `C:\Users\<you>\hulk-xenonrecomp-hardening`.
2. Open PowerShell (normal, not admin). Set two variables:
```
$pkg  = "C:\Users\<you>\hulk-xenonrecomp-hardening"
$repo = "C:\msys64\home\<you>\XenonRecomp"
```
3. Dry run (changes nothing):
```
powershell -NoProfile -ExecutionPolicy Bypass -File "$pkg\scripts\hulk.ps1" -Action check -Repo $repo
```
4. Apply the set it recommends (all-or-nothing):
```
powershell -NoProfile -ExecutionPolicy Bypass -File "$pkg\scripts\hulk.ps1" -Action apply -Repo $repo -Set local-aware
```
5. Build and run the synthetic tests:
```
powershell -NoProfile -ExecutionPolicy Bypass -File "$pkg\scripts\hulk.ps1" -Action test -Repo $repo
```
Paste the full output of each step. If PowerShell says the path is wrong, check where your MSYS2 home really is (`dir C:\msys64\home`).
If `git` is not found, open "Git Bash"-independent PowerShell where Git for Windows is on PATH, or use `C:\Program Files\Git\cmd`.
Safety: `-ExecutionPolicy Bypass` applies to that one command only; the system policy is not changed.
