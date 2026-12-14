# SM2 demos

Walkthroughs of `ext::SM2` (headers under `Lists/SM2/`). Substance over
polish; Russian comments in the `.cpp` files.

## Build (CMake presets)

From the repo root, same presets as the project
(`gcc`, `clang-21`, `gcc-asan`, `gcc-tsan`):

```bash
cmake --preset gcc
cmake --build --preset gcc --target sm2_demos
```

One demo:

```bash
cmake --build --preset gcc --target sm2_demo_01_flat_door
./build/gcc/demos/sm2/sm2_demo_01_flat_door
```

Targets: `sm2_demo_01_flat_door` … `sm2_demo_05_context`, plus the
umbrella `sm2_demos`.

Demos are on by default (`TYPELIST_BUILD_DEMOS=ON` when TypeList is the
top-level project). To skip:

```bash
cmake --preset gcc -DTYPELIST_BUILD_DEMOS=OFF
```

Note: `./build.sh` only builds `CppPlayground4`; use the targets above
for demos.

## One-file compile (no CMake)

If the tree is already configured with includes pointing at the repo
root (`-I.` or the TypeList INTERFACE include):

```bash
c++ -std=c++23 -I. -Wall -Wextra \
  demos/sm2/01-flat-door.cpp -o /tmp/sm2_01
```

## Map

See [00-overview.md](00-overview.md) for the demo list and what is
deferred (Post/queues, Any, legacy SM, …).
