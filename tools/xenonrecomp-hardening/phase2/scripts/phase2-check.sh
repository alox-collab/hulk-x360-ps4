#!/usr/bin/env bash
# DRY RUN. Changes nothing. Run from your XenonRecomp folder.
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
need_repo
echo "Repository : $(pwd)"; echo "Branch     : $(git rev-parse --abbrev-ref HEAD)"
best=""
for set in $SETS; do
  echo "== set: $set"; ok=0; total=0
  for p in "$PKG_DIR"/patches/$set/*.patch; do total=$((total+1)); if check_one "$p"; then echo "   OK    $(basename "$p")"; ok=$((ok+1)); else echo "   FAIL  $(basename "$p")"; fi; done
  echo "   -> $ok/$total apply cleanly"; [ "$ok" -eq "$total" ] && [ -z "$best" ] && best=$set
done
echo
if [ -n "$best" ]; then echo "RESULT: set '$best' applies completely. Next: bash $PKG_DIR/scripts/phase2-apply.sh --set $best"; exit 0
else echo "RESULT: no complete set applies. Nothing was changed. Send this output."; exit 1; fi
