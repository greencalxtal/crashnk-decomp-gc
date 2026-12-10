# Crash Nitro Kart port (P0 scaffold)

A native build of the decompiled source, kept apart from the matching
GameCube build. Model: `crashwoc-vita` (`port/` next to the decomp, `#ifdef
PORT` only, GameCube build untouched). Plan: `PLAN.md` section 5.

State: `crashnk_port` builds, links and runs; the engine core does **not**
initialise yet because the engine functions it needs are not decompiled.
"Blockers" below lists them in order. The whole engine object/meta range of
the DOL is decompiled now, so the meta registration entry point is real code;
what blocks it are the generic helpers behind it (`fn_80028178`,
`fn_80057240`).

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

Today: 6273 units compile (5351 twin sources, 922 hand-written), 25 pending
(libc declaration conflicts and two `sdk/msl/stdarg.h` includes, listed with
their first error in `gen/report.txt`).

- **Shims** (`SHIMS` in `gen_port.py`, textual, applied to a copy in `gen/`):
  `extern "C" extern` -> `extern "C"` (mwcc accepts it, g++ does not; the 6
  `evt_apply_setters_*` units), and the MSL `memset(void*, int, u32)`
  declaration of `ui_1b228c.cpp` -> `size_t` (on ILP32 `u32` is `unsigned
  long` but the host libc uses `size_t` = `unsigned int`, a conflicting C
  declaration on x86-32 and ARMv7). Add a row when a new unit needs one, with
  the reason.
- **Include overlay**: `include/` is the MSL/SDK tree (`stdio.h`, `string.h`,
  `stdlib.h`... would shadow the host libc), so units see only `dolphin/`,
  `ig/`, `rel/`, `main/` (only `twins.h` lives there), `macros.h`, `global.h`
  of it (symlinks in `gen/inc/`).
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

- **Function stub**: `port_trap("<symbol>", caller)`: prints the name and the
  caller address (the engine code that needed it, from the stub's return
  address) and aborts.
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

`crashnk_port` runs six stages (`src/main.cpp`):

| # | Stage | Today |
|---|---|---|
| 1 | platform: ILP32 layout, endian helpers, MSL float limits | passes |
| 2 | `igArenaMemoryPool::getMemorySize` (decompiled, `src/ig`) on a synthetic block | passes: returns `0x40`, the expected value |
| 3 | igMetaObject registry: `igArenaMemoryPool_getMetaObject` (DOL `0x8001C578`, real code from `src/ig/igMeta_8001C578.cpp`) | blocked by the DOL `.data` string `lbl_801FA1C8` (read by `fn_80057240`); behind it the engine context `lbl_802329D0` is null until `fn_8001CA00` runs in the boot |
| 4 | `igMemoryPool_getMetaObject` (DOL `0x80052638`) | blocked by the same `lbl_801FA1C8` / engine-context chain |
| 5 | engine memory subsystem: REL `fn_1_208` (`src/rel/rel_8.cpp`) | blocked after `fn_80054CEC` (trap, then a signal 11); behind them wait the missing engine functions and `fn_1_3DEC`, which creates `lbl_1_bss_894` |
| 6 | REL boot step `fn_1_4030` (REL `.text 0x4030`, the "initIGMemPools" string, called from `0x81C`) | blocked by a fatal signal: `lbl_1_bss_730` is still null because stage 5 does not reach `fn_1_3DEC` |

**Blockers, in order** (what `--survey` reports): in stages 3-4 the DOL `.data`
string `lbl_801FA1C8` (then the null engine context `lbl_802329D0`, which only
`fn_8001CA00` creates during the `fn_1_8` boot), then in stage 5
`fn_8004E1C0`, `fn_80058F80`, `fn_8004B0E8`, `fn_800468DC`, `fn_80054CEC` and the
memory system behind them. Stage 6 needs the boot manager that `fn_1_8` builds,
so it stays blocked until stage 5 reaches `fn_1_3DEC` (allocator) and
`fn_1_344` (manager constructor).

`--survey` keeps every stage alive: a trap returns 0 and a fatal signal that
follows an unusable stub result ends that stage (reported as blocked) instead
of killing the process.

Done criterion of P0 ("the engine core initialises in the PC build") is **not
met**: the scaffold builds, links and runs, two of six stages pass and the
missing symbols are documented above, as the task allows when the decompiled
code is not enough yet. The fourth pass added the memory-subsystem stage: it
runs the decompiled REL boot function `fn_1_208` for real instead of only
trapping at the pool-table entry points, and its report names the next missing
engine functions.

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

## Verified here (2026-12-09, second pass)

- `PORT_ARCH=host-dev` (64-bit): configure, build (1915 units + runtime +
  stubs), link and run work. Stage 1 passes; stage 2 is blocked by the
  `igObject` constructor; stage 3 runs the real `igArenaMemoryPool_getMetaObject`
  and is blocked by `fn_80028178`; stages 4-5 trap at their entry points.
  `--survey` reaches every stage and lists the stubs in call order;
  `--abort` aborts at the first one.
- All 1915 units compile with `g++ -m32 -fsyntax-only` against a stub 32-bit
  libc header set (`/tmp`, not in the repo), with the ILP32 static asserts
  active. That check is what found the `u32` vs `size_t` `memset` declaration
  now shimmed.
- The GameCube build stays green after the one `include/ig/ig_arena.h` change
  (a static assert guarded for 64-bit hosts): both retail hashes OK.
- **Not verified**: a real `-m32` link and run. This machine has no
  `gcc-multilib`/`g++-multilib`/`libc6-dev-i386` (only the 32-bit `libc6` runtime)
  and no sudo; the `x86-32` path of `CMakeLists.txt` and the 32-bit execution of
  `crashnk_port` are untested until those are installed.

## Verified here (2026-12-10, fourth pass)

- `PORT_ARCH=host-dev` (64-bit): configure, build, link and run work.
  `--survey`: stages 1-2 pass, stages 3-4 are blocked by the DOL `.data` string
  `lbl_801FA1C8` (and the null engine context behind it), stage 5
  (`fn_1_208`, new) by `fn_80054CEC` and the memory system behind it, stage 6
  (`fn_1_4030`) by a fatal signal because `lbl_1_bss_730` is still null.
- The include overlay now exposes `main/` (it holds only `twins.h`): 6273 units
  compile instead of 1915, pending units drop from 1028 to 25, and function
  stubs from 1835 to 1443.
- The trap counter now counts every stub call, not only the first hit of each
  distinct stub, so a stage that calls an already-listed stub again is reported
  as blocked instead of failing its self-check (stage 4 before this change).
