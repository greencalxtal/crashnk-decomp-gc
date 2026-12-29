# Crash Nitro Kart port (P0 scaffold)

A native build of the decompiled source, kept apart from the matching
GameCube build. Model: `crashwoc-vita` (`port/` next to the decomp, `#ifdef
PORT` only, GameCube build untouched). Plan: `PLAN.md` section 5.

State: `crashnk_port` builds, links and runs; the engine core does **not**
initialise yet because the engine functions it needs are not decompiled.
"Blockers" below lists them in order. The DOL `.data`/`.rodata` objects the
linked units reference are now loaded from the user's own `main.dol`/`main.rel`
into the build directory (`gen_data.py`), so the meta registration chain runs
on real game data; what blocks it now are the engine functions behind it
(`fn_8001CE00`, then `fn_80058F80`).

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

The port needs the decompiled sources, not the game image: `cmake` configure
runs `tools/find_twins.py --sources` (the twin sources go to
`build/GCNE7D/twins/`), so it needs only the checkout, not `ninja`. If
`orig/GCNE7D/sys/main.dol` and `main.rel` exist (the user's own image, see the
main README), the build also copies the `.data`/`.rodata` objects the linked
units reference out of them into the build directory; without them those
symbols stay guarded trap stubs and the port still builds and runs.

If `-m32` is missing, configure stops and prints the packages to install.
To check that a change compiles and links without the 32-bit toolchain:

```sh
cmake -S port -B build/port-dev -DPORT_ARCH=host-dev && cmake --build build/port-dev -j
./build/port-dev/crashnk_port
```

`host-dev` is a 64-bit smoke build: `sizeof(long)` is 8, so it does **not**
have the GameCube layout and says so at start-up. Never judge behaviour with it.

The same CPU can be run on the PC under qemu (`sudo apt install
g++-arm-linux-gnueabihf qemu-user-static`; on Debian this removes
`g++-multilib`). Prefer it for behaviour: on x86-32 a function returning a
ref object and one writing to an out pointer do not share a calling
convention, on ARM (and PowerPC) they do.

```sh
cmake -S port -B build/port-arm -DPORT_ARCH=linux-arm -DCMAKE_SYSTEM_NAME=Linux \
    -DCMAKE_SYSTEM_PROCESSOR=arm -DCMAKE_C_COMPILER=arm-linux-gnueabihf-gcc \
    -DCMAKE_CXX_COMPILER=arm-linux-gnueabihf-g++
cmake --build build/port-arm -j
qemu-arm -L /usr/arm-linux-gnueabihf build/port-arm/crashnk_port --survey
```

The PS Vita target is an ARMv7 ILP32 ELF built with the VitaSDK toolchain
(compile and link only: it is not deployed from this scaffold):

```sh
export VITASDK=/path/to/vitasdk
cmake -S port -B build/port-vita -DPORT_ARCH=vita-arm \
    -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake
cmake --build build/port-vita -j
# -> build/port-vita/crashnk_port, an ELF32 ARM EABI5 executable
```

## What is in port/

| Path | Role |
|---|---|
| `CMakeLists.txt` | `-DPORT`, force-included prelude, runs the generators, builds `crashnk_port` |
| `include/port_prelude.h` | `-include`d in every unit: `PORT`, ILP32 asserts, `_Static_assert` for C++, big-endian load/store helpers, `gc_*` fixed-width aliases |
| `include/port_stub.h`, `src/port_runtime.c` | trap runtime, data-stub guard pages, the MSL float limits the port provides (`__float_epsilon/max/min`, checked against the DOL) |
| `src/main.cpp` | engine-core bring-up: staged init that reports how far it gets |
| `src/msl_heap.cpp` | the MSL heap entry point (`fn_80073644` = retail malloc) mapped to the host libc; `free` is the host symbol already |
| `src/dvd_host.cpp` | the `DVD*` calls over an extracted tree (`PORT_DISC_ROOT`, default the current directory; see Assets); synchronous reads only |
| `src/audio_host.cpp` | silent AI, MIX and AX: voices can be taken and set, nothing plays |
| `src/gx_host.cpp`, `include/port_fifo.h` | the hardware behind the game's GX library: the command FIFO, the draw-done and token interrupts, the feed to VGX (see Graphics) |
| `src/arena_host.cpp` | `fn_8001B618`, the core of the engine's arena allocator, on host memory |
| `tools/gen_port.py` | source list from what is decompiled today (compile probe, shims, report) |
| `tools/gen_data.py` | `.data`/`.rodata` objects from the user's `main.dol`/`main.rel`, big-endian converted, pointers relocated by symbol |
| `tools/gen_stubs.py` | trap stubs for every undefined symbol, generated after compiling |
| `tools/gc_assets.py` | lists, checks and extracts `assets.gfc`/`assets.gob` from the image into `build/assets/`; self-check in `tools/test_gc_assets.py` |

Generated, under the build directory (`build/` is gitignored): `gen/sources.cmake`
(the list), `gen/report.txt` (compiled / shimmed / pending / replaced),
`gen/inc/` (include overlay), `data.c` + `data_provided.txt` + `data.txt` (game
data), `stubs.c`, `stubs.txt` (the stub list).

## Sources

`gen_port.py` takes `src/ig`, `src/png`, `src/zlib`, `src/auto`, `src/rel`, the game's GX library
(`GX_UNITS`, see Graphics) and the twin sources
(`tools/find_twins.py --sources`), applies shims to a copy, compiles each unit
with the host compiler (`-fsyntax-only`, the flags of the build) and puts the
ones that pass in the build. Units that do not pass are listed as **pending**
with their first error in `gen/report.txt`; they never stop the build. The
generators never edit `src/`; it changes by hand only to fix a decompilation error,
and port-only code there goes in an `#ifdef PORT` guard.

Today on the 64-bit host-dev probe: 7682 units compile, 30 pending (libc
declaration conflicts that only exist where `size_t` is 8 bytes; the real
ILP32 targets are covered by the ARM sweep below).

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

### Boot-path stubs

Most of the function stubs are cold code: `port/tools/boot_stubs.py` walks the
retail call graph (the split assembly of `main.dol`/`main.rel` under
`build/GCNE7D/`) from a root and prints only the reached functions that are
still stubs, in call order, with their retail size. It needs a checkout where
the GameCube build has run once.

| Root | Functions reached | Still stubs |
|---|---|---|
| `fn_1_8` (REL boot entry, `rel_8.cpp`) | 4636 | 258 |
| `fn_1_760` (boot step, `rel_760.cpp`) | 4421 | 240 |
| `fn_1_4030` ("initIGMemPools" stage) | 281 | 0 |

The latest host-dev build has 1622 function stubs in total. The `fn_1_8` count
is the number of reached stubs (171 of them leaves); a new unit removes its own
stubs but exposes its callees, so the count moves both ways: the N1-BOOT round
of 2026-12-11 covered 37 units (4 matched, 33 equivalent), removing their 37
stubs and exposing 31 callees, for a net 277 -> 271. The follow-up N1-BOOT
round added 7 equivalent units (`fn_1_1AF214`, `fn_1_1DA8F8`, `fn_1_1AE9F8`,
`fn_1_1D80B0`, `fn_1_1D8454`, `fn_1_1AF370`, `fn_1_1DA4C4`) and the port-layer
replacements `OSGetTime`, `DVDGetDriveStatus` and `fn_800081C4`: `fn_1_8`
286 -> 282, `fn_1_760` 259 -> 255, `fn_1_4030` 3 -> 0. The next N1-BOOT round added 13 units (5 matched, 8 equivalent: `fn_1_800DC`, `fn_1_2921D8`, `fn_1_3F488`, `fn_1_42F8C`, `fn_1_108620`/`fn_1_108680`, `fn_1_4ED10`, `fn_1_4EDD8`, `fn_1_138E14`, `fn_1_1B8D78`, `fn_1_97CE0`, `fn_1_13B864`, `fn_1_275BE4`, `fn_1_1CDEC8`): `fn_1_8` 282 -> 275, `fn_1_760` 255 -> 248, `fn_1_4030` stays 0. The 2026-12-11 boot-path batch added 13 equivalent units (`fn_1_106EE4`, `fn_1_106F40`, `fn_1_87710`, `fn_1_10267C`, `fn_1_12F91C`, `fn_1_13717C`, `fn_1_1380C0`, `fn_1_176610`, `fn_1_213D9C`, `fn_1_2526B8`, `fn_1_258AA8`, `fn_1_246CC`, `fn_1_2AC15C`, `fn_1_7A80`): `fn_1_8` 275 -> 276, `fn_1_760` 248 -> 249, `fn_1_4030` stays 0; the count rises because the new units expose more callees than they define, while the leaf count falls 184 -> 176. The 2026-12-11 leaf round added ten units (three matched: the element accessor `fn_1_392DC` and the two three-word clears `fn_1_2760F4`/`fn_1_2765BC`; seven equivalent: `fn_1_238660`/`fn_1_238788`, `fn_1_278378`, `fn_1_1795AC`, `fn_1_247BC`/`fn_1_247FC`, `fn_1_4E498`, `fn_1_59CFC`), port shims for mwcc `__declspec(section)`, the libc redeclarations and `fake_tgmath.h`/`__frsqrte`, and the `OSResumeThread`/`__cvt_fp2unsigned` replacements: `fn_1_8` 284 -> 258 (171 leaves), `fn_1_760` 240, `fn_1_4030` stays 0. The 2026-12-11 N1-BOOT continuation unblocked the last four pending port units (igObject construction through the global placement new, the strrchr overload cast), replaced the SDK leaves `VIWaitForRetrace`, `__ieee754_log` and `__cvt_sll_flt`, and added seven REL units (`fn_1_1A12E4`, `fn_1_1CA3D4`, `fn_1_1D4600`, `fn_1_59B08`, `fn_1_6C3A8` matched, `fn_1_106EC`, `fn_1_8020C`): `fn_1_8` 258 -> 263 (175 leaves), `fn_1_760` 240 -> 245, `fn_1_4030` stays 0; the count rises because the new units expose more callees than they define.

The `fn_1_4030` path is closed: its last stubs were the formatter helpers of
the 0x139724 TU (`fn_1_139724`, `fn_1_139844`, `fn_1_139E64`, `fn_1_13A2BC`,
reconstructed in `src/rel/rel_139724.cpp` together with `fn_1_139A64`). The
counts above are the host-dev stub list of the latest build; they
depend on which units the architecture compiles, so the `fn_1_8`/`fn_1_760`
numbers move as units are added.

## Engine core bring-up

`crashnk_port` runs ten stages (`src/main.cpp`):

| # | Stage | Today |
|---|---|---|
| first | `gx-fifo`: the write FIFO of the GX library (see Graphics) | passes |
| 1 | platform: ILP32 layout, endian helpers, MSL float limits | passes |
| after 1 | static-init: the constructors that the source registers in `.ctors`. The host compiler drops them, so `gen_data.py` rebuilds the list (`port_ctors`) from the image, in retail order; `--boot` runs them first too | passes |
| 2 | `igArenaMemoryPool::getMemorySize` (decompiled, `src/ig`) on a synthetic block | passes: returns `0x40`, the expected value |
| 3 | engine context: `fn_8001CA00` (DOL `0x8001CA00`, `src/ig/igMeta_8001CA00.cpp`), the `lbl_802329D0` creator of the boot | passes |
| 4 | igMetaObject registry: `igArenaMemoryPool_getMetaObject` (DOL `0x8001C578`, real code from `src/ig/igMeta_8001C578.cpp`) | passes |
| 5 | `igMemoryPool_getMetaObject` (DOL `0x80052638`) | passes |
| 6 | engine memory subsystem: REL `fn_1_208` (`src/rel/rel_8.cpp`) | passes; the stage first reserves the 8 MB extra heap (`lbl_80297520`) that the DOL `main()` provides |
| 7 | REL boot step `fn_1_4030` (REL `.text 0x4030`, the "initIGMemPools" string, called from `0x81C`) | passes: `fn_1_3EF4` and `fn_1_4030` on the boot manager, as in `fn_1_760`; creates the six pools with a budget at UI level |
| 8 | IGB load: the engine's own `igIGBFile::readFile` on `gcn/gfx/ui/butanim.igb` | passes with `PORT_DISC_ROOT` set, skipped without it: 11 objects, the classes `gc_assets.py` lists |

No stage hits a stub today (`--survey`, ARM).

`--boot` runs the game's real entry point instead of the stages: `fn_1_8`, which
calls `fn_1_760` (`src/rel/rel_760.cpp`), where the main loop is. Combine it with
`--survey` to go past stubs, and with `--frames N` to stop after N video retraces
(without it the run does not end). On ARM (2026-12-26) it reaches the main loop: it
creates the display and the renderer, opens `assets.gfc`, reads and decompresses
the configuration `.csv` files from `assets.gob`, and starts the audio, which is
silent (`src/audio_host.cpp`). The game's one extra thread is not created
(`OSCreateThread`, from `fn_8003E4EC`). It then loads the menu scripts,
dictionaries and images, and draws and presents frames until the limit. With the
GL back end the first logo of the intro (`ui/introdsc.dat`) looks right; the
intro stays on it (state 11, `src/rel/rel_12a0.cpp`).

Test runs: `PORT_VCLOCK=1` makes the clock virtual (`OSGetTime` moves 1/60 s per
retrace, alarm waits jump instead of sleeping), so a run is identical on every host and
does not wait in real time. `PORT_PAD="frame:mask,..."` scripts pad 1 and
`PORT_GX_DUMP=<prefix>` writes the frames; run several schedules in parallel, each in its own directory.

`--survey` keeps every stage alive: a trap returns 0 and a fatal signal that
follows an unusable stub result ends that stage (reported as blocked) instead
of killing the process.

Done criterion of P0 ("the engine core initialises in the PC build") is **not
met**: the scaffold builds, links and runs, two of seven stages pass and the
missing symbols are documented above, as the task allows when the decompiled
code is not enough yet. The fifth pass loaded the game data the units reference
(1,699 DOL/REL symbols, 55,507 bytes) from the user's own image into the build
directory, replaced the retail MSL heap with the host libc, and added the
engine-context stage before the meta registry ones.

## Assets (P2)

```sh
python3 port/tools/gc_assets.py [ISO] [--list]   # default image: as scripts/extract_iso.py
python3 port/tools/test_gc_assets.py             # self-check on synthetic data
```

Checked on the retail image (2026-12-26): 2091 files, 136,301,962 bytes, 3684
blocks, no error in any bound, size, path crc32, contents crc32 or block
adler32. All 487 `.igb` files parse to the last byte. The container layout is in
the docstring of `gc_assets.py` and in `include/ig/ig_gfc.h`, `include/ig/ig_igb.h`.

**IGB files are little-endian on the GameCube too**: magic `0xFADA`, version
`0x80000005`, the layout of the PS2 files. The GameCube engine swaps them while
loading: `fn_80040F7C` compares the header magic in host order and sets the flag
at `igIGBFile+0x94` only if it matches after swapping. On a little-endian host
that flag stays 0, so **no IGB field needs swapping on PC or Vita**. Swapping
them as well would corrupt them.

| Data | Byte order | On a little-endian host |
|---|---|---|
| `assets.gfc` | big, all u32 (path text excepted) | swapped by the `gfc-endian` shim (the game reads it itself) |
| `assets.gob` | frame tags and bytes only | nothing |
| `.igb` header, tables, fields, pixels, vertices, indices | little | nothing |
| `gcn/ui/introdsc.dat`, `desc.dat`, `idesc.dat` (menu scripts) | big, all u32 or float, except the names and the string pool | swapped by the `ui-stream-endian` shim |
| `.dct` (dictionaries) | big, all u32 up to the text pool | swapped by the `dct-endian` shim |
| `.dsp`, `.rcf`, `.gst` | look big (first words only, unverified) | layouts still to find |
| `.hke` | looks little (first words only, unverified) | still to check |

A big-endian reader would swap by type: header and tables u32, struct field
triplets u16, object fields by meta type. Element type is not enough for static
data: blocks typed `Char`/`UnsignedChar` also hold float vertex arrays and u16
index arrays, and `igStructMetaField` blocks need a layout per class.

Differences from what the PS2 repository documents (its text only: there were no
PS2 assets to compare):

- Textures: `igImage` format 14 (1249 images) is DXT1 in the PC layout: linear
  4x4 blocks, little-endian endpoints, first texel in the low bits. Format 34 (6
  images, all in `gcn/gfx/hud/startsignal.igb`) is DXT1 in GameCube tile order
  (8x8 texels, 2x2 blocks) with the same endpoint and index order, so it must be
  untiled. Both were checked by rendering samples. Formats 5 (RGB888, 220), 7
  (RGBA8888, 203) and 65536 (8-bit indexed, 317) are linear.
- Unverified: format 1 (56 images, 8-bit, probably alpha or intensity), and the
  nibble order and linearity of format 65537 (4-bit indexed, 89).
- Vertices are `igVertexArray1_1` everywhere: one plain array per attribute.
- The section the PS2 parser calls shader symbols holds memory pool names
  (`ImageData`, `VertexData`, `VertexArrayData`); the last word of a data ref
  indexes it, -1 for none.
- 52 images use an older `igImage` with its slots shifted by one. Read fields
  through the struct table of the file, never by fixed slot.
- Padding holds uninitialised `0xCD` bytes; do not test it for zero.

Seen running (stage 8, ARM under qemu, 2026-12-26): the swap flag stays 0, and
the 61 field values and data blocks compared with `gc_assets.py` are equal. One
small file was loaded; textures and geometry were not.

The port reads extracted files, not the image. Without an argument
`gc_assets.py` writes them to `build/assets/`, together with `assets.gfc` and
`assets.gob`, which the boot opens itself; run with
`PORT_DISC_ROOT=$PWD/build/assets`.

## Graphics

The port compiles the game's own decompiled GX library (`GX_UNITS` in
`gen_port.py`). What it would store to the write-gather pipe is appended, big
endian, to a buffer (`include/port_fifo.h`), and `src/gx_host.cpp` feeds that
stream to the VGX renderer of [galaxy-vita](#reuse-audit-p1-2026-12-26) and
delivers the draw-done and token callbacks.

VGX (Unlicense; its bundled xxHash is BSD-2) is not in this repository. Point
the build at a checkout:

```sh
cmake -S port -B build/port-arm ... -DPORT_VGX_DIR=/path/to/galaxy-vita/platform
```

Without `PORT_VGX_DIR` the stream is dropped and draws complete at once. With it,
VGX runs with its **null back end**: it decodes every command but draws nothing.
The first survey stage, `gx-fifo`, checks the
library and the stream.

To get pictures, add `-DPORT_GL=ON`: VGX then draws with OpenGL ES through EGL,
without a window (Mesa's software renderer is enough). `PORT_KHR_INCLUDE` and
`PORT_GL_LIBDIR` point at the headers and libraries when they are not installed;
for ARM, unpack Debian's armhf Mesa packages in a directory and pass that
directory to `qemu-arm -L`.

```sh
EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 GXV_FIX_LINES=1 \
PORT_DISC_ROOT=$PWD/build/assets PORT_GX_DUMP=/tmp/f PORT_GX_DUMP_EVERY=50 \
  qemu-arm -L build/armhf-root build/port-arm/crashnk_port --boot --frames 300
```

`PORT_GX_DUMP` writes a frame every `PORT_GX_DUMP_EVERY` as `<prefix>NNNNN.ppm`
(game art: keep them out of the repository). `GXV_TRACE=<frame>` prints that
frame's draws.

Palettes are swapped to big-endian when they are built (`palette-endian` shim).
Vertex colours stay host words: CMake builds a patched copy of `vgx_state.cpp`.

The engine's texture conversion leaves big-endian GX tiles for CI8, checked on the
first logo. The other formats have not been looked at.

## Hazards for the next steps

- **False `...` in a declaration**: never declare a function with `...` to force a
  register when it takes or returns a float and is not variadic. On hard-float ARM
  a variadic call passes and returns floats in integer registers, so both sides
  read garbage. The five known cases (2026-12-26) are fixed.
- **Arguments left in registers**: some Equivalent units call a function with
  fewer arguments than it uses, or forward parameters they do not declare. The
  PowerPC code works because the value is still in its register; on ARM it is
  garbage. The units on the path of stage 8 are fixed. A heuristic scan of the
  rest listed about 2,500 calls in 831 units; look there first when a value is
  garbage. Also found on that path: a private zeroed `static` in place of a
  retail data symbol, and one dereference too many in a vtable macro.

- **Bitfields**: mwcc allocates from the most significant bit, g++ on
  little-endian hosts from the least. `gen_port.py` reverses the fields of each
  word in the sources and headers it hands to the host compiler, so whole-word
  masks agree and `src/` stays untouched. Big-endian data loaded from disc still
  needs swapping at load (see Assets; the IGB files are little-endian).
- **Bytes of a word**: code that reaches one byte of a wider field by address
  sees the mirrored byte. The object reference word (+4: pool id in the top
  byte, count in the low 23 bits) is handled by the `refcount-byte` shims; other
  such accesses are not searched for.
- **64-bit values in halves**: the console passes and stores (high, low), ARM
  and x86 (low, high). Code that splits a 64-bit argument or reads one word of a
  64-bit field gets the wrong half; the `u64-halves` and `alarm-thread` shims
  fix the two on the boot path. Other splits, not checked (it matters only if the
  callee takes a 64-bit argument): `ig_80130e40`, `igMeta_800FE7FC`,
  `ig_801270b0`, `rel_1db3a0`, `rel_1bc5b4`, `rel_21ab94`, `rel_1c5340`,
  `rel_1c444c`, `rel_18356c`.
- **Virtual tables**: mwcc's slot n is at `8 + 4 * n` from the vptr, g++'s at
  `4 * n`. `gen_port.py` adds the two dummy virtuals to every class that
  introduces virtuals without `IG_MWCC_VT_HEADER()`. A class with members before
  the first virtual (mwcc puts the vptr after them, g++ at 0) gets an
  explicit pointer there from the `late-vptr` shim, and its virtuals become calls
  through it. Not handled: the mwcc flag argument of a virtual
  destructor called by `delete`. A `_ZTVx` that no unit defines is the retail
  `__vt__x` table from `gen_data.py`, labelled 8 bytes earlier.
- **Neighbouring data**: mwcc addresses data as one symbol plus an offset that
  may pass its end. `gen_data.py` and `gen_stubs.py` emit each `.data` and
  `.bss` section as one block with every label at its retail offset. This
  includes the `.bss` symbols that a unit defines: the block's copy wins
  (`--allow-multiple-definition`, stubs linked first), and `gen_stubs.py` stops
  on any other duplicate definition.
- **Hardware addresses**: some engine code reads low memory directly, which
  is unmapped on the host. The bus clock at `0x800000F8` is replaced by its
  value (162 MHz) in `gen_port.py`.
- **`this == 0` and signed wrap** are tolerated by the flags above, not by `-O2`
  without them.
- **Pointers in loaded data** stay 4 bytes on an ILP32 host: `gen_data.py`
  replaces a DOL pointer word by an expression naming the target symbol, so the
  host linker assigns the port address (a raw GameCube address would be
  wrong). REL pointers come from the REL relocation table in the same way. The
  Vita (ARMv7) is ILP32 too.
- **Static initializers**: every REL unit copies FLT_EPSILON/MAX/MIN at start-up
  (`include/rel/float_statics.h`); the port defines the three int arrays.

## Reuse audit (P1, 2026-12-26)

What this port can take from two finished Vita ports. Read in the sources only;
nothing was built or run. "Not verified" marks what the code did not settle.

| Short name | Source | Commit |
|---|---|---|
| **G** | `~/vita-dev/third_party/ref/galaxy-vita` (Super Mario Galaxy, RVL SDK) | `3e4082dc9a38` (2026-11-27, 3.0.1) |
| **W** | `~/projects/crashwoc-vita` (Wrath of Cortex, Dolphin SDK) | `ea30f879240c` (2026-12-08, 0.4.0) |

The second copy, `~/vita-dev/third_party/ext-galaxy/galaxy-vita`, is at the same
commit with the same files (`diff -rq` without `.git`); `ref/` is only a partial
clone. `ref/` was used.

**What CNK needs** (calls in the retail asm from engine, REL and CRI code into
the SDK; 286 functions; indirect calls may be missing): GX including display lists,
palettes, indirect stages, lines/points, draw-sync tokens and pixel metrics; OS
threads, semaphores, mutexes and alarms; synchronous and asynchronous DVD with
directories; asynchronous CARD; PAD plus the SI steering wheel; AX, MIX, AR/ARQ
and a DSP task; CRI ADX/Sofdec. DTK audio and THP are not used.

### Decision: feed the game's own GX library to VGX

W replaces GX **at the API**: `port/src/gx_gl.c` writes OpenGL for the calls its
game makes. G replaces the hardware **below** the library: the decompiled GX
library writes its command stream and VGX parses it (`vgx_state.h` holds the
BP/XF/CP registers). CNK has its own GX library decompiled (`src/sdk/gx`, 20
files, Matching or Equivalent), so with G's approach every GX call that only
writes the stream is covered by construction. W's file lacks 37 of the GX
calls CNK makes, and several that it has are empty.

The cost is one change of rule: today the port links nothing of `src/sdk`
(`port/src/gc_replacements.c`). `src/sdk/gx` has to compile on the host, with
its FIFO writes sent to a buffer. Outside the SDK only two places write the
FIFO: `fn_800B4F90` (`src/ig/igA_800B4F90.cpp`, skinned vertices) and
`fn_80005CCC` (`src/main/main.cpp`, the disc error screen).

### Components

Scope: **neutral** = PC, arm64 and Vita; **Vita** = Vita only. Paths under G and
W are relative to each repository. Licences are what the files say; see
"Licences" below.

| Component | Source | Licence stated | Scope | What must change for CNK | Cost |
|---|---|---|---|---|---|
| GX command stream | CNK `src/sdk/gx/*`; model: G `platform/src/gx/gx_fifo.cpp` (staging buffer, display lists) | CNK's own; G Unlicense | neutral | Host-compilable headers; `0xCC008000` and register writes redirected; the two direct writers; big-endian stream | **Medium**: the code exists, its hardware access does not port |
| VGX renderer core | G `platform/vgx/src` (134 files, ~96,000 lines) | Unlicense; xxHash BSD-2-Clause | neutral, with `__vita__` branches | `GuestHooks.resolve` for CNK addresses; drop the Galaxy/J3D paths (46 files mention them); pixel metrics | **High**: size and game-specific fast paths |
| VGX glue | G `platform/src/gx/vgx_galaxy.{h,cpp}` | Unlicense | neutral | Rewrite as a small CNK file: consume, publish, `port_vgx_notify_write` on `DCFlushRange`/`DCStoreRange` | **Medium**: interface is small, the file is full of Galaxy cases |
| VGX hosts | G `platform/vgx/host/vgx_host_egl.cpp`; `platform/vgx/src/vgx_backend_null.cpp`; `platform/vgx/vita/vgx_host_galaxy_vita.cpp` | Unlicense | EGL and null: neutral; last: Vita | PC window (EGL host is offscreen); Vita memory sizes. Not `vgx_host_vita.cpp`: it is written against Aurora | **Low** (null, EGL) / **medium** (Vita) |
| GX at API level | W `port/src/gx_gl.c`, `gx_rec.inc`, `tools/gen_gx_rec.py` | MIT | neutral | Not recommended: 4 TEV stages, 1 texcoord, 1 colour channel, no palettes, no indirect stages, no display lists | **High**: most of it would be rewritten |
| vitaGL patches | G `tools/vitagl/` (upstream `9a14d178`); W `patches/vitagl.patch` (upstream `86a0c901`) | vitaGL sources: LGPL-3.0-or-later | Vita | Take G's set: VGX was tuned on it. The two sets have different bases, do not mix them | **Low**: build scripts and host tests come with it |
| Shader pack | G `platform/vgx/vita/vgx_shader_pack.h`, `vgx_cook_pack.h`, `tools/bundle_vita_shaders.py`; W `shader-seed/`, `scripts/shader_seed.py` | Unlicense; MIT | Vita | Format and loader stay; every record must be collected again from CNK | **Low** for code; needs a playable game first |
| Audio, voices | W `port/src/port_audio.c` (AX voices, ARAM buffer, DSP-ADPCM, 48 kHz SDL output) | MIT | neutral | Remove `sssp.h`; add ARFree, ARReset, ARQPostRequest, AXSetMode, AXSetCompressor, AXRegisterAuxACallback and the four AXSetVoice* setters; compile CNK's `src/sdk/mix`, `src/sdk/ax/AXVPB.c` | **Medium**: right model, half the interface |
| Audio, output | G `vita/runtime/audio.cpp` (sceAudioOut) | Unlicense | Vita | Reference only | **Low** |
| Audio, G mixer | G `platform/src/audio/{ai_dsp,dsp_mixer}.cpp` | Unlicense | neutral | Do not use: it emulates the JAudio2 microcode, CNK uses AX | n/a |
| CRI ADX and Sofdec | none in G or W | n/a | neutral | CNK's CRI code on host threads, or a new ADX decoder; video needs a decoder or a skip | **High**: nothing to reuse |
| Input | W `port/src/port_pad.c` (SDL2 and sceCtrl) | MIT | neutral, with a Vita branch | Real `PADClamp`; "no wheel" answers for SIProbe, SIResetSteeringAsync, SIReadSteering, SIControlSteering | **Low**: same PAD API |
| Input, G | G `vita/runtime/input.cpp`, `platform/src/input/` | Unlicense | mostly Vita | Do not use: Wii pointer and tilt | n/a |
| Saves | W `port/src/port_card.c` (card on files, slot A) | MIT | neutral | Asynchronous calls with callbacks, serial number, memory size, attributes, error codes | **Low** to **medium**: W is synchronous, CNK is not |
| File access | W `port/src/port_fs.c` (index of the extracted tree); model for the API: G `platform/src/dvd/dvd.cpp` | MIT; Unlicense | neutral | Real DVD calls over W's index: entry numbers, directories, async reads on a worker, cancel, status. Both lack DVDGetTransferredSize and DVDCheckDisk | **Medium**: W stubs DVD, G expects its own cooked disc |
| OS threads and time | G `platform/src/os/{os_thread,os_alarm,os_mem}.cpp`; W `port/src/port_os.c` (clock only) | Unlicense; MIT | neutral, with Vita branches | One guest thread at a time, SDK priorities. Add semaphores and mutexes (CNK `src/sdk/os/OSSemaphore.c`, `src/sdk/sdk_8017fa90.cpp`), language, sound mode, reset callback; replace OSLinkFixed. Keep our heap | **Medium**: it matches, but is large and tied to G's memory |
| Video interface, matrices | G `platform/src/vi/vi.cpp`, `platform/src/sdk/mtx.c` | Unlicense | neutral | All 7 VI and 7 MTX calls exist; 60 Hz pacing | **Low** |
| Endian swaps | W `port/src/port_endian.c` (`port_swap_layout`) | MIT | neutral | Only for what is big-endian: `assets.gfc` and the small data files; IGB files need no swap ("Assets" above) | **Low** |
| Data generation | ours: `port/tools/gen_data.py`; W `port/tools/gen_dol_data.py`; G `tools/cook/` | MIT; Unlicense | neutral | Keep ours. W's takes field types from the DWARF of the port objects: an idea if ours meets data it cannot type. G cooks Galaxy formats | n/a |
| armhf harness | G `armhf/` (`toolchain.cmake`, `glue/{vclock,vgl_stub,vita_shim}`) | Unlicense | neutral (Linux host) | We already have the linux-arm qemu variant; take the virtual clock, the null back end and instruction counting | **Low** |
| PGO, Clang | G `tools/pgo/`, `vita/pgo/` | Unlicense; compiler-rt Apache-2.0 with LLVM exceptions | tooling neutral, profile runtime Vita | New routes and profile; G's `smg.profdata.gz` is useless here. Profiles come from qemu, no console needed | **Medium**: needs the armhf game playable |
| PGO, GCC | W `scripts/pgo_train.py`, `port/src/port_pgo.c` | MIT | Vita | Fallback only: trains on a real console | n/a |

### GX calls not covered

With VGX and `src/sdk/gx`, what is left is what the library **reads back** from
hardware:

- **GXReadPixMetric, GXClearPixMetric** (REL `fn_1_22E904`, `fn_1_22E8E4`): no
  support found in G. Needs an occlusion query, an estimate from the depth
  buffer, or a fixed answer. What the game uses the count for is not verified.
- **GXReadDrawSync**: reads a PE register. VGX reports tokens (`peToken`), so
  the host must store the last one. GXDrawDone and the draw-sync callback use
  the same hooks.
- **GXAbortFrame, GXInit**: touch the PI/CP registers; to be stubbed by hand.
- **Lines and points** (GXSetPointSize): VGX widens them only with
  `GXV_FIX_LINES=1` (`vgx_draw.cpp:4835`). Turn it on.
- **GXSetTevIndBumpST, GXInitLightAttnK, GXGetPointSize**: absent from G's
  library, present in ours. Only stream writes or state, so covered; the picture
  is not verified.

Memory the library only points at has its own byte order. VGX reads indexed
vertex arrays in either order (`vgx_state.h:118`), chosen per array, so CNK's
can stay little-endian. Textures and palettes must be big-endian GX tiles
(`platform/src/gx/tex_decode.h:28-30`; VGX's own decoder follows the same
layout): what the engine's IGB-to-GX conversion writes on a little-endian host
is not verified, and is the first thing to check with step 1.

If W's `gx_gl.c` were used instead, these 37 calls have no definition there:
GXInit, GXSetMisc, GXAbortFrame, GXSetDrawSync, GXReadDrawSync,
GXSetDrawSyncCallback, GXSetPointSize, GXGetPointSize, GXEnableTexOffsets,
GXSetDispCopySrc, GXSetDispCopyDst, GXGetYScaleFactor, GXSetDispCopyYScale,
GXSetCopyFilter, GXSetDispCopyGamma, GXInitLightAttn, GXInitLightAttnK,
GXInitLightSpot, GXInitSpecularDir, GXInitTexObjCI, GXInitTlutObj, GXLoadTlut,
GXSetIndTexCoordScale, GXSetIndTexOrder, GXSetNumIndStages, GXSetTevDirect,
GXSetTevIndBumpST, GXSetTevSwapMode, GXSetTevSwapModeTable, GXSetPixelFmt,
GXSetDstAlpha, GXSetFieldMode, GXBeginDisplayList, GXEndDisplayList,
GXCallDisplayList, GXReadPixMetric, GXClearPixMetric. Also missing:
GXSetIndTexMtx (still named `fn_80191738` here). GXLoadTexMtxImm and
GXSetTevColor exist there but do nothing.

### Batching checklist (from `PLAN.md`, P5 only if profiling shows the cost)

- [ ] Index repeated state setups instead of comparing them whole. VGX already
  skips unchanged state with dirty bits (`vgx_draw.cpp:2503-2576`): measure first.
- [ ] Reject work outside the viewport before converting it. No such test was
  found in VGX.
- [ ] Texture-dependency lookups by page. VGX already keeps a write counter per
  4 KiB page (`vgx_guestmem.cpp`, `GuestWriteGeneration`): only CNK's
  `DCFlushRange`/`DCStoreRange` calls have to report to it.

### Licences

- **G** is under the Unlicense (`LICENSE`), which by its own
  `THIRD_PARTY_NOTICES.md` does not cover its dependencies. **W**'s `port/`,
  `scripts/` and `docs/` are MIT (`README.md`). Almost no file in either repeats
  its licence, so copy the root notice next to any file taken.
- **vitaGL**: G's notice calls it GPL-3.0 in one line and LGPL-3.0-or-later in
  another. The source headers in W's checkout (`build-vitagl/src/source`) say
  LGPL, version 3 or later, and it ships `COPYING.LESSER`. It is linked statically,
  so a release must let users relink (publish the source or the objects).
- **Missing notices in G**: `THIRD_PARTY_NOTICES.md` and `CREDITS.md` say the
  Aurora and stb notices are in `platform/vgx/third_party/`; only xxHash is
  there. Find which VGX files come from Aurora and add its notice before
  publishing any VGX code.
- Some VGX comments refer to Dolphin (GPL-2.0-or-later) behaviour and tables
  (`vgx_fixes.h:43,118`, `vgx_draw.cpp:972`, `vgx_shadergen.cpp:3875`). They do
  not say code was copied; not verified either way.
- G's and W's game code, assets, LiveArea art and profiles are not to be taken.

### Recommended order

1. **GX on PC**: compile `src/sdk/gx` for the host with a FIFO buffer, feed it to
   VGX with the null back end, then EGL. First check that VGX builds without
   Galaxy: this is the largest unknown, so it goes first.
2. **OS threads, semaphores and DVD** on W's file index (loose files) and the P2
   archive reader. The engine and CRI need
   them to boot. Alongside P2 (assets).
3. **VI, MTX and PAD**, wheel answered as absent: menus become reachable.
4. **Audio**: AX voices and MIX, then ADX. Skip Sofdec videos at first.
5. **CARD** with asynchronous calls. This closes P3.
6. **armhf**: virtual clock and null back end in our qemu variant (P4); it can
   start as soon as step 1 works.
7. **Vita**: G's vitaGL set, Vita host, sceAudioOut; then collect the shader pack
   (P5).
8. **Clang PGO** from qemu routes, then the batching checklist (P6).

Steps 1 to 6 use only neutral parts, so a PC or arm64 port can stop there. Keep
the Vita files in their own directory (`port/vita/`) from the start.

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

## Verified here (2026-12-10, fifth pass)

- `PORT_ARCH=host-dev` (64-bit): configure, build, link and run work. The game
  data the linked units reference comes from the user's own
  `orig/GCNE7D/sys/main.dol` + `main.rel` (`gen_data.py`): 1,699 symbols,
  55,507 bytes, data stubs drop from 1,699 to 4 (`_ZTV*` names the symbols
  files do not place). `lbl_801FA1C8` is now the real string "igMetaObject: ".
- `--survey` after the change: stages 1-2 pass; stage 3 (engine context,
  new) traps at `fn_8001CE00`; stages 4-5 trap at `fn_80058F80` (the DOL
  0x80050000..0x80064000 worker's range) because the context is installed
  but not fully initialised; stage 6 traps at `fn_8004E1C0`; stage 7 still
  ends in a fatal signal (`lbl_1_bss_730` null).
- The retail MSL heap (`fn_80073644` = malloc) is replaced by the host libc
  in `src/msl_heap.cpp`; `free` was already the host symbol, so the pair is
  consistent.
- ILP32 pointer initialisers are checked at the object level only: a -m32
  compile of a sample `((uint32_t)(uintptr_t)(tgt + 0x20))` emits
  `R_386_32 tgt` with addend 0x20. A full `-m32` link still needs the
  multilib headers this machine lacks.

## Verified here (2026-12-10, sixth pass)

- `fn_8001CE00` (the engine context initialiser that fills `lbl_80233850`,
  `lbl_802334F8` and the other singleton slots) is an equivalent unit now
  (95.6 % fuzzy, 8 bytes longer; row in `docs/EQUIVALENT.md`).
- `lbl_80233850` is already provided by the `.bss` mechanism, not a guarded
  data stub: `nm crashnk_port` shows it as `B` (`char port_bss_540[4]
  __asm__("lbl_80233850")` in `.bss.portbss`). It reads null because the meta
  registration that writes it has not run yet, not because it is missing.
- `--survey`: stage 3 now runs the equivalent `fn_8001CE00` and blocks at
  `fn_80006E4C` (the 0x140-byte singleton allocator); stages 4-7 unchanged.

## Verified here (2026-12-10, seventh pass)

- `fn_80006E4C` is the MSL malloc entry (0x8C bytes in `symbols.txt`), not a
  0x140-byte allocator: it rounds a zero size up to 4, retries through the
  out-of-memory handler and reports when there is none. The 0x140 is the size
  `fn_8001CE00` asks for. `fn_8006F920` is the lazy heap setup (it calls
  `fn_8003DA40` when `lbl_80233B78` is null). Both resolve in
  `port/src/msl_heap.cpp` now, like the heap itself.
- `fn_8004FB34`, the constructor of that 0x140-byte object, is a matched DOL
  unit (`src/ig/igA_4fb34.cpp`): it installs the class vtable
  `lbl_801F9998`, clears one 39-word array and copies a second one from
  `lbl_801F8F00`.
- `--survey` after the change: stage 3 reaches `lbl_802334F8->v7()` and ends in
  a fatal signal. The vtable call cannot be followed on host-dev: the loaded
  `.data` keeps 4-byte GameCube addresses (gen_data relocates pointer words
  only for a 4-byte pointer build) while the 64-bit host compiler reads
  8-byte Itanium slots. On a real x86-32 build the Itanium slot layout
  coincides with mwcc's for single inheritance (slots from offset 8), so with
  the pointer words relocated the call reaches the stub of `fn_8004FC18`
  (v7); that function and the rest of the vtable are the next port work.
  Stages 4-7 are unchanged.

## Verified here (2026-12-10, eighth pass): ARMv7 ILP32

Compile only with the VitaSDK toolchain in `/home/gubabe/vitasdk`
(`arm-vita-eabi-g++` 15.2.0), no link, no deploy, no console:

```sh
V=/home/gubabe/vitasdk/bin
python3 port/tools/gen_port.py --out build/port-vita \
    --cxx $V/arm-vita-eabi-g++ --cc $V/arm-vita-eabi-gcc \
    --arch-flags="-march=armv7-a -mfpu=neon -mfloat-abi=hard" --no-x86-sse
```

- 6514 of 6521 candidate units compile (5486 twin sources, 1028
  hand-written), 89 shimmed. The 7 pending are no-arg forward-call twin
  thunks: they declare a libc function with no prototype (`extern "C" void
  memcpy();`) and call it with no arguments, which needs a policy for what
  that call should do on the host, not a header fix.
- `gen_port.py`: the x86 SSE float flags are now `X86_SSE_FLAGS`, left out
  with `--no-x86-sse`; new shims rewrite the libc size argument
  (`u32`/`unsigned long`/`igU32` -> `size_t`), `strlen`'s return type,
  the `strstr`/`strncpy` const arguments and `sdk/msl/stdarg.h` ->
  `<stdarg.h>`.
- `include/ig/ig_object.h`: `igSize` is `size_t` under `#ifdef PORT` (the
  host C++ ABI's `operator new` takes `size_t`; on ILP32 both are 4 bytes).
  The GameCube build is unchanged and both retail hashes stay OK.
- `port/src/port_runtime.c` does not compile for the Vita: it uses
  `sys/mman.h` for the guard-paged data stubs, which newlib lacks; the
  platform layer (P5) has to provide that with the SCE memory API.

## Verified here (2026-12-10, ninth pass): ARMv7 ELF link

`PORT_ARCH=vita-arm` (see "Build") with the VitaSDK toolchain
(`arm-vita-eabi-g++` 15.2.0, `/home/gubabe/vitasdk`), compile and link only,
no deploy, no console:

- 6644 units compile (5597 twin sources, 1047 hand-written), 0 pending, 99
  shimmed. The ELF links: `ELF 32-bit LSB executable, ARM, EABI5`, 560 KB
  `.text`, 66 KB `.data`, 673 KB `.bss`, entry `0x81000151`.
- `port_runtime.c` on the Vita: newlib has no `sys/mman.h`/`mprotect`, no
  `sigjmp_buf` and no `SA_SIGINFO`. The data-guard pages are therefore not
  armed (the stubs stay readable zero-filled memory, as with
  `PORT_NO_DATA_GUARD=1` on the host) and the stage unwind uses plain
  `setjmp`/`longjmp`. The host code path is unchanged.
- New `gen_port.py` shims: no-arg forward-call twin thunks (they redeclare a
  libc function without its prototype and call it with no arguments; the call
  is cast to `void(*)(void)`, keeping the register passthrough of the retail
  thunk) and tentative array definitions that mwcc accepts and C++ does not.
- `gen_stubs.py` cannot inspect host libraries in a cross build, so it reads
  the defined symbols of the target's static libraries (libc, libm,
  libstdc++, libgcc and the psp2 `lib*_stub.a`) with the target `nm`, and it
  knows the ARM call relocation types.
- Still stubbed in the linked ELF: 1728 functions (trap), 65 data objects and
  1108 `.bss` objects (zero-filled). The trap runtime and the stubs are what
  the next passes replace with decompiled units and the SCE platform layer.

## Verified here (2026-12-10, tenth pass): where each stage faults

The signal handler now prints the faulting instruction pointer (and, on
x86-64, the general registers), so a blocked stage can be symbolized with
`addr2line -e build/port-dev/crashnk_port -f -C <pc>` without a debugger.
`--survey` of the host-dev build, 2 of 7 stages passing:

| Stage | PC | Cause |
|---|---|---|
| 3 engine-context | `fn_8001CE00` (`igMeta_8001CE00.cpp:158`) | `lbl_802334F8->v7()`: the vtable slot read at +0x38 is zero. The loaded `.data` keeps mwcc's 4-byte pointer layout while the 64-bit host ABI reads 8-byte slots. |
| 4 meta-registry | `fn_80058F80` (`igA_58f80.cpp:12`) | a crash inside that DOL function (0x80050000..0x80064000, another worker's range), not a stub. |
| 5 pool-meta | `fn_80058F80` | same call as stage 4. |
| 6 memory-subsystem | `(nil)` | a call through a zero vtable slot: `fn_8004E1C0` calls `v7` on `lbl_802334F8`, the same vtable problem as stage 3. |
| 7 initIGMemPools | `fn_1_40A8` (`rel_40a8.cpp:94`) | `lbl_1_bss_730->field54`: `lbl_1_bss_730` is null because only `fn_1_8` creates the boot manager, after `fn_1_208` creates its allocator. The reported address is 0x58, not 0x54, because the 64-bit host realigns the member after the 0x54-byte pad. |

So the five blocked stages have two causes: the 64-bit host cannot follow
mwcc's 4-byte pointers and vtables (stages 3 and 6, and stage 7 through them),
and one function of another worker's range crashes (stages 4-5). Neither is
fixable without an ILP32 host toolchain; on a 32-bit build the vtable slots
line up.

New SDK/runtime replacements in `port/src/gc_replacements.c` (5 fewer stubs):
the Dolphin arena (`OSGetArenaHi`/`OSGetArenaLo`/`OSSetArenaLo`) over one host
allocation, `DCInvalidateRange` as a no-op, and `__cvt_dbl_usll` (the only
linked caller passes a float, so the port takes float, not double).

## Verified here (2026-12-10, eleventh pass): fn_1_4030 path closed

- The whole 0x139724 TU is decompiled (`src/rel/rel_139724.cpp`, one
  equivalent unit): `fn_1_139724` (strings), `fn_1_139844` (integers),
  `fn_1_139A64` (recursive decimal normalisation), `fn_1_139E64` (floats) and
  `fn_1_13A2BC` (bounded putc, matched). The formatter's algorithm was
  reproduced from the asm, including its quirks (zero pad applied before left
  justification, half-away-from-zero rounding, no exponent for `%e`/`%g`).
- `python3 port/tools/boot_stubs.py --stubs build/port-dev/stubs.txt
  --root fn_1_4030`: 281 functions reached, **0 still stubs**. The other
  roots: `fn_1_8` 305 still stubs (from 318), `fn_1_760` 274 (from 286).
- `cmake --build build/port-dev` rebuilds and links; no console was touched.

## Verified here (2026-12-11, twelfth pass): the real ILP32 build and run

The 32-bit toolchain is installed now (`gcc-multilib`, `g++-multilib`,
`libc6-dev-i386`), so the default `PORT_ARCH=x86-32` was built, linked and run
for the first time: `cmake -S port -B build/port-x86-32 && cmake --build
build/port-x86-32 -j`. The earlier "Not verified: a real `-m32` link and run"
(2026-12-09, second pass) is resolved.

- Configure: **8725 units compile, 0 pending, 214 shimmed** (6100 twin
  sources, 2625 hand-written). The 64-bit probe's 30 pending libc-declaration
  conflicts are gone on ILP32, as expected. `data.c` from the user's own
  `main.dol`/`main.rel`: 2639 symbols, 73516 bytes, 10546 relocated pointer
  words; stubs: 1774 functions, 60 data, 1313 `.bss`.
- `--survey`: **2 of 7 stages pass**, the same count as the host-dev probe but
  for different reasons: the vtable-layout blocker is gone and every remaining
  stage blocks on missing engine state (below).
- **The mwcc vtable layout was the real slot problem, not pointer width.**
  mwcc's object vptr points at the first word of the vtable (two header words,
  slot n at `8+4n`); the host Itanium ABI's vptr points past two header words.
  A view class of a mwcc vtable therefore needs two dummy virtuals first.
  `include/ig/ig_vtable.h` (`IG_MWCC_VT_HEADER`, used by `igObjectVt`,
  `igObjectVt0/2/3`) and the local singleton views in `igMeta_8001CE00.cpp`
  and `igMeta_8004E1C0.cpp` have them under `#ifdef PORT`. Before the fix the
  `fn_8001CE00` v7 call read mwcc word 7 (`fn_8004FB98`) instead of word 9
  (`fn_8004FC18`, the retail slot at `0x24`), and `fn_8004E1C0` called mwcc
  word 0 (a header word, null); after it, stage 3 runs the real
  `fn_8004FC18` and stage 6 reaches the same null-pool fault as the others
  instead of a wild call.
- **The remaining first blocker is the engine default memory pool,
  `lbl_802334E4`.** Stages 3-6 end in `fn_80058F80` (`igA_58f80.cpp:12`)
  dereferencing it while it is null. In the retail boot it must be non-null
  before `fn_8001CA00` runs, but no code linked in the port writes it: the two
  writers in the image are `fn_8001E258` (called from `fn_8001CAD8`, the
  context teardown at the end of `fn_1_8`) and `fn_8004FF48` (the pool
  initialiser, mwcc slot 0x30 of the same singleton). The initialisation that
  runs before the boot entry is not decompiled yet, so the port does not
  invent it. Stage 3 additionally hits the `fn_8004F5F8` stub.
- Stage 7 still blocks on `lbl_1_bss_730` being null (`rel_40a8.cpp:93`): the
  boot manager `fn_1_344` is created by `fn_1_8` after `fn_1_208`, and the
  stage calls `fn_1_4030` directly.
- `port/src/port_runtime.c`: a fault now prints a `backtrace()` (symbolize
  with `addr2line -e <binary> -f -C <address>`) and the i386 registers, since
  no debugger is installed here; this is what found the vtable shift.
- `fn_8004E088` (DOL 0x8004E088, retail `malloc(size + align)`) is a port
  replacement now (`gc_replacements.c`) instead of a trap stub.
- `boot_stubs.py --stubs build/port-x86-32/stubs.txt --root fn_1_8`: 4636
  functions reached, 257 still stubs (the same order of magnitude as the
  host-dev list; the list moves with every unit added).
- The GameCube build stays green after the `ig_vtable.h` and unit edits (both
  retail hashes OK; the changes are `#ifdef PORT` only).

## Verified here (2026-12-11, thirteenth pass): the pool writer is found

The twelfth pass said the default pool `lbl_802334E4` had only two writers,
`fn_8001E258` (teardown) and `fn_8004FF48`. That was incomplete: `fn_8004FF48`
is mwcc slot 0x30 of the pool singleton, and the boot-path caller of that slot
is the already-decompiled `fn_8001D3FC` (called at the end of `fn_8001CA00`).
The store that actually runs first is in `fn_8004F5F8` (mwcc slot 0x24 of the
same singleton, called from `fn_8004FC18`): it writes the pool to
`lbl_802334C0+0x20/+0x24` (`lbl_802334E0`/`E4`) before `fn_8001CE00` first
allocates through the default pool. `fn_8001D3FC`'s slot call is the second
writer.

What blocked it was the vtable shift, now fixed at the base: `igObject`
carries the two mwcc header virtuals under `#ifdef PORT` (as `ig_vtable.h`
views already did), and the standalone `Slot030`/`Slot060` views in
`igA_1d258.cpp` too. Before, `fn_8001D3FC` called `fn_8004FE5C` instead of
`fn_8004FF48`, and `igArenaMemoryPool::vf_160` called `fn_80012EB4` instead of
`fn_8001B618`.

New units: `fn_8004F5F8` (Equivalent, 35.9 %) and, matched, its helpers
`fn_8004F750` (vector head), `fn_8004F888` (push_back), `fn_8004F920`/`5C`
(pool allocate/release) and `fn_8004B1D4` (pool realloc).

`--survey` is still **2 of 7**. The next blockers on the pool path are all in
the `igArena` vtable: `fn_8001ABD0` (slot 0x13C, arena constructor, 0x270) and
`fn_8001B618` (slot 0x160, arena allocator, 0xBEC) - with the allocator a stub
the pool hands out null and the stage faults. After it, `fn_800468DC` on the
`fn_1_208` path (stage 6); stage 7 still needs `lbl_1_bss_730` from `fn_1_344`.
A host-heap stand-in for `fn_8001B618` was tried and not kept: it moves stage 6
past the null pool (to `fn_800468DC`) but leaves the arena constructor and the
pool semantics unverified.

## Verified here (2026-12-11, fourteenth pass): the arena constructor and allocator

`--survey` is still **2 of 7** stages, but the memory subsystem now runs much
deeper: stage 3 gets through the whole arena set-up and stage 6 through the
`fn_1_208` string-table path.

- `fn_8001ABD0` (igArenaMemoryPool constructor, mwcc slot 0x13C, 0x270 bytes)
  is a decompiled unit now, `src/ig/igArena_1abd0.cpp`, Equivalent at 97.4 %.
- `fn_8001B618` (slot 0x160, 0xBEC bytes) is a **port-only replacement**,
  `port/src/arena_host.cpp`: it is a plain memory allocator, so the port maps
  it to host `malloc`/`realloc`/`free` with the same
  `(pool, ptr, size, align)` interface and emulates the short arena block
  header that `igArenaMemoryPool::getMemorySize` reads. The GameCube build
  keeps the retail object (`docs/EQUIVALENT.md`, "Port-only replacements").
- The system allocator singleton `lbl_80233B78` was null: `fn_8006F920` is a
  no-op in the port, so the retail lazy set-up never pointed it at the 4-byte
  object `lbl_80233074`. It now constructs that object with its retail
  constructor `fn_8003D9A4` (a twin unit installing the vtable
  `lbl_801F6A00`) and stores it, so the arena code calls the real vtable.
- MSL stdio glue, since `__files` holds retail MSL FILEs: `fn_80074008`
  (calloc), `fn_800793F0` (vfprintf over an MSL FILE, written to the host
  stderr) and `fflush` (only host streams forwarded) are replaced in
  `port/src/gc_replacements.c`.

Bugs fixed in Equivalent units (found by crashes, checked against the retail
asm):

- `fn_8005606C` (`igMeta_8005606C.cpp`) called `fn_800589A4()` without the
  object; retail passes `self` (`r3` unchanged before the `bl`). It wrote the
  class vtable through whatever was in `r3` - a GOT entry on the port.
- The mwcc vtable header was missing under `PORT` in the view classes of
  `igArena_10760.cpp` (`vf_038`) and `igArena_12c60.cpp` (`reallocate`,
  +0x18), and in the 9 twin view templates (`src/ig/twins/*.tpl`, through
  `TWIN_MWCC_VT_HEADER` in `include/main/twins.h`): each read a slot two
  words low. `fn_8006BB68` for example called slot 0xAC instead of 0xB4.
- `fn_8004E1C0` (`igMeta_8004E1C0.cpp`, still 100 % matched) returned nothing
  while retail leaves the slot result in `r3`; `fn_1_208` passes it straight
  to `fn_8005DC80` as the pool. It now returns it, and `rel_8.cpp` passes it
  explicitly instead of relying on register leakage.
- The entry of the engine string table (`igA_8006B524.cpp`) stores its key
  text inline at +8 (`addi r31, r27, 8` in `fn_8006B980`), not a pointer: the
  old `char* key` read the first four key bytes as an address.

New equivalent units: `fn_8004B0E8` (default-pool allocate, `igA_4b0e8.cpp`),
`fn_8004679C`/`fn_8004683C`/`fn_80046898` (string-table constructor, teardown,
`igA_4679C.cpp`), and the string-pool units `igA_468dc.cpp`,
`igA_8006BBC0.cpp`, `igA_8006BE68.cpp`.

Where it stops now: stage 3 at the `fn_80046460` stub (a factory in the
0x80046460 gap), stages 4-5 at `fn_80058F80` (0x80050000..0x80064000, another
worker's range), stage 6 in `fn_8005A8B4` (`igA_5a8b4.cpp:9`, reached from the
`fn_1_208` string-field path) and stage 7 at the null `lbl_1_bss_730` as
before.

## Verified here (2026-12-12, fifteenth pass): the fn_80046460 stub and a round of dropped arguments

`--survey` is still **2 of 7** stages, but stages 3-6 now run much further:
every crash below is new (the previous pass's blockers are gone), and all of
them are real bugs in Equivalent/Matching units or in the port data layer,
checked against the retail assembly.

New Equivalent units: `fn_80046460` (`igA_46460.cpp`, meta registry entry from
the current pool), `fn_80045EC8` (`igA_45ec8.cpp`, the 16-byte buffer owner
constructor), `fn_8001F3E4` (`igA_1f3e4.cpp`, the 0x34-byte class of the same
registry shape) and `fn_8001B060` (`igMeta_8001B060.cpp`, the arena pool accept
callback that finds the pool owning a block). Rows in `docs/EQUIVALENT.md`.

Bugs fixed, by kind:

- **Dropped arguments** (mwcc kept the value in a register, so the unit
  matched; the x86-32 ABI reads garbage): `fn_80056588` -> `fn_80046340`,
  `fn_80056D64` -> `fn_80056CA8` (and `fn_1_208` now passes `obj`),
  `fn_8004B34C` -> `fn_8004E358`, three units -> `fn_8005A8B4`,
  `registerField` -> `fn_80054C0C`, `fn_80054B30`/`fn_80058D94` ->
  `fn_8004679C`.
- **Collapsed double dereference**: `igMeta_8005606C.cpp` read
  `FIELD(lbl_802329D0, ...)` on the pointer variable itself instead of
  `lbl_802329D0->_00`/`->_34`.
- **Wrong vtable slot**: the `VirtualTarget` view of `igMeta_8002153C.cpp`
  lacked the two mwcc header virtuals under `PORT`, so `dispatch` was read two
  words low (retail slot 0x80).
- **Host mangling**: the loaded retail data calls the mwcc names of members
  the host compiler mangles (Itanium ABI). `getMemorySize__17igArenaMemoryPoolCFPv`
  now forwards to `igArenaMemoryPool::getMemorySize` under `PORT`, and the
  host `igObject::operator new/delete` forward to the decompiled `__nw__`/
  `__dl__` bodies (`port/src/ig_object.cpp`).
- **Static members**: other units and the retail data use the mwcc name
  (`_Meta__13igNamedObject`). `gen_port.py` gives each declaration that name;
  without it the host links two separate variables and one stays zero.
- **Data closure**: `gen_data.py` emitted only the data objects the linked
  objects referenced by name; a pointer table whose target was referenced
  only from another data object's word left that target a guarded stub,
  which stage 4 called as a function pointer (the first bytes of
  "igThreadManager" were read as an address). The generator now walks the
  pointer targets to a closure.

Where the stages stop now: stage 3 at the `fn_80021624` stub (then a null
virtual call), stage 4 in `igObject::addRef` from `fn_80058CAC`, stage 5 in
`igMemoryPool_getMetaObject`, stage 6 in `fn_80056CA8` (`lbl_80233368` null
because stage 3 does not finish) and stage 7 at the null `lbl_1_bss_894`
(stage 6) as before.

## Verified here (2026-12-26): ARM survey after the layout fixes

`--survey` under `qemu-arm`: stages 1 and 2 of 7 pass. Stage 5 counted as a pass
until now because a second failed self-check was not noticed (`main.cpp`). But
stage 3 now runs from the engine context through the meta registry and the
thread objects to `fn_8001D3FC`, the platform start-up. The causes were all
compiler layout differences, fixed in the generators (see Hazards): section
contiguity, bitfield order, the pool id byte that overwrote the reference
count, and the view classes that read their vtable two slots low.
`src/os_host.cpp` provides the main thread and `OSInitSemaphore`.

Stage 3 stops at the `0x800000F8` read in `fn_8003C9AC`, after the stubs
`DVDInit`, `fn_8003935C`, `fn_800393BC` and `fn_8003965C`. Stages 4 and 5 then
get a null meta object (cause not checked). Stage 6 jumps to a
null function pointer reached from `fn_800566BC`; stage 7 needs stage 6.

## Verified here (2026-12-26): all seven stages pass on ARM

`crashnk_port` under `qemu-arm` passes 7 of 7 stages in the three trap modes and
hits no stub. Not run on a Vita. What was wrong:

- **Missing units**: `gen_port.py` looked for `rel/<name>` in the splits, but the
  factory's units are `auto/<name>`, so 616 decompiled files were left out. Older
  stub counts on this page are too high for that reason. Now 12,036 units
  compile, 10 do not yet, and 664 function stubs are left (1,635 before).
- **Static members** had two storages (see Hazards): the engine's semaphore was
  created with a count of 0 and stage 3 aborted.
- **One-line bitfields** (`struct { u32 tag : 8; ... } bits;` in
  `rel_179780.cpp`) were not reversed, so every number of the pool table read as
  0 and no pool was created, without any crash.
- **Boot order**: stages 6 and 7 skipped the extra heap and `fn_1_3EF4`.
- REL pointers in data, the bus clock, the semaphore calls and `DVDInit`.

At that point `DVDOpen` reported every file as missing; stage 8 came after, with
`src/dvd_host.cpp`. The engine asks for `alchemy.ini` here, which the retail disc does not have either.

## Verified here (2026-12-26): the real boot reaches the renderer

`crashnk_port --boot --survey` under `qemu-arm` stops where "Engine core
bring-up" says; the eight stages still pass, with and without the disc files.
`host-dev` was rebuilt. Not run on a Vita. What was wrong:

- **Heap**: the hand-written `OSCreateHeap` family is gone; the port now compiles
  the decompiled `src/sdk/os/OSAlloc.c` (`include/sdk/dolphin/os.h` stands in for
  the SDK header).
- **Sleep**: `src/os_host.cpp` has alarms and `OSSuspendThread` for the main
  thread; the 16 ms were passed as swapped halves (about two years).
- **Embedded fonts**: `gen_data.py` swapped the words of the little-endian `.igb`
  file at `lbl_1_rodata_1B8`, so nothing loaded and `make_node` got a null object.
- `OSGetResetButtonState` and the MSL `qsort` (`fn_8007B464`) are provided.

A crash on ARM now prints the registers and the likely callers.

## Verified here (2026-12-26): the boot reads the game's archive

`crashnk_port` under `qemu-arm` passes 9 of 9 stages, in the default and
`--survey` modes, with and without the disc files, using VGX's null back end:
nothing is drawn yet. Not run on a Vita. `--boot` stops where "Engine core
bring-up" says. What was wrong after the GX library was in:

- **Archive close** (`tu_13cbfc.cpp`): four virtual calls dropped the file handle
  that retail passes in `r4`.
- **Decompressor lookup**: the handler table is copied as words, so its type byte
  moved within the word and no handler matched (`vv-handler-type` in `gen_port.py`).
- **zlib's fixed Huffman tables** are byte/halfword records inside untyped data
  (`HUFT_WORDS` in `gen_data.py`); only small files use them.
- **Tuning tables**: `fn_1_1798B0`/`fn_1_179B38` took a value's offset from the
  wrong bits of its cell, and `rel_24224.cpp` called the first as variadic (see
  Hazards).
- **ARAM**: `gc_replacements.c` has a 16 MB host buffer; transfers finish at once.

## Run with drawing, and open problems (2026-12-26)

`port/tools/run_arm.sh` boots the ARM build under qemu and dumps frames.
`port/tools/heapcheck.c` finds heap overflows; `port/tools/padcheck.py` lists
struct fields whose 32-bit offset differs from their name or comment.

Open: a 900-frame boot still aborts with `malloc(): corrupted top size`. The
overflowed block is image memory reached from `fn_800C9C14` (mipmap generator,
`src/ig/ig_800c9acc.cpp`) on compressed format 14, where `fn_800CB130` returns
without setting the component count. Traced: a 64x64 format 14 image (4
components) gets 128 bytes per row written into a level with 64-byte rows and
512 bytes in total. Check in the retail assembly whether it reaches the filter.

The sysroot and disc files used by `run_arm.sh` are kept in the main checkout,
`build/port-data/`; in a worktree, link them as `build/armhf-root` and
`build/assets`.
