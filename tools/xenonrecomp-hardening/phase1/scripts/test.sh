#!/usr/bin/env bash
# Configure, build and run CTest. Never deletes any directory. Synthetic tests only; no game files are read.
# Usage (from your XenonRecomp folder): bash <pkg>/scripts/test.sh [--build-dir DIR]   (default: in-tree '.', like your current setup)
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
need_repo
bd="."; [ "${1:-}" = "--build-dir" ] && bd="$2"
set -e
cmake -S . -B "$bd" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-include stdlib.h"
cmake --build "$bd" --parallel 4
ctest --test-dir "$bd/XenonTests" --output-on-failure
echo "Done. These are SYNTHETIC tests. They do not analyse or load any real game file."
