#!/usr/bin/env python3
"""Generates one compile-time probe of the State Machine.

Usage: gen.py OUTDIR PROBE; prints the path of OUTDIR/PROBE.cpp.

PROBE is "empty" (an empty translation unit) or
LIB-include, or LIB-SHAPE-USE-KxM[-queue][-factories][-nothrow]:
  LIB    master (ext::SM, flat only) or sm2 (ext::SM2);
  SHAPE  flat: K groups of M states in one machine; nested: K composite
         states of M states each; parallel: Parallel of K regions of M
         states;
  USE    parse: the lists of the table; check: the checks of the table;
         machine: a machine that starts and processes four events;
         node (sm2 only): the same with the node of the machine, without
         the object;
  queue: the guarded actions post an event; factories: in flat every
         fourth target of a group is built by a factory, in nested every
         composite target by a factory of the root that gives the datum of
         its machine (sm2 only); nothrow: the guards, the on_entry and
         on_exit, the factories and the actions that post nothing are
         noexcept.

The states of group k are St<k, m>: Ev<0> goes round the group, Ev<1>
back to its first state; in flat and nested Ev<2> goes to the next
group and Ev<3> back to the first one. Every second edge of a group has
a guard and an action, every fourth state on_entry and on_exit."""
import os
import sys

PRELUDE = """template<int n> struct Ev { int p = n; };
template<int k, int m> struct St { int v = 0; };
template<int k, int m> bool g(const St<k, m>& s, const Ev<0>& e) NOEXCEPT {
  return s.v + e.p >= 0;
}
template<int k, int m> void en(St<k, m>& s) NOEXCEPT { s.v = 1; }
template<int k, int m> void ex(St<k, m>& s) NOEXCEPT { s.v = 0; }
template<int k, int m> St<k, m> mk(const Ev<0>& e) NOEXCEPT { return {e.p}; }
"""

CHILD_DATUM = """template<int k> struct Ld { int v = k; };
template<int k, int n> Ld<k> ld(const Ev<n>& e) NOEXCEPT { return {e.p + k}; }
"""

ACTION = "template<int k, int m> void a(St<k, m>& s) NOEXCEPT { ++s.v; }\n"

POSTING_ACTION = """template<int k, int m>
void a(St<k, m>& s, ext::SM2::Post<Ev<1>>& post) {
  ++s.v;
  static_cast<void>(post.post(Ev<1>{}));
}
"""


class Probe:
    def __init__(self, name):
        parts = name.split("-")
        self.lib, self.shape, self.use = parts[0], parts[1], parts[2]
        self.k, self.m = (int(x) for x in parts[3].split("x"))
        self.queue = "queue" in parts[4:]
        self.factories = "factories" in parts[4:]
        self.nothrow = "nothrow" in parts[4:]
        if self.lib == "master" and (self.shape != "flat" or self.queue or
                                     self.factories):
            sys.exit(f"{name}: master has only flat machines")
        if self.lib == "master" and self.use == "node":
            sys.exit(f"{name}: master has no node")

    def target(self, k, m):
        if self.factories and self.shape == "flat" and m % 4 == 1:
            return f"state<St<{k}, {m}>>(mk<{k}, {m}>)"
        return f"state<St<{k}, {m}>>"

    def group(self, k, initial):
        M = self.m
        rows = []
        for m in range(M):
            star = "*" if initial and m == 0 else ""
            src = f"{star}state<St<{k}, {m}>>"
            fun = f"[g<{k}, {m}>] / a<{k}, {m}>" if m % 2 == 0 else ""
            nxt = self.target(k, (m + 1) % M)
            rows.append(f"{src} + event<Ev<0>>{fun} == {nxt}")
            if m != 0:
                rows.append(f"state<St<{k}, {m}>> + event<Ev<1>> == "
                            f"state<St<{k}, 0>>")
            if m % 4 == 0:
                rows.append(f"state<St<{k}, {m}>> <<= en<{k}, {m}>")
                rows.append(f"state<St<{k}, {m}>> >>= ex<{k}, {m}>")
        return rows

    def flat_rows(self):
        K, M = self.k, self.m
        rows = []
        for k in range(K):
            rows += self.group(k, k == 0)
            for m in range(M):
                rows.append(f"state<St<{k}, {m}>> + event<Ev<2>> == "
                            f"state<St<{(k + 1) % K}, 0>>")
                if k != 0:
                    rows.append(f"state<St<{k}, {m}>> + event<Ev<3>> == "
                                f"state<St<0, 0>>")
        return rows

    def head(self):
        if self.lib == "master":
            src = '#include "Lists/StateMachine.h"\n'
            src += "using namespace ext::SM;\n"
        else:
            header = {"parse": "Table", "check": "Checks",
                      "node": "StateMachine", "machine": "Object"}[self.use]
            if self.use == "check" and self.shape != "flat":
                header = "StateMachine"
            src = f'#include "Lists/SM2/{header}.h"\n'
            if self.shape == "parallel" and self.use == "machine":
                src += '#include "Lists/SM2/Parallel.h"\n'
            src += "using namespace ext::SM2;\n"
        prelude = PRELUDE + (POSTING_ACTION if self.queue else ACTION)
        if self.factories and self.shape == "nested":
            prelude += CHILD_DATUM
        return src + prelude.replace(" NOEXCEPT",
                                     " noexcept" if self.nothrow else "")

    def composite(self, k, n):
        if self.factories:
            return f"state<C{k}>(ld<{k}, {n}>)"
        return f"state<C{k}>"

    def use_lists(self, table):
        if self.lib == "sm2":
            lists = ("Edges", "States", "InitialStates", "FinalStates",
                     "Events", "OnEntries", "OnExits", "MarkerFactories",
                     "StateFactories", "Unsupported")
            uses = " &&\n".join(f"              ext::TL::isList<Lists::{name}>"
                                for name in lists)
            return (f"using Lists = Table<{table}>;\n"
                    "static_assert(Lists::isTable && !Lists::hasRejected);\n"
                    f"static_assert(\n{uses});\n")
        return f"""struct Lists {{
  using Result = decltype({table}{{}}());
  static constexpr bool isTable = ext::Values::isTuple<Result>;
  static constexpr bool hasRejectedFunction =
      DSL::hasRejectedFunction<Result>;
  using Data = Convert::ExtractTransitionData<{table}>;
  using EdgeList = Convert::EdgeList<Data>;
  using EnExList = Convert::EnExList<Data>;
  using States = Convert::ExtractStates<Data>;
  using InitStates = Convert::ExtractInitialStates<Data>;
  using FinalStates = Convert::ExtractFinalStates<Data>;
  using Events = Convert::ExtractEvents<EdgeList>;
  using Edges = ext::TL::fast::NoDuplicates<Convert::TrimEdges<EdgeList>>;
  using EnExListT = Convert::ExtractEntryExit<EnExList, States>;
}};
static_assert(Lists::isTable && !Lists::hasRejectedFunction);
static_assert(ext::TL::isList<Lists::EnExListT>);
"""

    def use_checks(self, table):
        if self.lib == "sm2":
            return (f"static_assert(Checks<{table}>::result == "
                    "CheckResult::Passed);\n")
        return ("static_assert(ext::SM::Implementation::SmFromTable_t<"
                f"{table}>::result ==\n"
                "              ext::SM::Implementation::CheckResult::Passed);"
                "\n")

    def use_machine(self, machine, events):
        calls = "".join(f"  r += s.process(Ev<{e}>{{}});\n" for e in events)
        if self.lib == "master":
            create = f"  {machine} s;\n"
        elif self.use == "node":
            create = f"  ext::SM2::detail::Node<{machine}> s;\n"
        else:
            create = f"  auto s = Create<{machine}>();\n"
        return (f"int use() {{\n{create}  s.start();\n  int r = 0;\n{calls}"
                "  return r;\n}\n")

    def generate(self):
        src = self.head()
        K = self.k
        if self.shape == "flat":
            src += table("Root", self.flat_rows())
            machine = "StateMachine<Root>"
            events = range(4)
        else:
            for k in range(K):
                src += table(f"T{k}", self.group(k, True))
                data = (f", Data<Ld<{k}>>" if self.factories and
                        self.shape == "nested" else "")
                src += f"using C{k} = StateMachine<T{k}{data}>;\n"
            if self.shape == "nested":
                rows = [f"*state<C0> + event<Ev<2>> == {self.composite(1, 2)}"]
                for k in range(1, K):
                    rows.append(f"state<C{k}> + event<Ev<2>> == "
                                f"{self.composite((k + 1) % K, 2)}")
                    rows.append(f"state<C{k}> + event<Ev<3>> == "
                                f"{self.composite(0, 3)}")
                src += table("Root", rows)
                machine = "StateMachine<Root>"
                events = range(4)
            else:
                regions = ", ".join(f"region<C{k}>" for k in range(K))
                src += (f"struct Root {{\n  constexpr auto operator()() const "
                        f"noexcept {{\n    return parallel({regions});\n"
                        "  }\n};\n")
                machine = "StateMachine<Root>"
                events = range(2)
        if self.use == "parse":
            src += self.use_lists("Root")
        elif self.use == "check":
            src += self.use_checks("Root")
        else:
            src += self.use_machine(machine, events)
        return src


def table(name, rows):
    body = ",\n        ".join(rows)
    return (f"struct {name} {{\n  constexpr auto operator()() const "
            f"noexcept {{\n    return transition(\n        {body});\n"
            "  }\n};\n")


def generate(name):
    if name == "empty":
        return ""
    if name == "master-include":
        return '#include "Lists/StateMachine.h"\n'
    if name == "sm2-include":
        return '#include "Lists/SM2/Object.h"\n'
    return Probe(name).generate()


def main():
    out, name = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    path = os.path.join(out, name + ".cpp")
    with open(path, "w") as f:
        f.write(generate(name))
    print(path)


main()
