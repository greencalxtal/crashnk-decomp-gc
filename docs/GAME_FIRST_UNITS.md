# F4 — first matched game-code units (REL)

Date: 2026-12-07. All scores are **word matches against retail bytes with the
project relocation masks** (`R_PPC_REL24 → 0xFC000003`, other types →
`0xFFFF0000` on the containing instruction word), the same convention as
`scripts/mwcc_sweep.py` / `docs/TOOLCHAIN.md`. "RAW" additionally means the
unmasked bytes are equal (only `bl` fields to external symbols can differ).

## 1. What landed

**37 functions, 3 788 B of REL game code (0xECC), all word-perfect; 6 of them
are RAW byte-identical (no masked word differences at all).**

| Unit (dtk auto unit) | REL `.text` range | Object it lives in today | Functions | Status |
|---|---|---|---|---|
| evt handler group (head of `auto_00_000A25C0_text`) | `0xA25C0..0xA33CC` (0xE0C) | `build/GCNE7D/main_rel/obj/auto_00_000A25C0_text.o` | 31 `evt_*` handlers | **899/899 words** (whole region in one compile), per-function 29/29 · 29/29 · 26/26 |
| `auto_00_000A6328_text` (head) | `0xA6328..0xA6348` (0x20) | `auto_00_000A6328_text.o` | `fn_1_A6328` | **RAW 8/8, 32/32 B** |
| `auto_00_000A66A0_text` (head) | `0xA66A0..0xA66C0` (0x20) | `auto_00_000A66A0_text.o` | `fn_1_A66A0` | **RAW 8/8, 32/32 B** |
| `auto_00_000A692C_text` (head) | `0xA692C..0xA694C` (0x20) | `auto_00_000A692C_text.o` | `fn_1_A692C` | **RAW 8/8, 32/32 B** |
| `auto_00_000A6DC8_text` (head) | `0xA6DC8..0xA6DE8` (0x20) | `auto_00_000A6DC8_text.o` | `fn_1_A6DC8` | **RAW 8/8, 32/32 B** |
| `auto_00_000A8B1C_text` (head) | `0xA8B1C..0xA8B3C` (0x20) | `auto_00_000A8B1C_text.o` | `fn_1_A8B1C` | **RAW 8/8, 32/32 B** |
| `auto_00_000A9228_text` (head) | `0xA9228..0xA9248` (0x20) | `auto_00_000A9228_text.o` | `fn_1_A9228` | **RAW 8/8, 32/32 B** |

Per-function list for the 31 handlers (all `29/29` unless noted):

`evt_spinout 0xA25C0 0x74 · evt_boost 0xA2634 · evt_burned 0xA26A8 ·
evt_falling 0xA271C · evt_togglezone 0xA2790 · evt_enablezone 0xA2804 ·
evt_disablezone 0xA2878 · evt_lifted 0xA28EC · evt_pushed 0xA2960 ·
evt_squashed 0xA29D4 · evt_externalanim 0xA2A48 · evt_kartdisable 0xA2ABC ·
evt_jump 0xA2B30 · evt_shocked 0xA2BA4 · evt_enabletimercontrol 0xA2C18 ·
evt_disabletimercontrol 0xA2C8C · evt_knockoutcrate 0xA2D00 ·
evt_hitwallharsh 0xA2D74 · evt_collisiondisable 0xA2DE8 ·
evt_delayedaction 0xA2E5C 0x7C · evt_resettimer 0xA2ED8 ·
evt_smashnearbycrates 0xA2F4C · evt_enableblaster 0xA2FC0 0x78 ·
evt_disableblaster 0xA3038 0x78 · evt_recollide 0xA30B0 0x7C ·
evt_conditionalrandom 0xA312C · evt_conditionalsandworm 0xA31A0 ·
evt_sound 0xA3214 · evt_static 0xA3288 · evt_animated 0xA32FC 0x68 (26/26) ·
evt_sfx 0xA3364 0x68 (26/26)`

## 2. The two source files

* `src/rel/evt_handlers_a.cpp` — 31 handlers, in retail address order, one
  compiled object reproduces the whole `0xA25C0..0xA33CC` region (899/899).
* `src/rel/evt_apply_setters.cpp` — the six 0x20 B setter twins. They belong
  to six *different* auto units (heads listed above); the file compiles them
  together for review, the coordinator may split per unit at integration.

Proposed layout: `src/rel/<unit-name>.cpp` per future REL C unit, mirroring
`src/runtime/` for the DOL. C++ (`.cpp`) is required — see §4.

## 3. Exact splits.txt blocks

`splits.txt` currently has no REL entries (every REL byte is owned by dtk's
`auto_XX` units). To adopt these, replace the auto ownership of the listed
ranges with (REL addresses are REL-module `.text` offsets, same space as
`symbols_rel.txt`; `.text` alignment 16 in the Sections block, all ranges are
16-aligned):

```
rel/evt_handlers_a.cpp:
	.text       start:0x000A25C0 end:0x000A33CC

rel/evt_apply_setters_a.cpp:   # fn_1_A6328 (+ remainder of its auto unit stays auto)
	.text       start:0x000A6328 end:0x000A6348

rel/evt_apply_setters_b.cpp:   # fn_1_A66A0
	.text       start:0x000A66A0 end:0x000A66C0

rel/evt_apply_setters_c.cpp:   # fn_1_A692C
	.text       start:0x000A692C end:0x000A694C

rel/evt_apply_setters_d.cpp:   # fn_1_A6DC8
	.text       start:0x000A6DC8 end:0x000A6DE8

rel/evt_apply_setters_e.cpp:   # fn_1_A8B1C
	.text       start:0x000A8B1C end:0x000A8B3C

rel/evt_apply_setters_f.cpp:   # fn_1_A9228
	.text       start:0x000A9228 end:0x000A9248
```

Notes:
* The 31-handler unit is **smaller than** the auto unit
  `auto_00_000A25C0_text` (0xA25C0..0xA3DFC): `fn_1_A33CC` (0xA33CC) and the
  functions after it are *not* covered and must stay in a separate unit until
  they are reconstructed. If dtk refuses a split boundary mid-auto-unit, keep
  the auto unit and put the C file in front of the asm tail.
* The six setters are the *first* functions of their auto units, so the split
  is a clean head-cut; the remaining bytes of those units stay `auto_*`.
* **Data ownership: none.** Both files are `.text`-only: no `.data`, `.bss`,
  `.sdata` or `.sdata2` bytes are referenced by address (the only `.data`
  symbols are `lbl_1_data_104C4`/`10510`/`10560`/`10588`/`105D8`/`10798`/
  `10830`, already named in `symbols_rel.txt`, accessed via `lis/addi`).
  The COMMON-BSS pitfall from docs/REFERENCES.md therefore does **not**
  apply to these two files. The only extra section is `.mwcats.text`
  (see §4), not a `.data`/`.bss` section.

## 4. Compiler + flags (one correction to the F2/F5 flag record)

Verified flags for these units (all 37 functions byte-match only with this
set):

```
-O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
-fp_contract on -str reuse -enum int -proc gekko -nodefaults
-align powerpc -sdata 0 -sdata2 0 -lang c++
```

configure.py entry (proposed; `cflags_rel` is already defined there):

```python
{
    "lib": "rel",
    "mw_version": "GC/2.7",
    "cflags": [*cflags_rel, "-lang c++"],   # see below: -O4 without ",p"
    "objects": [
        Object(Matching, "rel/evt_handlers_a.cpp"),
        Object(Matching, "rel/evt_apply_setters.cpp"),
    ],
},
```

(with the setter file split per unit if the unit split above is adopted)

**Correction: the game code is compiled `-O4` WITHOUT the `,p` suffix, and it
is C++.**

* `,p` makes mwcc inline the r28-r31 saves/restores into the prologue.
  Retail REL code calls the `_savegpr_28`/`_restgpr_28` helpers instead
  (33 `_savegpr_28` calls in this one object; 402/402 `_savegpr`/`_restgpr`
  calls in the DOL `.text`). Plain `-O4` emits the helper-call prologue.
* The rounds-4/5 `-O4,p` conclusion is not contradicted: none of the seeds
  used callee-saved registers. Re-checked this round: plain `-O4` scores
  **identically** on `fn_800A70F4_mscale` (40/40), `fn_800B3AE8_hoist`
  (38/38), `fn_8008AB80` (16/16) and `fn_801A60C0_stackfwd`. `-O4,p` remains
  wrong for anything touching r28+.
* C++ is required for the shape-A handlers: the first call is a *virtual*
  call and retail emits the canonical two-load r12 chain
  (`lwz r12,0(r3); lwz r12,0x1C(r12); mtctr r12; bctrl`). No C source shape
  and no compiler version 1.3.2–2.7 produces that chain from C; the C++
  member call does, on the first try.
* Every mwcc C++ object carries a `.mwcats.text` section (8 B per function,
  `ADDR32` pointer to the function — CW's per-function metadata table).
  Retail REL/`.o` splits have no such section; mwld is expected to drop it
  at link time. **Integration must verify the REL still links byte-exact**
  (dtk split-objects do not contain it; if mwld keeps it, the ldscript must
  `/DISCARD/` it before `.text`, like the existing pad-section trick).

## 5. Reconstruction notes (for the next units)

* Shape A handler (28×): `s32 evt_X(EvtObject* e, s32 x, s32 a, s32 b, s32 c)`
  → `ret = e->doEvent(ID); if (ret) ret = apply(ret, e, a, b, c);` —
  `doEvent` = vtable entry 7 (offset +0x1C); CodeWarrior puts two (implicit)
  destructor slots at indices 0–1, so five declared virtuals place it right.
  `evt_static` is the 4-arg variant `(e, x, a, b)` and forwards `x`;
  `evt_delayedaction`/`evt_recollide` forward `x` too (5 live values →
  `_savegpr_27`); the blaster pair appends `s32 {1,0}`.
* Shape B (2×): first call is the DOL import `fn_80006E4C(ID, a, b, c)` —
  r4–r6 pass through untouched, which is why the handler saves `e,a,b,c`
  *before* the call.
* Setter twins: two stores to `*p` (the second overwrites the first — real
  redundant source), then `arg` at `+4`. The `u64` no-op mask on `arg`
  (`(s32)((u64)arg & 0xFFFFFFFFFFFFFFFFu)`) is required: it is what makes
  mwcc fuse the first `lis+addi` into `addi r6,r6; stw r6` instead of
  `addi r0,r6; stw r0`. A 32-bit cast/mask does *not* work — it must go
  through the 64-bit pipeline. Documented as a codegen idiom for the many
  similar `lis/addi` twins elsewhere in the REL.
* The generator/verifier used for the 31 handlers is `build/f2/gen_evt.py`
  (scratch); per-function objects under `build/f2/evt_gen/`. Extend it to
  other handler tables before promoting it to `tools/`.

## 6. Symbol work established by this round

* **No new function names** — the 37 functions were already named
  (`evt_*`, `fn_1_*`). The `EvtObject`/`EvtData` stub types and `doEvent`
  are local inventions documented in the sources; rename after F5 evidence.
* One dtk size annotation is wrong: `symbols_rel.txt` says
  `evt_externalanim size:0x68`, but the function is 0x74 B
  (`evt_kartdisable` starts at `0xA2A48+0x74`). Correction line for
  `symbols_rel.txt` (dtk format):

  ```
  evt_externalanim = .text:0x000A2A48; // type:function size:0x74
  ```

  (apply by editing `symbols_rel.txt` before the next `dtk dol split`, or
  via the split-analysis config — dtk write-back will keep it.)
* Verified imports used by these functions (already named where they exist):
  `_savegpr_28`, `_restgpr_28`, `_savegpr_27`, `_restgpr_27` (DOL runtime),
  `fn_80006E4C` (DOL, unnamed — candidate to name in a later round),
  `fn_1_*` (REL, unnamed except `fn_1_A66A0`/`fn_1_A692C`).

## 7. Pipeline friction points found (for scale)

1. **`scripts/mwcc_sweep.py` is DOL-only.** A REL twin is needed (this round
   used scratch `build/f2/rel_sweep.py`: reads `main.rel` at `0xFC + addr`,
   masks per-section so `.rela.mwcats.text` collisions cannot corrupt `.text`
   masks). Should be promoted to `scripts/` and taught the REL object path.
2. **`tools/perm_setup.py` is DOL-only** — extended this round with `--rel`
   (extracts from `main.rel`, symbols default to `symbols_rel.txt`).
   Known REL quirk: the raw REL `.text` bytes of *import* calls (`_savegpr_*`,
   DOL functions) hold a stale absolute displacement, so the PC-relative
   decode lands on a wrong internal address; those words are masked anyway,
   but symbol resolution for them is cosmetic-only. Real import names would
   need the REL relocation table (not yet parsed).
3. **`tools/perm_rank.py` had no `--rel`** — added this round.
4. **The decomp-permuter cannot parse `extern "C"` or `struct X*`-free C++**
   (its parser is C-only). Workaround in use (works, should be documented in
   the repo docs): `base.c` in strict C syntax, `compile.sh` copies the
   candidate to a `.cpp` file and adds `-lang c++`.
5. **`toml` is missing for the permuter** (`pip3 install --user
   --break-system-packages toml`). Worth noting in docs/TOOLCHAIN.md.
6. **`-O4,p` vs `-O4`** cost a few hours: `mwcc_sweep.py`'s DEFAULT_FLAGS
   still carries `-O4,p`; after the coordinator switches the project flags,
   the seeds' recorded scores should be re-run once with plain `-O4` (all
   verified equal this round).
7. **`.mwcats.text`** (see §4) will appear in every C++ unit; needs one
   integration test (single-unit ninja + REL link) before mass C++ adoption.
8. `splits.generated.txt` only lists DOL C units; REL auto units are
   invisible to it. A `tools/` helper to map `REL addr → auto unit object`
   would speed up unit-boundary work (used ad-hoc this round).

## 8. Per-TU static initializers (REL), closed in round 5

Round 4 found that a 0x30-byte function copying three DOL floats into a
12-byte `.bss` slot ends most game TUs and is registered in `.ctors`
(585 of the REL's 604 `.ctors` entries). Round 5 identified it:

- The DOL floats are MSL's `__float_min` (0x80297380, FLT_MIN),
  `__float_max` (0x80297384, FLT_MAX) and `__float_epsilon` (0x80297388,
  FLT_EPSILON; dtk had misread it as a 2-byte string). MSL's `<float.h>`
  spells FLT_* as loads through these int arrays, so an initializer that uses
  them is dynamic. `symbols.txt` now carries the three names.
- A header included by most game TUs defines **three separate file-static
  floats** = FLT_EPSILON, FLT_MAX, FLT_MIN (`include/rel/float_statics.h`,
  names are placeholders). mwcc pools them as `...bss.0` (12 bytes,
  8-aligned `.bss`) and emits `__sinit_<file>_cpp` after the TU's last
  function plus one `.ctors` word. A struct or array of three floats, with or
  without a constructor, does **not** match: mwcc then fuses the base into an
  `stfsu`. No compiler version or flag reproduces the retail shape from
  those forms.
- The 8-byte alignment explains the slot spacing seen across the REL
  (multiples of 8, minimum 16). Between slots there are often 0x380..0x3D0
  bytes of `.bss` that **nothing references** (other zero-initialized header
  statics); they stay in auto units, since only the 12-byte slot needs a carve.

Adopting a TU that includes the header:

1. `#include "rel/float_statics.h"` at the top of the source (REL cflags carry
   `-Iinclude`).
2. `splits_rel.txt`: extend `.text` over the initializer, add the `.ctors`
   word (dtk names it `auto_fn_1_<addr>_text`) and the 12-byte `.bss` slot.
3. `symbols_rel.txt`: rename `fn_1_<addr>` to `__sinit_<file>_cpp`
   (`scope:local`), and split the dtk `.bss` symbol into
   `sFloatEpsilon/sFloatMax/sFloatMin` (`scope:local`, duplicates across TUs
   are fine) plus a `lbl_1_bss_<addr+0xC>` remainder.
4. `symbols_rel.txt` is not a ninja dependency of the split step
   (`tools/filter_rel_symbols.py` removes it from the depfile): after editing
   it, `touch config/GCNE7D/splits_rel.txt` or the dtk target objects keep
   the old symbols.

Done: `rel_a33cc.cpp` (owns 0xA3DFC, `.ctors` 0x274, `.bss` 0x23F48) and
`rel_a451c.cpp` (0xA4870, `.ctors` 0x27C, `.bss` 0x24338); the
`rel_a3dfc.cpp` stand-in is gone. `rel_a3e2c.cpp` (0xA44EC, `.ctors` 0x278,
`.rodata` 0x14D60, `.bss` 0x24318) is adopted too.

`evt_handlers_a.cpp` (0xA25C0..0xA33CC) has no initializer of its own, so
either that TU does not include the header or it and `rel_a33cc.cpp` were
one TU in the original; matching is unaffected.

**Code after the initializer (found while carving the whole REL).** Template
instantiations can follow `__sinit` in the same TU: in the Havok parsers the
first functions after an initializer use the previous TU's class-name string.
`tools/carve_rel.py` moves those back; other units may still start with a few
functions of the TU before. Check the first functions of a unit when adopting.
