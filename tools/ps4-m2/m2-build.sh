#!/usr/bin/env bash
# One step: build the M2 test PKG from a hulk-m2-test folder and save a copy next to your packages.
# Usage: bash ~/m2-build.sh
set -u
# Local settings live in ~/.hulk-env (not part of the repository). Example:
#   OO_PS4_TOOLCHAIN=/d/path/to/OpenOrbis/PS4Toolchain
#   HULK_WORK_DIR="/c/path/to/folder/with/the/unzipped/package"
#   DOTNET_DIR="/c/Program Files/dotnet"
[ -f "$HOME/.hulk-env" ] && . "$HOME/.hulk-env"
: "${OO_PS4_TOOLCHAIN:?set OO_PS4_TOOLCHAIN in ~/.hulk-env}"
: "${HULK_WORK_DIR:?set HULK_WORK_DIR in ~/.hulk-env}"
export OO_PS4_TOOLCHAIN
[ -n "${DOTNET_DIR:-}" ] && export PATH="$PATH:$DOTNET_DIR"
export DOTNET_ROLL_FORWARD=Major
D="$HULK_WORK_DIR"
mk=$(find "$D" -name make-m2-project.sh -path "*ps4-m2*" 2>/dev/null | head -1)
[ -n "$mk" ] || { echo "FAIL: make-m2-project.sh not found under $D"; exit 2; }
P=$(dirname "$(dirname "$(dirname "$mk")")")

ts=$(date +%Y%m%d-%H%M%S)
W="$HOME/m2/proj-$ts"
bash "$P/tools/ps4-m2/make-m2-project.sh" "$W" || { echo "FAIL: project script"; exit 2; }
simde=$(cat "$W/simde_dir.txt")
cd "$W/samples/hulk_m2" || exit 2
make CC=clang CCX=clang++ LD=ld.lld CDIR=windows EXTRAFLAGS="-include $W/samples/hulk_m2/hulk_m2/ps4_compat.h -O2 -msse4.2 -isystem $simde" > "$W/build.log" 2>&1
rc=$?
pkg=$(ls ./*.pkg 2>/dev/null | head -1)
if [ "$rc" -ne 0 ] || [ -z "$pkg" ]; then
  echo "FAIL: build exit code $rc. First errors in the log:"; grep -n -m 15 -E "error|Error" "$W/build.log"; echo "(full log: $W/build.log)"; exit 2
fi
pkg=${pkg#./}
out="$D/m2-test-$ts"
mkdir -p "$out" && cp "$pkg" "$W/build.log" "$out/"
( cd "$out" && sha256sum "$pkg" | tee SHA256.txt )
echo "OK: M2 test built and saved in: $out"
echo "Install the .pkg on the PS4. Page 1 must say: M2 RESULT: PASS or FAIL. Log: /data/hulk_m2_log.txt"
