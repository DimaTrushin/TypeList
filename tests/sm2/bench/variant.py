#!/usr/bin/env python3
"""Generates one probe of the variant of the State Machine.

Usage: variant.py OUTDIR PROBE; prints the path of OUTDIR/PROBE.cpp.

PROBE is LIB-include, LIB-KIND-N or LIB-codegen:
  LIB    std (std::variant with std::monostate first) or sm2
         (ext::SM2::Variant);
  KIND   trivial: states with an int and a double with member
         initializers; string: states with a std::string and a
         std::vector<int>;
  N      the number of states. The function of the probe goes through all
         the states as a chain of transitions, visits the variant, copies,
         moves and assigns it: the compile-time cost of these operations
         (-O0 -c).
  codegen: one extern "C" function per operation and kind of state, for
         the code at -O2. Kinds: empty states; trivial ones (int and
         double with member initializers); non-trivial ones (a std::string
         longer than the small buffer, a std::vector<int> of 16).
         Operations: emplace (from Idle; std: emplace), replace (a known
         source; std: emplace), visit (returns a value of the state), call
         (visit that calls an external function per state), destroy, copy
         and move construction."""
import os
import sys

STATES = {
    "trivial": "template<int n> struct S { int a = n; double b = n * 0.5; };\n"
    "template<int n> int valueOf(const S<n>& s) { return s.a; }\n",
    "string": "template<int n> struct S {\n"
    "  std::string s = std::string(32 + n, 's');\n"
    "  std::vector<int> v = std::vector<int>(16, n);\n"
    "};\n"
    "template<int n> int valueOf(const S<n>& s) {\n"
    "  return int(s.s.size() + s.v.size());\n"
    "}\n",
}


def includes(lib, kind):
    head = ("#include <variant>\n" if lib == "std" else
            '#include "Lists/SM2/Variant.h"\n#include "Lists/LContainers.h"\n')
    if kind == "string":
        head += "#include <string>\n#include <vector>\n"
    return head


def chain(lib, n):
    if lib == "std":
        return "".join(f"  v.emplace<S<{i}>>();\n" for i in range(n))
    steps = ["  v.emplace<S<0>>();\n"]
    steps += [f"  v.replace<S<{i}>, S<{i + 1}>>();\n" for i in range(n - 1)]
    return "".join(steps)


def states_probe(lib, kind, n):
    states = ", ".join(f"S<{i}>" for i in range(n))
    text = includes(lib, kind) + STATES[kind]
    if lib == "std":
        text += f"using V = std::variant<std::monostate, {states}>;\n"
        text += "int valueOf(const std::monostate&) { return 0; }\n"
        visit = "  std::visit([&sum](auto& s) { sum += valueOf(s); }, v);\n"
    else:
        text += f"using List = ext::TL::List<{states}>;\n"
        text += "struct States { using type = List; };\n"
        text += "using V = ext::SM2::Variant<States>;\n"
        visit = "  v.visit<List>([&sum](auto& s) { sum += valueOf(s); });\n"
    text += "int use(V& v, const V& w) {\n  int sum = 0;\n"
    text += chain(lib, n) + visit
    text += "  V copy = w;\n  V moved = static_cast<V&&>(copy);\n"
    text += "  v = moved;\n  v = static_cast<V&&>(moved);\n"
    text += "  return sum;\n}\n"
    return text


CODEGEN_STATES = """struct E0 {};
struct E1 {};
struct E2 {};
struct T0 { int a = 1; double b = 2.5; };
struct T1 { int a = 2; double b = 3.5; };
struct T2 { int a = 3; double b = 4.5; };
struct N0 { std::string s = std::string(40, 'x'); };
struct N1 { std::vector<int> v = std::vector<int>(16, 1); };
struct N2 {
  std::string s = std::string(40, 'y');
  std::vector<int> v = std::vector<int>(16, 2);
};
int valueOf(const E0&) { return 1; }
int valueOf(const E1&) { return 2; }
int valueOf(const E2&) { return 3; }
int valueOf(const T0& t) { return t.a; }
int valueOf(const T1& t) { return t.a; }
int valueOf(const T2& t) { return t.a; }
int valueOf(const N0& n) { return int(n.s.size()); }
int valueOf(const N1& n) { return int(n.v.size()); }
int valueOf(const N2& n) { return int(n.s.size() + n.v.size()); }
template<class T> void consume(T&);
"""

KINDS = {"empty": "E", "trivial": "T", "nontrivial": "N"}


def codegen_probe(lib):
    text = includes(lib, "string") + "#include <new>\n" + CODEGEN_STATES
    if lib == "std":
        text += "int valueOf(const std::monostate&) { return 0; }\n"
    for kind, p in KINDS.items():
        states = f"{p}0, {p}1, {p}2"
        if lib == "std":
            text += f"using V{p} = std::variant<std::monostate, {states}>;\n"
            emplace = f"v.emplace<{p}0>();"
            replace = f"v.emplace<{p}1>();"
            visit = ("return std::visit([](const auto& s) "
                     "{ return valueOf(s); }, v);")
            call = ("std::visit([](auto& s) { if constexpr (!std::is_same_v"
                    "<decltype(s), std::monostate&>) consume(s); }, v);")
        else:
            text += f"using L{p} = ext::TL::List<{states}>;\n"
            text += f"struct W{p} {{ using type = L{p}; }};\n"
            text += f"using V{p} = ext::SM2::Variant<W{p}>;\n"
            emplace = f"v.emplace<{p}0>();"
            replace = f"v.replace<{p}0, {p}1>();"
            visit = (f"int r = 0; v.visit<L{p}>([&r](const auto& s) "
                     "{ r = valueOf(s); }); return r;")
            call = f"v.visit<L{p}>([](auto& s) {{ consume(s); }});"
        v = f"V{p}"
        text += f'extern "C" void {kind}_emplace({v}& v) {{ {emplace} }}\n'
        text += f'extern "C" void {kind}_replace({v}& v) {{ {replace} }}\n'
        text += f'extern "C" int {kind}_visit(const {v}& v) {{ {visit} }}\n'
        text += f'extern "C" void {kind}_call({v}& v) {{ {call} }}\n'
        text += f'extern "C" void {kind}_destroy({v}* v) {{ v->~{v}(); }}\n'
        text += (f'extern "C" void {kind}_copy({v}* to, const {v}& v) '
                 f'{{ ::new (to) {v}(v); }}\n')
        text += (f'extern "C" void {kind}_move({v}* to, {v}& v) '
                 f'{{ ::new (to) {v}(static_cast<{v}&&>(v)); }}\n')
    return text


def main():
    outdir, probe = sys.argv[1], sys.argv[2]
    parts = probe.split("-")
    lib = parts[0]
    if lib not in ("std", "sm2"):
        sys.exit(f"unknown library in {probe}")
    if parts[1:] == ["include"]:
        text = includes(lib, "trivial") + "int main() {}\n"
    elif parts[1:] == ["codegen"]:
        text = codegen_probe(lib)
    elif len(parts) == 3 and parts[1] in STATES:
        text = states_probe(lib, parts[1], int(parts[2]))
    else:
        sys.exit(f"unknown probe {probe}")
    path = os.path.join(outdir, probe + ".cpp")
    with open(path, "w") as out:
        out.write(text)
    print(path)


if __name__ == "__main__":
    main()
