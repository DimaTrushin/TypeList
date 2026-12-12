#!/bin/bash
# Compile time (-O0 -c) and peak memory of the probes of gen.py, the master
# probes with the master tree and the others with the SM2 tree.
# Usage: compare.sh -m MASTER_TREE -s SM2_TREE -o OUTDIR [-r REPS]
#                   [-c "CXX..."] PROBE...
# The runs are interleaved: every repetition compiles every probe with every
# compiler. Prints the median of the repetitions per probe and compiler and
# the load of the server; the runs are in OUTDIR/runs.csv.
set -u
here=$(dirname "$(readlink -f "$0")")
reps=3
compilers="clang++-21 g++-14"
while getopts "m:s:o:r:c:" option; do
  case $option in
    m) master=$(readlink -f "$OPTARG") ;;
    s) sm2=$(readlink -f "$OPTARG") ;;
    o) out=$(readlink -f "$OPTARG") ;;
    r) reps=$OPTARG ;;
    c) compilers=$OPTARG ;;
    *) exit 2 ;;
  esac
done
shift $((OPTIND - 1))
mkdir -p "$out/src" "$out/obj" "$out/log"
export TMPDIR=$out/obj
for probe in "$@"; do
  python3 "$here/gen.py" "$out/src" "$probe" > /dev/null || exit 1
done

# A compile runs in its own scope with a memory limit where systemd-run is.
limit=()
if command -v systemd-run > /dev/null; then
  limit=(systemd-run --user --scope -q -p MemoryMax=16G -p MemorySwapMax=0)
fi

runs=$out/runs.csv
echo "probe,cxx,rep,rc,seconds,max_rss_kb,load1" > "$runs"
echo "load before: $(cut -d' ' -f1-3 /proc/loadavg)"
for rep in $(seq "$reps"); do
  for probe in "$@"; do
    case $probe in
      master-*) tree=$master ;;
      *) tree=$sm2 ;;
    esac
    for cxx in $compilers; do
      time_file=$out/obj/time.txt
      "${limit[@]}" timeout 300 /usr/bin/time -f "%e %M" -o "$time_file" \
        "$cxx" -std=c++23 -O0 -c -I"$tree" "$out/src/$probe.cpp" \
        -o "$out/obj/$probe.$cxx.o" > "$out/log/$probe.$cxx.log" 2>&1
      rc=$?
      read -r seconds rss < <(tail -1 "$time_file")
      load=$(cut -d' ' -f1 /proc/loadavg)
      echo "$probe,$cxx,$rep,$rc,$seconds,$rss,$load" >> "$runs"
    done
  done
done
echo "load after: $(cut -d' ' -f1-3 /proc/loadavg)"

python3 - "$runs" <<'EOF'
import csv
import statistics
import sys

runs = {}
for row in csv.DictReader(open(sys.argv[1])):
    runs.setdefault((row["probe"], row["cxx"]), []).append(row)
print(f"{'probe':40} {'cxx':11} {'s':>7} {'MB':>7} {'load':>5}  failed")
for (probe, cxx), rows in runs.items():
    ok = [r for r in rows if r["rc"] == "0"]
    failed = len(rows) - len(ok)
    if not ok:
        print(f"{probe:40} {cxx:11} {'-':>7} {'-':>7} {'-':>5}  {failed}")
        continue
    seconds = statistics.median(float(r["seconds"]) for r in ok)
    mb = statistics.median(int(r["max_rss_kb"]) for r in ok) / 1024
    load = statistics.median(float(r["load1"]) for r in ok)
    print(f"{probe:40} {cxx:11} {seconds:7.2f} {mb:7.1f} {load:5.1f}"
          f"  {failed}")
EOF
