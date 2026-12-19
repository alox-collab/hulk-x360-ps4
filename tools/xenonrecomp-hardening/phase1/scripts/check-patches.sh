#!/usr/bin/env bash
# DRY RUN. Changes nothing. Usage (from your XenonRecomp folder):  bash <pkg>/scripts/check-patches.sh
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
need_repo
echo "Repository : $(pwd)"
echo "HEAD       : $(git rev-parse --short HEAD)   (patches were built against ${BASE_COMMIT_PREFIX})"
git merge-base --is-ancestor "${BASE_COMMIT_PREFIX}" HEAD 2>/dev/null && echo "Base       : ${BASE_COMMIT_PREFIX} is an ancestor of HEAD" || echo "Base       : WARNING ${BASE_COMMIT_PREFIX} not found in history"
if grep -q $'\r' XenonUtils/image.cpp 2>/dev/null; then echo "Line ends  : your files use CRLF (Windows). Set 'user-state-crlf' expects this."; else echo "Line ends  : your files use LF."; fi
echo "Changed files (count): $(git status --short | grep -c '^ M\|^M')   (not listed; none are touched by this script)"
echo
best=""
for set in $SETS; do
  echo "== set: $set"; ok=0; total=0
  for p in "$PKG_DIR"/patches/$set/*.patch; do
    total=$((total+1))
    if check_one "$p"; then echo "   OK    $(basename "$p")"; ok=$((ok+1)); else echo "   FAIL  $(basename "$p")"; fi
  done
  echo "   -> $ok/$total apply cleanly"
  if [ "$ok" -eq "$total" ] && [ -z "$best" ]; then best=$set; fi
done
echo
if [ -n "$best" ]; then echo "RESULT: set '$best' applies completely. Next: bash $PKG_DIR/scripts/apply-patches.sh --set $best"; exit 0
else echo "RESULT: no complete set applies. Nothing was changed. Send this output to the maintainer/assistant."; exit 1; fi
