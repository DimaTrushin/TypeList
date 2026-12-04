#!/bin/sh
# Applies the patches to a temporary copy of Lists/ and checks them: the cases
# of the bugs, the project tests with clang and the list tests with gcc.
# Run from the repository root after a build in build/ (for googletest).
set -e
ROOT=$(pwd)
HERE="$ROOT/experiments/lists_fixes"
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

cp -RL "$ROOT/Lists" "$WORK/"
(cd "$WORK" && for p in "$HERE"/0*.patch; do patch -p1 -s < "$p"; done)

GTEST="-I$ROOT/build/_deps/googletest-src/googletest/include"
LIBS="$ROOT/build/lib/libgtest_main.a $ROOT/build/lib/libgtest.a"
GCC=${GCC:-g++-16}

echo "== fixes_test.cpp: current library (MUST fail)"
if clang++ -std=c++23 -fsyntax-only -w -I"$ROOT" "$HERE/fixes_test.cpp" 2>/dev/null; then
  echo "unexpected: compiles"; exit 1
fi
echo "fails, as expected"

echo "== fixes_test.cpp: patched, clang and gcc"
clang++ -std=c++23 -fsyntax-only -w -I"$WORK" "$HERE/fixes_test.cpp"
clang++ -std=c++23 -fsyntax-only -w -DEXT_TL_NO_TYPE_PACK_ELEMENT -I"$WORK" "$HERE/fixes_test.cpp"
"$GCC" -std=c++23 -fsyntax-only -w -I"$WORK" "$HERE/fixes_test.cpp"
echo ok

echo "== non-strict predicate of Sort: one error"
n=$(clang++ -std=c++23 -fsyntax-only -w -DNON_STRICT_SORT -I"$WORK" "$HERE/fixes_test.cpp" 2>&1 | grep -c "error:" || true)
echo "$n error(s)"; [ "$n" = 1 ]

echo "== project tests, patched"
mkdir -p "$WORK/obj"
for f in "$ROOT"/tests/*.cpp; do
  clang++ -std=c++23 -w -I"$WORK" -I"$ROOT" $GTEST -c "$f" -o "$WORK/obj/$(basename "$f" .cpp).o" &
done
wait
clang++ "$WORK"/obj/*.o $LIBS -o "$WORK/tests"
"$WORK/tests" | tail -1
