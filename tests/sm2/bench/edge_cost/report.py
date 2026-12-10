#!/usr/bin/env python3
"""Markdown tables of the edge cost benchmark: report.py OUT

Per compiler and table: instructions per step, sizeof and .text of each
model, and the difference node - sml of each node model (flat, the
stand-in, and sm2, the real node) against T{} + ~T measured alone
(halved on the guarded table, where every second step fires).
A check column says whether all models end with the same counters.
"""
import csv
import sys

out = sys.argv[1]
rows = list(csv.DictReader(open(f"{out}/results.csv")))
ctor = {(r["cxx"], r["kind"], r["mode"]): float(r["ir_per_iteration"])
        for r in csv.DictReader(open(f"{out}/ctor_dtor.csv"))}
models = list(dict.fromkeys(r["model"] for r in rows))
nodes = [m for m in ("flat", "sm2") if m in models]
by_key = {(r["cxx"], r["model"], r["kind"], r["states"], r["guarded"]): r
          for r in rows}


def cell(row, field):
    return row[field] if row else "-"


for cxx in dict.fromkeys(r["cxx"] for r in rows):
    for states, guarded in dict.fromkeys(
            (r["states"], r["guarded"]) for r in rows):
        title = f"ring of {states}" + (", guard rejects odd ticks"
                                       if guarded == "1" else "")
        print(f"\n### {cxx}, {title}\n")
        head = ["kind"] + [f"Ir {m}" for m in models]
        head += [f"{m}-sml" for m in nodes] + ["T{}+~T", "check"]
        head += [f"sizeof {m}" for m in models]
        head += [f".text {m}" for m in models]
        print("| " + " | ".join(head) + " |")
        print("|" + "---|" * len(head))
        for kind in dict.fromkeys(r["kind"] for r in rows):
            got = {m: by_key.get((cxx, m, kind, states, guarded))
                   for m in models}
            line = [kind] + [cell(got[m], "ir_per_step") for m in models]
            for m in nodes:
                if got.get(m) and got.get("sml"):
                    diff = (float(got[m]["ir_per_step"]) -
                            float(got["sml"]["ir_per_step"]))
                    line.append(f"{diff:.2f}")
                else:
                    line.append("-")
            build = ctor.get((cxx, kind, "build"))
            if build is None:
                line.append("0" if kind == "Empty" else "-")
            else:
                share = 0.5 if guarded == "1" else 1.0
                line.append(f"{build * share:.2f}")
            checks = {got[m]["check"] for m in models if got[m]}
            line.append("same" if len(checks) == 1 else "DIFFER")
            line += [cell(got[m], "sizeof") for m in models]
            line += [cell(got[m], "text") for m in models]
            print("| " + " | ".join(line) + " |")

print("\n### T{} + ~T alone (build) and the old machine's T{}, move, "
      "2 x ~T (move)\n")
print("| cxx | kind | build | move |")
print("|---|---|---|---|")
for cxx, kind in dict.fromkeys((c, k) for c, k, _ in ctor):
    print(f"| {cxx} | {kind} | {ctor[(cxx, kind, 'build')]:.2f} | "
          f"{ctor[(cxx, kind, 'move')]:.2f} |")

print("\n### Static size of edge_cost_step (instructions; llvm-mca count)\n")
print("| cxx | table | kind | " + " | ".join(models) + " |")
print("|---|---|---|" + "---|" * len(models))
for cxx in dict.fromkeys(r["cxx"] for r in rows):
    for states, guarded in dict.fromkeys(
            (r["states"], r["guarded"]) for r in rows):
        for kind in dict.fromkeys(r["kind"] for r in rows):
            cells = []
            for m in models:
                r = by_key.get((cxx, m, kind, states, guarded))
                cells.append(f"{r['step_insns']} ({r['mca_insns']})"
                             if r else "-")
            print(f"| {cxx} | {states}/{guarded} | {kind} | "
                  + " | ".join(cells) + " |")
