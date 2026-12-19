# shared helpers (sourced). Read-only except where a script says otherwise.
# No script here ever runs: git reset, git clean, git checkout, git stash, rm -rf, or deletes a build dir.
PKG_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BASE_COMMIT_PREFIX="ddd128b"
SETS="user-state-crlf user-state-lf upstream"   # order = preference
need_repo() {
  git rev-parse --git-dir >/dev/null 2>&1 || { echo "ERROR: run this from inside your XenonRecomp git folder (cd ~/XenonRecomp)"; exit 1; }
  cd "$(git rev-parse --show-toplevel)" || exit 1
  [ -f XenonUtils/image.h ] && [ -f XenonRecomp/recompiler.cpp ] || { echo "ERROR: this does not look like the XenonRecomp folder"; exit 1; }
}
# --whitespace=nowarn: patches add lines that git may flag as whitespace errors (CR at end of line)
check_one() { git apply --whitespace=nowarn --check "$1" >/dev/null 2>&1; }
