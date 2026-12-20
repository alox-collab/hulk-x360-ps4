#!/usr/bin/env bash
# Builds the M2 test project (recompiled SYNTHETIC PowerPC code, no game data) from the PRISTINE
# OpenOrbis "dialogs" sample. Copies only. Refuses to overwrite an existing folder.
# Usage: bash tools/ps4-m2/make-m2-project.sh [target-dir]      (default: ~/m2/proj)
# Needs: OO_PS4_TOOLCHAIN and SIMDE_DIR (folder with x86/avx.h; default ~/XenonRecomp/thirdparty/simde)
set -eu
: "${OO_PS4_TOOLCHAIN:?OO_PS4_TOOLCHAIN is not set}"
here=$(cd "$(dirname "$0")" && pwd)
src="$OO_PS4_TOOLCHAIN/samples/dialogs"
dst="${1:-$HOME/m2/proj}"
simde="${SIMDE_DIR:-$HOME/XenonRecomp/thirdparty/simde}"
[ -d "$src" ] || { echo "FAIL: $src not found"; exit 2; }
[ -d "$OO_PS4_TOOLCHAIN/samples/_common" ] || { echo "FAIL: samples/_common not found"; exit 2; }
[ -f "$simde/x86/avx.h" ] || { echo "FAIL: SIMDe not found at $simde (set SIMDE_DIR)"; exit 2; }
[ ! -e "$dst" ] || { echo "FAIL: $dst already exists (move or delete it yourself first)"; exit 2; }
mkdir -p "$dst/samples"
cp -r "$OO_PS4_TOOLCHAIN/samples/_common" "$dst/samples/"
cp -r "$src" "$dst/samples/hulk_m2"
cd "$dst/samples/hulk_m2"
mv dialogs hulk_m2
rm -rf hulk_m2/x64 eboot.bin pkg.gp4 ./*.pkg sce_sys/param.sfo
rm -f hulk_m2/*.c hulk_m2/*.cpp
cp "$here/runtime/m2_runtime.cpp" hulk_m2/main.cpp
cp "$here/runtime/ps4_compat.h" hulk_m2/ps4_compat.h
cp "$here"/generated/*.h "$here"/generated/*.cpp hulk_m2/
sed -i -E 's/^(TITLE[[:space:]]*:=).*/\1 Hulk M2 Test/; s/^(TITLE_ID[[:space:]]*:=).*/\1 BREW00098/; s/^(CONTENT_ID[[:space:]]*:=).*/\1 IV0000-BREW00098_00-HULKM20000000000/' Makefile
n=$(grep -cE '^(TITLE|TITLE_ID|CONTENT_ID)[[:space:]]*:=' Makefile)
[ "$n" -eq 3 ] || { echo "FAIL: expected 3 metadata lines in Makefile, found $n"; exit 2; }
cid=$(sed -n 's/^CONTENT_ID[[:space:]]*:=[[:space:]]*//p' Makefile)
[ "${#cid}" -eq 36 ] || { echo "FAIL: content id length ${#cid}, expected 36"; exit 2; }
grep -q '\.cpp' Makefile || { echo "FAIL: this sample Makefile does not seem to build .cpp files. Send me: grep -n 'FILES' Makefile"; exit 2; }
# one translation unit (main.cpp includes the generated .cpp files): only main.cpp is compiled
printf '%s\n' "$simde" > "$dst/simde_dir.txt"
echo "OK: project in $dst/samples/hulk_m2"
echo "SIMDE=$simde"
