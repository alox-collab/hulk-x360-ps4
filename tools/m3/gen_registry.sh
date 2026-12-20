#!/usr/bin/env bash
# Generates src/kernel/registry_data.inc (ordinal -> name tables for xboxkrnl and xam)
# from the XenonRecomp tree's xbox/*.inc tables (names and ordinals are Xbox 360 ABI facts;
# the tables originate from the BSD-licensed Xenia project, credited in docs/M3_KERNEL_LAYER.md).
# Usage: bash tools/m3/gen_registry.sh <path to XenonRecomp>/XenonUtils/xbox  > src/kernel/registry_data.inc
set -eu
d="${1:?usage: gen_registry.sh <XenonUtils/xbox dir>}"
for f in xboxkrnl:Kernel xam:Xam; do
  t=${f%%:*}; lib=${f##*:}
  [ -f "$d/${t}_table.inc" ] || { echo "missing $d/${t}_table.inc" >&2; exit 2; }
  awk -v lib="$lib" '
    /^XE_EXPORT\(/ {
      line=$0; gsub(/^XE_EXPORT\(/,"",line); gsub(/\),?[ \t]*$/,"",line)
      n=split(line,p,","); for(i=1;i<=n;i++){gsub(/^[ \t]+|[ \t]+$/,"",p[i])}
      kind=(p[4]=="kVariable")?"Variable":"Function"
      printf("    {Library::%s, %s, \"%s\", ImportKind::%s},\n", lib, p[2], p[3], kind)
    }' "$d/${t}_table.inc"
done
