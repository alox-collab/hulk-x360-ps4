#!/usr/bin/env bash
# Builds the graphics experiment project from the PRISTINE OpenOrbis "dialogs" sample (copies only).
# Usage: bash tools/ps4-g1/make-g1-project.sh [target-dir]      (default: ~/g1/proj)
set -eu
: "${OO_PS4_TOOLCHAIN:?OO_PS4_TOOLCHAIN is not set}"
here=$(cd "$(dirname "$0")" && pwd)
src="$OO_PS4_TOOLCHAIN/samples/dialogs"
dst="${1:-$HOME/g1/proj}"
[ -d "$src" ] || { echo "FAIL: $src not found"; exit 2; }
[ -d "$OO_PS4_TOOLCHAIN/samples/_common" ] || { echo "FAIL: samples/_common not found"; exit 2; }
[ ! -e "$dst" ] || { echo "FAIL: $dst already exists (move or delete it yourself first)"; exit 2; }
mkdir -p "$dst/samples"
cp -r "$OO_PS4_TOOLCHAIN/samples/_common" "$dst/samples/"
cp -r "$src" "$dst/samples/hulk_gfx"
cd "$dst/samples/hulk_gfx"
mv dialogs hulk_gfx
rm -rf hulk_gfx/x64 eboot.bin pkg.gp4 ./*.pkg sce_sys/param.sfo
rm -f hulk_gfx/*.c hulk_gfx/*.cpp
cp "$here/hulk_gfx_ps4/main.cpp" hulk_gfx/main.cpp
cp "$here/../ps4-m2/runtime/ps4_compat.h" hulk_gfx/ps4_compat.h
sed -i -E 's/^(TITLE[[:space:]]*:=).*/\1 Hulk GFX Test/; s/^(TITLE_ID[[:space:]]*:=).*/\1 BREW00096/; s/^(CONTENT_ID[[:space:]]*:=).*/\1 IV0000-BREW00096_00-HULKG10000000000/' Makefile
n=$(grep -cE '^(TITLE|TITLE_ID|CONTENT_ID)[[:space:]]*:=' Makefile)
[ "$n" -eq 3 ] || { echo "FAIL: expected 3 metadata lines in Makefile, found $n"; exit 2; }
cid=$(sed -n 's/^CONTENT_ID[[:space:]]*:=[[:space:]]*//p' Makefile)
[ "${#cid}" -eq 36 ] || { echo "FAIL: content id length ${#cid}, expected 36"; exit 2; }
grep -q '\.cpp' Makefile || { echo "FAIL: Makefile does not seem to build .cpp files. Send me: grep -n 'FILES' Makefile"; exit 2; }
# link the video, pad and user-service libraries: append to the existing LIBS line
if grep -qE '^LIBS[[:space:]]*[:+]?=' Makefile; then
  sed -i -E '0,/^LIBS[[:space:]]*[:+]?=.*/s//& -lSceVideoOut -lScePad -lSceUserService -lc++/' Makefile
else
  echo "FAIL: no LIBS line in Makefile. Send me: grep -n 'LIBS\|LFLAGS\|-lSce' Makefile"; exit 2
fi
grep -nE '^LIBS' Makefile
echo "OK: project in $dst/samples/hulk_gfx"
