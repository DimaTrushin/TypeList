#!/usr/bin/env python3
"""Compile-time benchmarks of TL algorithms: library vs experimental versions.

Every measurement is the best of REPEATS runs of `clang++ -fsyntax-only` on a
generated translation unit, minus the same unit without the algorithm (the
cost of parsing the headers).

    python3 bench.py [case ...] [--compiler g++-16] [--sizes 100,300]
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
HERE = os.path.dirname(os.path.abspath(__file__))
REPEATS = 3
TIMEOUT = 120

PRELUDE = """#include "exp2.h"
namespace TL = ext::TL;
namespace EL = ext::EL;
template<int> struct X {};
template<class T> struct IsEven;
template<int i> struct IsEven<X<i>> : std::bool_constant<i % 2 == 0> {};
template<class A, class B> struct Less;
template<int a, int b> struct Less<X<a>, X<b>> : std::bool_constant<(a < b)> {};
template<class A, class B> using Pair = TL::List<A, B>;
"""


def xs(seq):
    return ", ".join(f"X<{i}>" for i in seq)


def ints(seq):
    return ", ".join(str(i) for i in seq)


# Each case: sizes, a function n -> setup code, and expressions per variant.
# An expression is the body of `using R = ...;` or, if it starts with
# "constexpr", a full declaration.
CASES = {
    "At (one index, middle)": dict(
        sizes=[200, 1000, 3000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\nconstexpr int I = {n // 2};",
        variants={
            "library At": "TL::fast::At<L, I>",
            "__type_pack_element": "lx::AtBuiltin<L, I>",
            "Ts...[I]": "lx::AtIndex<L, I>",
            "void* skip": "lx::AtVoid<L, I>",
            "Indexed bases": "lx::AtInherit<L, I>",
        },
    ),
    "At (every index)": dict(
        sizes=[100, 300, 600],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\n"
        f"template<template<class, int> class A, size_t... Is>\n"
        f"auto all(std::index_sequence<Is...>) -> TL::List<A<L, Is>...>;",
        variants={
            "library At": f"decltype(all<TL::fast::At>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "__type_pack_element": f"decltype(all<lx::AtBuiltin>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "Ts...[I]": f"decltype(all<lx::AtIndex>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "void* skip": f"decltype(all<lx::AtVoid>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "Indexed bases": f"decltype(all<lx::AtInherit>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "memoized Indexer, Ts...[I]": f"decltype(all<lx::AtMemoIndex>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
            "memoized Indexer, __type_pack_element": f"decltype(all<lx::AtMemoBuiltin>(std::make_index_sequence<TL::fast::Size<L>>{{}}))",
        },
    ),
    "Reverse": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library": "TL::fast::Reverse<L>",
            "__type_pack_element": "lx::Reverse<L>",
            "Ts...[I]": "lx::ReverseIndex<L>",
            "halves + void* Tail": "lx::ReverseHalves<L>",
        },
    ),
    "Head (half)": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library": "TL::fast::Head<L, TL::fast::Size<L> / 2>",
            "__type_pack_element": "lx::Head<L, TL::fast::Size<L> / 2>",
            "Ts...[I]": "lx::HeadIndex<L, TL::fast::Size<L> / 2>",
        },
    ),
    "Tail (half)": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library": "TL::fast::Tail<L, TL::fast::Size<L> / 2>",
            "__type_pack_element": "lx::Tail<L, TL::fast::Size<L> / 2>",
            "void* deduction": "lx::TailVoid<L, TL::fast::Size<L> / 2>",
        },
    ),
    "PopBack1": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library": "TL::fast::PopBack1<L>",
            "__type_pack_element": "lx::PopBack1<L>",
        },
    ),
    "FoldR0": dict(
        sizes=[100, 300, 600],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library": "TL::fast::FoldR0<Pair, L>",
            "PopBack1/Back by index": "lx::FoldR0<Pair, L>",
        },
    ),
    "Filter (half kept)": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library (Merge of singletons)": "TL::fast::Filter<IsEven, L>",
            "mask + index array": "lx::Filter<IsEven, L>",
            "Cat by 4": "lx::FilterCat<IsEven, L>",
        },
    ),
    "Join (n lists of 10)": dict(
        sizes=[30, 100, 300],
        setup=lambda n: "using LL = TL::List<"
        + ", ".join(f"TL::List<{xs(range(10 * k, 10 * k + 10))}>" for k in range(n))
        + ">;",
        variants={
            "library (FoldL Merge2)": "TL::fast::Join<LL>",
            "index arrays": "lx::Join<LL>",
            "Cat by 4": "lx::JoinCat<LL>",
        },
    ),
    "Contains (n queries on n)": dict(
        sizes=[100, 300, 600],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\n"
        f"template<template<class, class> class C, size_t... Is>\n"
        f"constexpr int all(std::index_sequence<Is...>) {{ return (0 + ... + int(C<L, X<int(Is * 2)>>::value)); }}\n"
        "template<class L, class T> using LibC = TL::fast::Contains_t<L, T>;\n"
        "template<class L, class T> using StdC = lx::ContainsStdImpl<L, T>;\n"
        "template<class L, class T> using BiC = lx::ContainsImpl<L, T>;\n"
        "template<class L, class T> using PlusC = lx::ContainsPlusImpl<L, T>;\n"
        "template<class L, class T> using ArrC = lx::ContainsArrayImpl<L, T>;\n"
        "template<class L, class T> using BaseC = lx::ContainsBaseImpl<L, T>;",
        variants={
            "library (areSame2, || fold)": "constexpr int R = all<LibC>(std::make_index_sequence<TL::fast::Size<L>>{});",
            "std::is_same_v, || fold": "constexpr int R = all<StdC>(std::make_index_sequence<TL::fast::Size<L>>{});",
            "__is_same, || fold": "constexpr int R = all<BiC>(std::make_index_sequence<TL::fast::Size<L>>{});",
            "__is_same, + fold": "constexpr int R = all<PlusC>(std::make_index_sequence<TL::fast::Size<L>>{});",
            "__is_same, array + loop": "constexpr int R = all<ArrC>(std::make_index_sequence<TL::fast::Size<L>>{});",
            "memoized bases + __is_base_of": "constexpr int R = all<BaseC>(std::make_index_sequence<TL::fast::Size<L>>{});",
        },
    ),
    "IndexOfFirst (n queries on n)": dict(
        sizes=[50, 150, 300],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\n"
        f"template<size_t... Is>\n"
        f"constexpr int lib(std::index_sequence<Is...>) {{ return (0 + ... + TL::fast::IndexOfFirst<L, X<int(Is)>>); }}\n"
        f"template<size_t... Is>\n"
        f"constexpr int exp(std::index_sequence<Is...>) {{ return (0 + ... + lx::IndexOfFirst<L, X<int(Is)>>); }}",
        variants={
            "library (Enum+Filter)": "constexpr int R = lib(std::make_index_sequence<TL::fast::Size<L>>{});",
            "bool array + loop": "constexpr int R = exp(std::make_index_sequence<TL::fast::Size<L>>{});",
        },
    ),
    "hasNoDuplicates": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;",
        variants={
            "library (Count per element)": "constexpr bool R = TL::fast::hasNoDuplicates<L>;",
            "__is_same fold": "constexpr bool R = lx::hasNoDuplicatesFold<L>;",
            "ambiguous base": "constexpr bool R = lx::hasNoDuplicatesBase<L>;",
        },
    ),
    "NoDuplicates (each twice)": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(list(range(n // 2)) * 2)}>;",
        variants={
            "library (FoldL Contains)": "TL::fast::NoDuplicates<L>",
            "__is_same matrix + mask": "lx::NoDuplicates<L>",
            "FoldL is_base_of": "lx::NoDuplicatesBase<L>",
        },
    ),
    "Cut (every 2nd index)": dict(
        sizes=[100, 300, 1000],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\n"
        f"using IL = EL::List<int, {ints(range(0, n, 2))}>;",
        variants={
            "library (Contains per index)": "TL::fast::Cut<L, IL>",
            "bool mask": "lx::Cut<L, IL>",
        },
    ),
    "Diff (n minus n/2)": dict(
        sizes=[50, 150, 400],
        setup=lambda n: f"using L = TL::List<{xs(range(n))}>;\n"
        f"using R2 = TL::List<{xs(range(0, n, 2))}>;",
        variants={
            "library (IndicesOf per element)": "TL::fast::Diff<L, R2>",
            "__is_same counts + mask": "lx::Diff<L, R2>",
        },
    ),
    "Sort (reversed input)": dict(
        sizes=[30, 100, 200],
        setup=lambda n: f"using L = TL::List<{xs(range(n, 0, -1))}>;",
        variants={
            "library (rank, At per pair)": "TL::fast::Sort<Less, L>",
            "rank on packs + index array": "lx::Sort<Less, L>",
            "merge sort, binary search": "lx::MergeSort<Less, L>",
        },
    ),
}


def compile_time(compiler, source):
    with tempfile.NamedTemporaryFile("w", suffix=".cpp", dir=HERE, delete=False) as f:
        f.write(source)
        path = f.name
    cmd = [compiler, "-std=c++23", "-fsyntax-only", "-w",
           "-ftemplate-depth=4096", "-fconstexpr-steps=100000000"
           if "clang" in compiler else "-fconstexpr-ops-limit=1000000000",
           f"-I{ROOT}", f"-I{HERE}", path]
    try:
        best = None
        for _ in range(REPEATS):
            start = time.perf_counter()
            r = subprocess.run(cmd, capture_output=True, text=True, timeout=TIMEOUT)
            elapsed = time.perf_counter() - start
            if r.returncode != 0:
                return None, r.stderr[:600]
            best = elapsed if best is None else min(best, elapsed)
            if elapsed > 20:
                break
        return best, None
    except subprocess.TimeoutExpired:
        return float("inf"), "timeout"
    finally:
        os.unlink(path)


def make_source(setup, expr):
    body = expr if expr.startswith("constexpr") else f"using R = {expr};\nconstexpr auto use = sizeof(R*);"
    return f"{PRELUDE}\n{setup}\n{body}\nint main() {{}}\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cases", nargs="*")
    ap.add_argument("--compiler", default="clang++")
    ap.add_argument("--sizes")
    ap.add_argument("--json")
    args = ap.parse_args()

    base, err = compile_time(args.compiler, make_source("", "int"))
    if err:
        sys.exit(err)
    print(f"# compiler {args.compiler}, header baseline {base:.3f}s\n")
    results = {}
    for name, case in CASES.items():
        if args.cases and not any(c.lower() in name.lower() for c in args.cases):
            continue
        sizes = [int(s) for s in args.sizes.split(",")] if args.sizes else case["sizes"]
        print(f"## {name}\n")
        print("| variant | " + " | ".join(f"n={n}" for n in sizes) + " |")
        print("|---|" + "---:|" * len(sizes))
        rows = {}
        for variant, expr in case["variants"].items():
            cells = []
            for n in sizes:
                t, err = compile_time(args.compiler, make_source(case["setup"](n), expr))
                if err and t is None:
                    cells.append("error")
                    print(f"<!-- {variant} n={n}: {err.strip()[:300]} -->", file=sys.stderr)
                elif t == float("inf"):
                    cells.append(f">{TIMEOUT}s")
                else:
                    cells.append(f"{max(t - base, 0):.3f}")
            rows[variant] = cells
            print(f"| {variant} | " + " | ".join(cells) + " |", flush=True)
        results[name] = dict(sizes=sizes, rows=rows)
        print()
    if args.json:
        with open(args.json, "w") as f:
            json.dump(dict(compiler=args.compiler, baseline=base, results=results), f, indent=1)


if __name__ == "__main__":
    main()
