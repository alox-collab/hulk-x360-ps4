#!/usr/bin/env bash
# Applies phase-2 patches (no commit). All-or-nothing. Refuses on main/master/develop: work on a separate branch.
# Create the branch first (keeps your uncommitted work, changes no files):  git switch -c hulk/phase2-analysis
set_name=""; while [ $# -gt 0 ]; do case "$1" in --set) set_name="$2"; shift 2;; *) echo "unknown option $1"; exit 1;; esac; done
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
[ -d "$PKG_DIR/patches/$set_name" ] || { echo "usage: phase2-apply.sh --set phase2-crlf|phase2-lf"; exit 1; }
need_repo
br=$(git rev-parse --abbrev-ref HEAD)
case "$br" in main|master|develop) echo "ERROR: you are on '$br'. Phase 2 must go on its own branch. Run:  git switch -c hulk/phase2-analysis   (your uncommitted work comes with you), then re-run."; exit 1;; esac
bad=0; for p in "$PKG_DIR"/patches/$set_name/*.patch; do check_one "$p" || { echo "FAIL (check): $(basename "$p")"; bad=$((bad+1)); }; done
[ "$bad" -eq 0 ] || { echo "$bad patch(es) do not apply. NOTHING was changed."; exit 1; }
backup="$HOME/xenonrecomp-before-hulk-phase2-$(date +%Y%m%d-%H%M%S).diff"; git diff > "$backup" && echo "Backup of your current tracked changes: $backup"
for p in "$PKG_DIR"/patches/$set_name/*.patch; do git apply --whitespace=nowarn "$p" && echo "APPLIED  $(basename "$p")"; done
echo "Nothing committed. Review: git status --short ; git diff.  New test files need: git add -f XenonTests/*_test.cpp"
