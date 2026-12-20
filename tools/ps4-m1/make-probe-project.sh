#!/usr/bin/env bash
# Creates a build folder for hulk_probe_ps4 from the PRISTINE OpenOrbis "dialogs" sample.
# Copies only; never changes the toolchain folder; refuses to overwrite an existing folder.
# Usage: bash tools/ps4-m1/make-probe-project.sh [target-dir]      (default: ~/m1/probe)
set -eu
: "${OO_PS4_TOOLCHAIN:?OO_PS4_TOOLCHAIN is not set}"
here=$(cd "$(dirname "$0")" && pwd)
src="$OO_PS4_TOOLCHAIN/samples/dialogs"
dst="${1:-$HOME/m1/probe}"
[ -d "$src" ] || { echo "FAIL: $src not found"; exit 2; }
[ -d "$OO_PS4_TOOLCHAIN/samples/_common" ] || { echo "FAIL: samples/_common not found"; exit 2; }
[ ! -e "$dst" ] || { echo "FAIL: $dst already exists (move or delete it yourself first)"; exit 2; }
mkdir -p "$dst/samples"
cp -r "$OO_PS4_TOOLCHAIN/samples/_common" "$dst/samples/"
cp -r "$src" "$dst/samples/hulk_probe"
cd "$dst/samples/hulk_probe"
mv dialogs hulk_probe
rm -rf hulk_probe/x64 eboot.bin pkg.gp4 ./*.pkg sce_sys/param.sfo
cp "$here/hulk_probe_ps4/main.c" hulk_probe/main.c
sed -i -E 's/^(TITLE[[:space:]]*:=).*/\1 Hulk Probe/; s/^(TITLE_ID[[:space:]]*:=).*/\1 BREW00099/; s/^(CONTENT_ID[[:space:]]*:=).*/\1 IV0000-BREW00099_00-HULKPROBE0000000/' Makefile
n=$(grep -cE '^(TITLE|TITLE_ID|CONTENT_ID)[[:space:]]*:=' Makefile)
[ "$n" -eq 3 ] || { echo "FAIL: expected 3 metadata lines in Makefile, found $n"; exit 2; }
grep -E '^(TITLE|TITLE_ID|CONTENT_ID)[[:space:]]*:=' Makefile
cid=$(sed -n 's/^CONTENT_ID[[:space:]]*:=[[:space:]]*//p' Makefile)
[ "${#cid}" -eq 36 ] || { echo "FAIL: content id length ${#cid}, expected 36"; exit 2; }
echo "OK: project in $dst/samples/hulk_probe"
