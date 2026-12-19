# PowerShell version of check / apply / test. No MSYS2 terminal needed.
# Works in Windows PowerShell 5.1 and PowerShell 7. Needs Git for Windows (git on PATH).
# For 'test' it borrows the MSYS2 CLANG64 compiler tools by adding C:\msys64\clang64\bin to PATH
# for THIS PowerShell window only. It does not start or touch any MSYS2 shell or its processes.
#
# Usage (run from anywhere):
#   powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\hulk.ps1 -Action check -Repo C:\msys64\home\<you>\XenonRecomp
#   ... -Action apply -Set local-aware   (or upstream)   [-Partial]
#   ... -Action test
# Never runs: git reset, git clean, git checkout, git stash, or any delete.
param(
  [Parameter(Mandatory=$true)][ValidateSet('check','apply','test')][string]$Action,
  [Parameter(Mandatory=$true)][string]$Repo,
  [ValidateSet('upstream','local-aware')][string]$Set = '',
  [switch]$Partial,
  [string]$Msys2Root = 'C:\msys64',
  [string]$BuildDir = 'build-hulk-ps'
)
$ErrorActionPreference = 'Continue'
$Pkg = Split-Path -Parent $PSScriptRoot
$BasePrefix = 'ddd128b'

if (-not (Get-Command git -ErrorAction SilentlyContinue)) { Write-Host 'ERROR: git not found on PATH (install/enable Git for Windows).'; exit 1 }
if (-not (Test-Path $Repo)) { Write-Host "ERROR: folder not found: $Repo"; exit 1 }
Set-Location $Repo
git rev-parse --git-dir *> $null
if ($LASTEXITCODE -ne 0) { Write-Host 'ERROR: not a git folder.'; exit 1 }
$top = (git rev-parse --show-toplevel).Trim()
Set-Location $top
if (-not ((Test-Path 'XenonUtils\image.h') -and (Test-Path 'XenonRecomp\recompiler.cpp'))) { Write-Host 'ERROR: this is not the XenonRecomp folder.'; exit 1 }

function Get-Flags($patch) {
  $f = @('--whitespace=nowarn')
  if ($patch.Name -match 'tests-cmake|one-executable') { $f += '--ignore-whitespace' }
  return $f
}
function Test-Patch($patch) {
  $f = Get-Flags $patch
  git apply @f --check $patch.FullName *> $null
  return ($LASTEXITCODE -eq 0)
}
function Test-LocalPrecondition {
  return [bool](Select-String -Path 'XenonUtils\image.h' -Pattern 'const void\* *Find\(size_t address, size_t length\) const;' -Quiet)
}
function Get-Patches($set) { Get-ChildItem (Join-Path $Pkg "patches\$set") -Filter *.patch | Sort-Object Name }

if ($Action -eq 'check') {
  Write-Host "Repository : $top"
  Write-Host ("HEAD       : " + (git rev-parse --short HEAD).Trim() + "   (patches built against $BasePrefix)")
  git merge-base --is-ancestor $BasePrefix HEAD *> $null
  if ($LASTEXITCODE -eq 0) { Write-Host "Base       : $BasePrefix is an ancestor of HEAD" } else { Write-Host "Base       : WARNING $BasePrefix not in history (shallow clone or different fork)" }
  Write-Host ''; Write-Host 'Your modified/untracked files (preserved, not touched):'
  git status --short | ForEach-Object { Write-Host "  $_" }
  Write-Host ''
  $best = ''
  foreach ($set in 'upstream','local-aware') {
    Write-Host "== set: $set"
    $ok = 0; $patches = @(Get-Patches $set)
    foreach ($p in $patches) { if (Test-Patch $p) { Write-Host "   OK    $($p.Name)"; $ok++ } else { Write-Host "   FAIL  $($p.Name)" } }
    if ($set -eq 'local-aware' -and -not (Test-LocalPrecondition)) { Write-Host "   NOTE  image.h does not declare Find(address, length); local-aware set assumes it does."; $ok = -1 }
    Write-Host "   -> $ok/$($patches.Count) apply cleanly"
    if ($ok -eq $patches.Count -and $best -eq '') { $best = $set }
  }
  Write-Host ''
  if ($best -ne '') { Write-Host "RESULT: set '$best' applies completely. Next: -Action apply -Set $best"; exit 0 }
  else { Write-Host "RESULT: no complete set applies. See docs\INTEGRATION_GUIDE.md ('When a patch fails'). Nothing was changed."; exit 1 }
}

if ($Action -eq 'apply') {
  if ($Set -eq '') { Write-Host 'ERROR: pass -Set upstream or -Set local-aware'; exit 1 }
  if ($Set -eq 'local-aware' -and -not (Test-LocalPrecondition)) { Write-Host 'ERROR: image.h lacks the Find(address, length) declaration the local-aware set expects. Nothing changed.'; exit 1 }
  $patches = @(Get-Patches $Set)
  $bad = @($patches | Where-Object { -not (Test-Patch $_) })
  foreach ($b in $bad) { Write-Host "FAIL (check): $($b.Name)" }
  if ($bad.Count -gt 0 -and -not $Partial) { Write-Host "$($bad.Count) patch(es) do not apply. NOTHING was changed. Use -Partial to apply only the clean ones, or read docs\INTEGRATION_GUIDE.md."; exit 1 }
  $backup = Join-Path $env:USERPROFILE ("xenonrecomp-before-hulk-patch-" + (Get-Date -Format 'yyyyMMdd-HHmmss') + ".diff")
  git diff | Out-File -FilePath $backup -Encoding ascii
  Write-Host "Backup of your current tracked changes: $backup"
  $n = 0
  foreach ($p in $patches) {
    if (Test-Patch $p) { $f = Get-Flags $p; git apply @f $p.FullName; if ($LASTEXITCODE -eq 0) { Write-Host "APPLIED  $($p.Name)"; $n++ } else { Write-Host "ERROR applying $($p.Name)" } }
    else { Write-Host "SKIPPED  $($p.Name)" }
  }
  Write-Host "Applied $n patch(es). Nothing committed. Review: git status --short ; git diff"
  Write-Host 'New test files are ignored by XenonTests\.gitignore (*.cpp). To commit them: git add -f XenonTests/*_test.cpp'
  if ($bad.Count -gt 0) { Write-Host 'WARNING: partial apply. Skipped patches need manual integration; the build may fail until then.' }
  exit 0
}

if ($Action -eq 'test') {
  $bin = Join-Path $Msys2Root 'clang64\bin'
  if (-not (Test-Path (Join-Path $bin 'clang++.exe'))) { Write-Host "ERROR: $bin\clang++.exe not found. Pass -Msys2Root if MSYS2 is elsewhere."; exit 1 }
  $env:PATH = "$bin;$env:PATH"      # this window only
  foreach ($t in 'cmake','ninja','clang++','ctest') { if (-not (Get-Command $t -ErrorAction SilentlyContinue)) { Write-Host "ERROR: $t not found in $bin"; exit 1 } }
  Write-Host ("cmake  : " + (cmake --version | Select-Object -First 1))
  Write-Host ("clang++: " + (clang++ --version | Select-Object -First 1))
  Write-Host "Build folder (separate from your in-tree build; never deleted): $BuildDir"
  cmake -S . -B $BuildDir -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ "-DCMAKE_CXX_FLAGS=-include stdlib.h"
  if ($LASTEXITCODE -ne 0) { Write-Host 'CONFIGURE FAILED'; exit 2 }
  cmake --build $BuildDir --parallel 2
  if ($LASTEXITCODE -ne 0) { Write-Host 'BUILD FAILED'; exit 3 }
  ctest --test-dir "$BuildDir\XenonTests" --output-on-failure
  $rc = $LASTEXITCODE
  Write-Host 'These are SYNTHETIC tests. They do not load or analyse any real game file.'
  exit $rc
}
