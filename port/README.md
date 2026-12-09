# Crash Nitro Kart port (P0 scaffold)

A native build of the decompiled source, kept apart from the matching
GameCube build. Model: `crashwoc-vita` (`port/` next to the decomp, `#ifdef
PORT` only, GameCube build untouched). Plan: `PLAN.md` section 5.

State: `crashnk_port` builds, links and runs; the engine core does **not**
initialise yet because the engine functions it needs are not decompiled.
"Blockers" below lists them in order.

## Build

Needs `cmake` (>= 3.16), `python3`, `g++`, `nm`/`objdump` and **a 32-bit C/C++
toolchain** (the port is ILP32 so structs keep the GameCube pointer layout;
`signed long` is 4 bytes as `dolphin/types.h` assumes).

```sh
# Debian/Ubuntu (what this machine lacks; nothing here runs sudo for you)
sudo apt install gcc-multilib g++-multilib

python3 scripts/extract_iso.py && scripts/fetch_tools.sh   # only for the GameCube build
cmake -S port -B build/port-x86-32            # x86-32 is the default PORT_ARCH
cmake --build build/port-x86-32 -j
./build/port-x86-32/crashnk_port              # --survey | --abort | --list
```

The port needs no game bytes and no retail image yet. `cmake` configure runs
`tools/find_twins.py --sources` (the twin sources go to
`build/GCNE7D/twins/`), so it needs only the checkout, not `ninja`.

If `-m32` is missing, configure stops and prints the packages to install.
To check that a change compiles and links without the 32-bit toolchain:

```sh
cmake -S port -B build/port-dev -DPORT_ARCH=host-dev && cmake --build build/port-dev -j
./build/port-dev/crashnk_port
```

`host-dev` is a 64-bit smoke build: `sizeof(long)` is 8, so it does **not**
have the GameCube layout and says so at start-up. Never judge behaviour with it.

## What is in port/

| Path | Role |
|---|---|
| `CMakeLists.txt` | `-DPORT`, force-included prelude, runs the generators, builds `crashnk_port` |
| `include/port_prelude.h` | `-include`d in every unit: `PORT`, ILP32 asserts, `_Static_assert` for C++, big-endian load/store helpers, `gc_*` fixed-width aliases |
| `include/port_stub.h`, `src/port_runtime.c` | trap runtime, data-stub guard pages, the MSL float limits the port provides (`__float_epsilon/max/min`, checked against the DOL) |
| `src/main.cpp` | engine-core bring-up: staged init that reports how far it gets |
| `tools/gen_port.py` | source list from what is decompiled today (compile probe, shims, report) |
| `tools/gen_stubs.py` | trap stubs for every undefined symbol, generated after compiling |

Generated, under the build directory (`build/` is gitignored): `gen/sources.cmake`
(the list), `gen/report.txt` (compiled / shimmed / pending / replaced),
`gen/inc/` (include overlay), `stubs.c`, `stubs.txt` (the stub list).

## Sources

`gen_port.py` takes `src/ig`, `src/rel` and the twin sources
(`tools/find_twins.py --sources`), applies shims to a copy, compiles each unit
with the host compiler (`-fsyntax-only`, the flags of the build) and puts the
ones that pass in the build. Units that do not pass are listed as **pending**
with their first error in `gen/report.txt`; they never stop the build. `src/` is
never edited; when decompiled code needs a port-only change it goes in an
`#ifdef PORT` guard.

Today: 626 units compile (609 twin sources, 17 hand-written), 0 pending.

- **Shims** (`SHIMS` in `gen_port.py`, textual, applied to a copy in `gen/`):
  `extern "C" extern` -> `extern "C"` (mwcc accepts it, g++ does not; the 6
  `evt_apply_setters_*` units). Add a row when a new unit needs one, with the
  reason.
- **Include overlay**: `include/` is the MSL/SDK tree (`stdio.h`, `string.h`,
  `stdlib.h`... would shadow the host libc), so units see only `dolphin/`,
  `ig/`, `rel/`, `macros.h`, `global.h` of it (symlinks in `gen/inc/`).
- **Replaced, not linked**: `src/runtime` (CodeWarrior runtime, MSL C) and
  `src/sdk` (Dolphin SDK). The host libc/libstdc++ and the port platform layer
  replace them (P3, P5); they need mwcc (`asm` bodies, lvalue casts, SDK
  headers), and most do not compile on the host (`gen/report.txt` counts them).
  `rand.c` is the one to revisit if the game needs the exact sequence.
- Host flags: `-fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks`
  (decompiled code type-puns and tests `this`), `-msse2 -mfpmath=sse
  -ffp-contract=off` (single-precision floats, not x87).

## Stubs

After compiling, `gen_stubs.py` reads the symbol tables of all objects and
generates one stub per symbol that is undefined and not exported by libc, libm,
libstdc++ or libgcc_s (without those libraries at hand it stubs only decomp-like
names). Function or data comes from `config/GCNE7D/symbols*.txt`, then the
name (`fn_`, `lbl_`, `__vt__`...), then the relocations that reference it.

- **Function stub**: `port_trap("<symbol>")`: prints the name and the caller
  address and aborts.
- **Data stub**: an object on its own `PROT_NONE` pages, sized from the symbols
  file. Taking its address works; reading or writing it prints the symbol
  (REL `.data`/`.bss` is not loaded yet, P2). It is armed before the static
  initializers run, so a unit that reads a missing symbol at start-up is caught.
  `PORT_NO_DATA_GUARD=1` disables it.
- **Trap mode** (`PORT_TRAP` or the flags of `crashnk_port`): `abort` (default
  of the library), `stage` (default of `crashnk_port`: the stage unwinds and the
  next one runs), `continue`/`--survey` (the stub returns 0 and each distinct
  stub is listed once, in call order).

When a worker's decompiled unit defines a symbol, the stub disappears at the
next configure; the list in `stubs.txt` only shrinks. Re-run `cmake` after
merging decomp work (it also re-runs when `src/ig`, `src/rel` or `twins.txt`
change).

## Engine core bring-up

`crashnk_port` runs five stages (`src/main.cpp`):

| # | Stage | Today |
|---|---|---|
| 1 | platform: ILP32 layout, endian helpers, MSL float limits | passes |
| 2 | `igArenaMemoryPool::getMemorySize` (decompiled, `src/ig`) on a synthetic block | passes: real engine code runs in the PC build |
| 3 | igMetaObject registry: `igArenaMemoryPool_getMetaObject` (DOL `0x8001C578`, builds the meta object through `fn_80057240`) | blocked |
| 4 | `igMemoryPool_getMetaObject` (DOL `0x80052638`) | blocked |
| 5 | REL boot step `fn_1_4030` (REL `.text 0x4030`, the "initIGMemPools" string, called from `0x81C`) | blocked |

**Blockers, in order**: `igArenaMemoryPool_getMetaObject`,
`igMemoryPool_getMetaObject`, `fn_1_4030`. The `--survey` list is only the
entry points: behind them wait `fn_80057240` (the generic igMetaObject builder,
`docs/SYMBOLS.md`) and `fn_1_40A8`, `fn_1_44EC`, `fn_800DF1E0`, `fn_800DF1EC`
(the callees of `fn_1_4030`), none decompiled yet. Next step once the engine-core
workers merge: replace the three entry points in `main.cpp` by the real engine
init call chain and re-run `--survey` for the next list.

Done criterion of P0 ("the engine core initialises in the PC build") is **not
met**: the scaffold builds, links and runs, and the missing symbols are
documented above, as the task allows when the decompiled code is not enough yet.

## Hazards for the next steps

- **Bitfields**: mwcc allocates from the most significant bit (big endian);
  g++ on little-endian hosts from the least. `igArenaBlock` (`ig_arena.h`) is
  self-consistent for memory the port allocates itself, wrong for any block read
  from game data. Data loaded from disc needs swapping at load (P2) and
  bitfield structs a reversed field order under `#ifdef PORT`.
- **Virtual tables**: g++ (Itanium ABI) and mwcc lay vtables differently
  (mwcc: two header words, slot at `8 + 4 * n`). Source-level virtuals are fine;
  anything that indexes a vtable by offset, or reads one from data, is not.
- **`this == 0` and signed wrap** are tolerated by the flags above, not by `-O2`
  without them.
- **Pointers in loaded data** stay 4 bytes on an ILP32 host: the loader must
  relocate GameCube addresses to host pointers once (`port_addr_to_ptr`).
  The Vita (ARMv7) is ILP32 too.
- **Static initializers**: every REL unit copies FLT_EPSILON/MAX/MIN at start-up
  (`include/rel/float_statics.h`); the port defines the three int arrays.

## Verified here (2026-12-09)

- `PORT_ARCH=host-dev` (64-bit): configure, build (626 units + runtime + stubs),
  link and run work; stage 2 runs decompiled engine code; stages 3-5 trap;
  `--abort` aborts with the symbol name.
- All 626 units compile with `g++ -m32 -ffreestanding -fsyntax-only` and as
  objects against a stub libc header set, with the ILP32 static asserts active,
  and `gen_stubs.py` produces the same stub list from the 32-bit objects.
- **Not verified**: a real `-m32` link and run. This machine has no
  `gcc-multilib`/`g++-multilib`/`libc6-dev-i386` (only the 32-bit `libc6` runtime)
  and no sudo; the `x86-32` path of `CMakeLists.txt` and the 32-bit execution of
  `crashnk_port` are untested until those are installed.
