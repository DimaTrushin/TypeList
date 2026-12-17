# Rules for agents

These rules apply to every agent working on this repository, whatever
the tool. The setup of a particular machine (build servers, hooks) is
not here: each developer keeps it locally, outside git.

## How to use these rules

The rules serve better code; they are not absolute. Library code uses
tricks that speed up compilation on purpose, and a rule may be
unforeseen or badly worded. When you see a better way that breaks a
rule, do not silently obey or silently break it: bring it to the author
as a proposal (in your report, with the reason and, where it matters,
the numbers), so that the code or the rule changes. Agents that cannot
wait for an answer follow the rule meanwhile, unless breaking it is
clearly better; then they say so in the report.

A report for the author is self-contained: the task and the question it
answers, what was compared (the code or an exact description of each
variant), what the numbers measure and against what, and the
conclusion. It is understood without earlier reports; every name made
up along the way (a variant, a stage, a probe) is defined where it
first appears. It does not explain what the language already guarantees
(members are destroyed with their object): the reader then looks for a
catch that is not there.

## Code style

- Compile time comes first, but never at the cost of run time: measure
  both (compile time and peak memory; instructions per step, sizeof,
  .text) before and after a change that may affect them.
- Built-in functions only through the `EXT_` macros (`EXT_IS_SAME`,
  `EXT_IS_BASE_OF`, ...), so that `EXT_NO_BUILTINS` keeps working.
- `TL::fast::` wherever the list is known to be valid.
- A named `enum class` instead of a `bool` parameter or variable. A
  `bool` result is fine when the name asks a question (`is`/`are`,
  `has`/`have`: `isStarted()`, `hasFinal<C>`) or states a relation
  that is true or false (`contains`, `accepts`: `acceptsEvent<E>`); a
  verb of an action (`closes`, `movesOn`) is not a question.
- No `reinterpret_cast`.
- Never write bare `unsigned`: spell the type in full, `unsigned int`
  (also in casts: `static_cast<unsigned int>(x)`, not `unsigned(x)`).
- Specific, full names; no terse ones like `Fs` or `Fy`. A name never
  repeats a namespace of the library (`TL`, `EL`, `AL`, ...). When a
  short name is needed (mangled length), abbreviate words (`StLt`), never
  ALL CAPS: that is for macros only. Template parameter names are not
  mangled; the names of class templates and their arguments are.
- A scope guard object is named `guard`: its type tells what it does,
  and a name that starts with a verb reads as a function.
- No `[&]` lambdas: capture explicitly.
- A lambda is written where it is passed. One that needs a name (kept in
  a variable, used twice) is a function or a function object.
- No unreachable code and no duplicated logic: one helper or one named
  constant instead of repeated branches or conditions.
- At most 80 columns; clang-format clean (the repo `.clang-format`) with
  clang-format 22: other versions format differently, and version 21
  breaks `Loop.h`. Check every changed file before a commit.
- Ideally there are no comments: names and code tell what happens. A
  comment is a very short note of a decision the code cannot show. If a
  better name removes a comment, rename instead. Never history, never
  what the code does, never why the change is right.
- A diagram of a structure (like the one of `Object`) is the comment
  worth writing: it shows at a glance what the code shows only spread
  out.

## Design principles

- Nothing obtained by reference at construction is stored in an object
  that outlives the call. A node keeps nothing from its parent: the
  logger, the queue and the context reach it as arguments of each call.
  A scope guard (`ResetIfThrows`, `ExitOnThrow`) may keep references: it
  lives inside one call, so they are as valid as the arguments of that
  call.
- The state is controlled by the transition rules.
- No crutch code for exceptions in user code or around single calls: the
  library automates it (guards selected by `noexcept` and
  `areExceptionsOn`).
- A `catch (...) { ...; throw; }` costs the clang inliner about 140
  units against a threshold of 225 (clang-21 -O2), so the function
  holding it usually stays out of line; a flag guard costs almost
  nothing. Use a flag guard when the cleanup cannot throw. Where a `try`
  is needed, keep its function small, and never wrap in it a callable
  passed in by the caller: all of its body would stay out of line too.
