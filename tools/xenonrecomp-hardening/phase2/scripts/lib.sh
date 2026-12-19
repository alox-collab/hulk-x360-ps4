# shared helpers (sourced). No script here runs: git reset, git clean, git checkout, git stash, rm -rf, or deletes a build dir.
PKG_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SETS="phase2-crlf phase2-lf"
need_repo() {
  git rev-parse --git-dir >/dev/null 2>&1 || { echo "ERROR: run this from inside your XenonRecomp git folder (cd ~/XenonRecomp)"; exit 1; }
  cd "$(git rev-parse --show-toplevel)" || exit 1
  [ -f XenonUtils/xex_preflight.cpp ] || { echo "ERROR: phase 1 (hardening package) is not applied: XenonUtils/xex_preflight.cpp is missing. Apply phase 1 first."; exit 1; }
}
check_one() { git apply --whitespace=nowarn --check "$1" >/dev/null 2>&1; }
