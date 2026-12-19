#!/usr/bin/env bash
# Read-only check of the host tools needed for PS4 milestone M0 (OpenOrbis hello_world).
# Installs nothing, changes nothing, uses no network. Prints PASS / FAIL / WARNING.
# Run in MSYS2 CLANG64:  bash tools/ps4-m0/check-m0-env.sh
fails=0
row() { printf '  [%-7s] %s\n' "$1" "$2"; [ "$1" = FAIL ] && fails=$((fails+1)); }

echo "== host tools =="
for t in clang ld.lld python3 git cmake make; do
  if p=$(command -v "$t" 2>/dev/null); then
    v=$("$t" --version 2>&1 | head -1)
    row PASS "$t: $v"
  else
    case "$t" in make) row WARNING "make not found (needed only if the sample uses its Makefile)";;
                 *)    row FAIL "$t not found";; esac
  fi
done

echo "== .NET runtime (needed by LibOrbisPkg) =="
if command -v dotnet >/dev/null 2>&1; then
  row PASS "dotnet: $(dotnet --list-runtimes 2>&1 | head -3 | tr '\n' ';')"
else
  row WARNING "dotnet not on PATH in this shell. Check Windows 'Apps & features' for .NET Core 3.0 runtime"
fi

echo "== OpenOrbis toolchain =="
if [ -z "${OO_PS4_TOOLCHAIN:-}" ]; then
  row FAIL "OO_PS4_TOOLCHAIN is not set (set it to the toolchain folder; open a NEW shell afterwards)"
else
  d=$(cygpath -u "$OO_PS4_TOOLCHAIN" 2>/dev/null || echo "$OO_PS4_TOOLCHAIN")
  if [ -d "$d" ]; then
    row PASS "OO_PS4_TOOLCHAIN folder exists"
    for n in create-fself create-gp4 ; do
      f=$(find "$d" -maxdepth 4 -iname "$n*" 2>/dev/null | head -1)
      if [ -n "$f" ]; then row PASS "found $n (${f#$d/})"; else row FAIL "$n not found under toolchain"; fi
    done
    f=$(find "$d" -maxdepth 4 -iname "LibOrbisPkg*" 2>/dev/null | head -1)
    if [ -n "$f" ]; then row PASS "found LibOrbisPkg (${f#$d/})"; else row WARNING "LibOrbisPkg not found (name may differ)"; fi
    [ -d "$d/samples/hello_world" ] && row PASS "samples/hello_world present" \
      || row WARNING "samples/hello_world not found here (may be in the source repo, not the release)"
    [ -d "$d/include" ] && row PASS "include/ present" || row FAIL "include/ missing"
  else
    row FAIL "OO_PS4_TOOLCHAIN points to a folder that does not exist"
  fi
fi
echo
if [ "$fails" -eq 0 ]; then echo "Result: no FAIL rows. This proves tools exist, NOT that a PS4 build works."; exit 0
else echo "Result: $fails FAIL row(s)."; exit 2; fi
