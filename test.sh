#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

PRESET="${1:-gcc}"
if (($#)); then
  shift
fi

case "$PRESET" in
  gcc | clang-21 | gcc-asan | gcc-tsan) ;;
  *)
    echo "Usage: $0 <gcc|clang-21|gcc-asan|gcc-tsan> [ctest-args...]" >&2
    exit 1
    ;;
esac

cmake --preset "$PRESET"
cmake --build --preset "$PRESET" --target typelist_tests
ctest --preset "$PRESET" -E '^no_builtins\.|_NOT_BUILT$' "$@"
