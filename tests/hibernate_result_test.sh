#!/bin/zsh
set -euo pipefail

repo_root="${0:A:h:h}"
binary="$TMPDIR/hibernate_result_test"

clang++ -std=c++17 -Wall -Wextra -pedantic \
  -I"$repo_root/tests/stubs/hibernate_result" -I"$repo_root/src" \
  "$repo_root/tests/hibernate_result_test.cpp" -o "$binary"

"$binary"
