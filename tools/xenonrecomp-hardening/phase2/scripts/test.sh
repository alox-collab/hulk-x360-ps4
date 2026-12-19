#!/usr/bin/env bash
# Configure, build, run CTest. Never deletes anything. Synthetic tests only; no game file is read.
source "$(dirname "${BASH_SOURCE[0]}")/lib.sh"
need_repo
set -e
cmake -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-include stdlib.h" .
cmake --build . --parallel 4
ctest --test-dir XenonTests --output-on-failure
echo "Done. Synthetic tests only. Expect 6 tests passed."
