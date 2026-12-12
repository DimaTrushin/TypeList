#!/bin/bash
# The edge cost benchmark (PLAN.md §7.2, gate 1) on a Linux server.
#   run.sh TREE OUT
# TREE: the source tree (Lists/ and tests/sm2/bench/edge_cost/); OUT: the
# output folder. Environment (defaults in brackets):
#   CXXS   [clang++-21 g++-14]
#   MODELS [old flat sml]  model M is model_M.h; model_sm2.h is the real
#          SM2 node: MODELS="old sm2 sml", or "old flat sm2 sml" with the
#          stand-in
#   KINDS  [Empty Trivial OpaqueNothrow OpaqueThrow LongText EmptyText]
#   SHAPES [8:0 32:0 8:1]  states:guarded
#   JOBS   [16]  parallel builds and callgrind runs
#   CPU0   [8]   callgrind job k runs on CPU CPU0 + k (taskset)
# Instructions per step are callgrind Ir: (I(N2) - I(N1)) of the step loop
# minus the same of the empty loop, divided by N2 - N1. Writes
# OUT/results.csv and OUT/ctor_dtor.csv; report.py prints the tables.
set -u
here=$(dirname "$(readlink -f "$0")")
: "${CXXS:=clang++-21 g++-14}"
: "${MODELS:=old flat sml}"
: "${KINDS:=Empty Trivial OpaqueNothrow OpaqueThrow LongText EmptyText}"
: "${SHAPES:=8:0 32:0 8:1}"
: "${JOBS:=16}"
: "${CPU0:=8}"
N1=1000000
N2=11000000
LIMIT=(systemd-run --user --scope -q -p MemoryMax=16G -p MemorySwapMax=0
  timeout 300)
HAS_TASKSET=0
command -v taskset > /dev/null && HAS_TASKSET=1
MCA=llvm-mca-21
SIZE=llvm-size-21
OBJDUMP=llvm-objdump-21
FLAGS=(-std=c++23 -O2 -DNDEBUG)

# build_one CXX MODEL KIND STATES GUARDED: object, asm, binary, static data.
build_one() {
  local cxx=$1 model=$2 kind=$3 states=$4 guarded=$5
  local id=$model.$kind.n$states.g$guarded
  local dir=$out/$cxx/$id
  mkdir -p "$dir"
  local defs=("-DEDGE_COST_MODEL_HEADER=\"model_$model.h\""
    "-DEDGE_COST_KIND=edge_cost::$kind" "-DEDGE_COST_STATES=$states"
    "-DEDGE_COST_GUARDED=$guarded")
  local src=$here/edge_cost.cpp
  "${LIMIT[@]}" "$cxx" "${FLAGS[@]}" "${defs[@]}" -I"$tree" -c "$src" \
    -o "$dir/edge_cost.o" > "$dir/build.log" 2>&1 &&
    "${LIMIT[@]}" "$cxx" "${FLAGS[@]}" "${defs[@]}" -I"$tree" -S "$src" \
      -o "$dir/edge_cost.s" >> "$dir/build.log" 2>&1 &&
    "${LIMIT[@]}" "$cxx" "$dir/edge_cost.o" "$out/$cxx/opaque.o" \
      -o "$dir/edge_cost" >> "$dir/build.log" 2>&1 ||
    { echo "BUILD FAILED $cxx $id"; return 1; }
  "$SIZE" -A "$dir/edge_cost.o" |
    awk '$1 ~ /^\.text/ { s += $2 } END { print s + 0 }' > "$dir/text"
  "$OBJDUMP" -d -C --no-show-raw-insn "$dir/edge_cost.o" > "$dir/edge_cost.dis"
  awk '/^[0-9a-f]+ <edge_cost_step>:/ { on = 1 } on && /^$/ { exit }
    on' "$dir/edge_cost.dis" > "$dir/step.dis"
  awk '/^edge_cost_step:/ { on = 1; next }
    on && (/^\.Lfunc_end/ || /\.size[ \t]+edge_cost_step,/) { exit }
    on && !/^[ \t]*\.cfi_/' "$dir/edge_cost.s" > "$dir/step.s"
  "$MCA" -mcpu=znver4 -iterations=100 "$dir/step.s" > "$dir/step.mca" 2>&1
  "$dir/edge_cost" step "$N2" > "$dir/check.txt" 2>&1
}

# measure_one DIR MODE N [ARGS...]: callgrind Ir of DIR/BINARY ARGS MODE N.
measure_one() {
  local exe=$1 tag=$2
  shift 2
  local pin=()
  [ $HAS_TASKSET = 1 ] && pin=(taskset -c $((CPU0 + ${SLOT:-0})))
  local cg=$exe.$tag.cg
  "${LIMIT[@]}" "${pin[@]}" valgrind --tool=callgrind \
    --callgrind-out-file="$cg" "$exe" "$@" > /dev/null 2>&1
  echo "$(awk '/^summary:/ { print $2 }' "$cg")" > "$exe.$tag.ir"
  rm -f "$cg"
}

if [ "${1:-}" = build-one ] || [ "${1:-}" = measure-one ]; then
  command=$1
  shift
  tree=$1 out=$2
  shift 2
  ${command//-/_} "$@"
  exit
fi

tree=$(readlink -f "$1")
out=$(readlink -f "$2")
mkdir -p "$out"
export TMPDIR=$out/tmp
mkdir -p "$TMPDIR"
echo "host $(hostname) load before: $(cut -d' ' -f1-3 /proc/loadavg)" |
  tee "$out/load.txt"
awk '/MemAvailable/ { printf "mem available %.0f GB\n", $2 / 1048576 }' \
  /proc/meminfo | tee -a "$out/load.txt"

jobs_file=$out/build.jobs
: > "$jobs_file"
for cxx in $CXXS; do
  mkdir -p "$out/$cxx"
  "${LIMIT[@]}" "$cxx" "${FLAGS[@]}" -c "$here/opaque.cpp" \
    -o "$out/$cxx/opaque.o" || exit 1
  "${LIMIT[@]}" "$cxx" "${FLAGS[@]}" "$here/ctor_dtor.cpp" \
    "$out/$cxx/opaque.o" -o "$out/$cxx/ctor_dtor" || exit 1
  for model in $MODELS; do
    for kind in $KINDS; do
      for shape in $SHAPES; do
        echo "$cxx $model $kind ${shape%:*} ${shape#*:}" >> "$jobs_file"
      done
    done
  done
done
xargs -P "$JOBS" -L 1 bash "$0" build-one "$tree" "$out" < "$jobs_file"
echo "built: $(cut -d' ' -f1-3 /proc/loadavg)" | tee -a "$out/load.txt"

measure_file=$out/measure.jobs
: > "$measure_file"
while read -r cxx model kind states guarded; do
  exe=$out/$cxx/$model.$kind.n$states.g$guarded/edge_cost
  [ -x "$exe" ] || continue
  for n in $N1 $N2; do
    echo "$exe step.$n step $n" >> "$measure_file"
    echo "$exe empty.$n empty $n" >> "$measure_file"
  done
done < "$jobs_file"
for cxx in $CXXS; do
  for kind in Trivial OpaqueNothrow OpaqueThrow LongText EmptyText; do
    for mode in build move empty; do
      for n in $N1 $N2; do
        echo "$out/$cxx/ctor_dtor $kind.$mode.$n $kind $mode $n" \
          >> "$measure_file"
      done
    done
  done
done
xargs -P "$JOBS" -L 1 --process-slot-var=SLOT bash "$0" \
  measure-one \
  "$tree" "$out" < "$measure_file"
echo "load after: $(cut -d' ' -f1-3 /proc/loadavg)" | tee -a "$out/load.txt"

ir() {
  cat "$1.ir" 2> /dev/null || echo 0
}
results=$out/results.csv
echo "cxx,model,kind,states,guarded,sizeof,text,step_insns,mca_insns,\
ir_per_step,check" > "$results"
while read -r cxx model kind states guarded; do
  dir=$out/$cxx/$model.$kind.n$states.g$guarded
  exe=$dir/edge_cost
  [ -x "$exe" ] || continue
  step=$(( ($(ir "$exe.step.$N2") - $(ir "$exe.step.$N1")) -
    ($(ir "$exe.empty.$N2") - $(ir "$exe.empty.$N1")) ))
  per_step=$(awk -v s="$step" -v n=$((N2 - N1)) \
    'BEGIN { printf "%.2f", s / n }')
  check=$(cat "$dir/check.txt")
  size=${check##*sizeof=}
  insns=$(awk 'NR > 1 { n++ } END { print n + 0 }' "$dir/step.dis")
  mca=$(awk '/^Instructions:/ { print $2 / 100 }' "$dir/step.mca")
  echo "$cxx,$model,$kind,$states,$guarded,$size,$(cat "$dir/text"),\
$insns,${mca:-0},$per_step,${check% sizeof=*}" >> "$results"
done < "$jobs_file"

ctor=$out/ctor_dtor.csv
echo "cxx,kind,mode,ir_per_iteration" > "$ctor"
for cxx in $CXXS; do
  exe=$out/$cxx/ctor_dtor
  for kind in Trivial OpaqueNothrow OpaqueThrow LongText EmptyText; do
    empty=$(( $(ir "$exe.$kind.empty.$N2") - $(ir "$exe.$kind.empty.$N1") ))
    for mode in build move; do
      body=$(( $(ir "$exe.$kind.$mode.$N2") - $(ir "$exe.$kind.$mode.$N1") ))
      echo "$cxx,$kind,$mode,$(awk -v s=$((body - empty)) \
        -v n=$((N2 - N1)) 'BEGIN { printf "%.2f", s / n }')" >> "$ctor"
    done
  done
done
python3 "$here/report.py" "$out"
