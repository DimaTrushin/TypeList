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
    echo "Usage: $0 <gcc|clang-21|gcc-asan|gcc-tsan> [program-args...]" >&2
    exit 1
    ;;
esac

BIN="$ROOT/build/$PRESET/CppPlayground4"
if [[ ! -x "$BIN" ]]; then
  echo "Missing $BIN. Build first: $ROOT/build.sh $PRESET" >&2
  exit 1
fi

exec "$BIN" "$@"
