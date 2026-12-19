#!/usr/bin/env bash
# Applies a patch set to the working tree (no commit). Refuses unless EVERY patch in the set passes the check,
# unless you pass --partial. Writes a backup diff of your current changes to $HOME first.
# Usage: apply-patches.sh --set user-state-crlf|user-state-lf|upstream [--partial]
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
set=""; partial=0
while [ $# -gt 0 ]; do case "$1" in --set) set="$2"; shift 2;; --partial) partial=1; shift;; *) echo "unknown option $1"; exit 1;; esac; done
[ -d "$PKG_DIR/patches/$set" ] || { echo "usage: apply-patches.sh --set user-state-crlf|user-state-lf|upstream [--partial]"; exit 1; }
need_repo
bad=0; for p in "$PKG_DIR"/patches/$set/*.patch; do check_one "$p" || { echo "FAIL (check): $(basename "$p")"; bad=$((bad+1)); }; done
if [ "$bad" -gt 0 ] && [ "$partial" -eq 0 ]; then echo "$bad patch(es) do not apply. NOTHING was changed. Re-run with --partial to apply only the clean ones, or read docs/INTEGRATION_GUIDE.md."; exit 1; fi
backup="$HOME/xenonrecomp-before-hulk-patch-$(date +%Y%m%d-%H%M%S).diff"
git diff > "$backup" && echo "Backup of your current tracked changes: $backup"
applied=0
for p in "$PKG_DIR"/patches/$set/*.patch; do
  if check_one "$p"; then git apply --whitespace=nowarn "$p" && echo "APPLIED  $(basename "$p")" && applied=$((applied+1)); else echo "SKIPPED  $(basename "$p")"; fi
done
echo "Applied $applied patch(es). Nothing committed. Review: git status --short ; git diff"
echo "New test files are ignored by XenonTests/.gitignore (*.cpp): to commit them use: git add -f XenonTests/*_test.cpp"
[ "$bad" -gt 0 ] && echo "WARNING: partial apply. Skipped patches must be integrated by hand (docs/INTEGRATION_GUIDE.md); the build may not compile until then."
exit 0
