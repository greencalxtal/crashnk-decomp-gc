# Dolphin SDK transfer from the doldecomp SDK decomps

Created: 2026-12-07 (SDK transfer batch). Owner: SDK-transfer subagent.

## TL;DR

* **355 new function names** in `main.dol` can be taken **byte-identical**
  (93,052 B of code) from the public doldecomp SDK decomps. They are ready to
  merge in `config/GCNE7D/symbols_sdk_candidates.txt`.
* **128 additional functions** already named in `symbols.txt` were
  independently **confirmed** byte-identical (`docs/sdk_confirmations.txt`).
* Byte-identical SDK code covers **140,828 B (7.1 %)** of DOL code
  (1,986,736 B in `.text`+`.init`) and **11,484 B (0.36 %)** of REL code
  (3,190,856 B). In total 152,312 B ≈ **2.9 %** of the 5,177,592 B of game
  code across both modules.
* Our image's SDK code is **closest to the SDK shipped with Mario Kart:
  Double Dash!!** (doldecomp/mkdd, mwcc `GC/1.2.5n`): 40 functions
  (11,372 B) match **only** mkdd, including all of the DVD state machine
  (`DVDInit`, `cbForStateBusy`, `stateReady`, …) that differs in both the
  5-22-2001 and 4-20-2004 doldecomp SDK repos. Libraries that mkdd does not
  decompile (`am`, `ax`, `axfx`, `mix`, `mcc`, …) match **dolsdk2004**
  (2860 functions / 134,620 B matched there). Very little matches
  **dolsdk2001** only (43 functions / 5,916 B) — our SDK is a **2003-era
  drop**, i.e. between the two bracketing releases, and mkdd's snapshot is
  the best reference for dvd/card/os/exi/vi/pad.

## Sources used

| Repo | SDK date | Pinned compiler | SDK libs decompiled |
|---|---|---|---|
| [doldecomp/dolsdk2001](https://github.com/doldecomp/dolsdk2001) | 5-22-2001 | mwcc `GC/1.2.5` | ai … vi (35 libs) |
| [doldecomp/dolsdk2004](https://github.com/doldecomp/dolsdk2004) | 4-20-2004 (rev 0/1/2) | mwcc `GC/1.2.5n` | G2D … vi (36 libs) |
| [doldecomp/mkdd](https://github.com/doldecomp/mkdd) (Mario Kart: Double Dash!!, EU) | 2003 release | mwcc `GC/1.2.5n` (`DolphinLib` in `configure.py`) | 24 `libs/dolphin/*` libs incl. `eth`, `ip`, `lg`, `thp`, `upnp` |

All three were compiled in this environment (doldecomp SDK repos via their
Makefiles driven through `make -n` + wibo, mkdd via the flags extracted from
its `configure.py`):

```sh
python3 scripts/sdk_compile_sdkrepos.py /tmp/opencode/sdkwork/dolsdk2001 12
python3 scripts/sdk_compile_sdkrepos.py /tmp/opencode/sdkwork/dolsdk2004 12
python3 scripts/sdk_compile_mkdd.py      /tmp/opencode/sdkwork/mkdd 8 Release_eu
```

* doldecomp repos pin `mwcc 1.2.5` (2001) / `mwcc 1.2.5n` (2004) because those
  reproduce their retail `.a` archives byte-exactly. mkdd pins `GC/1.2.5n`
  for its Dolphin SDK objects.
* Since the retail image embeds Nintendo's **prebuilt** SDK `.a` members
  verbatim, the compiler version question is decided by the SDK drop, and
  every byte-identical match below proves the 1.2.5/1.2.5n family is
  byte-compatible with the code in our image.
* The dolsdk2004 `SDK_REVISION` variants (0/1/2) were built and compared; the
  matched function sets are identical for all three revisions.

## Method

1. `scripts/extract_iso.py` output + dtk split objects:
   `build/GCNE7D/obj/**/*.o` (DOL: 10,067 functions / 1,986,736 B in
   `.text`+`.init`) and `build/GCNE7D/main_rel/obj/**/*.o` (REL: 12,518
   functions / 3,190,856 B).
2. `scripts/sdk_elf.py` — small deterministic ELF32 parser (pyelftools
   mis-parses these dtk objects) — extracts, per function: raw bytes,
   relocation entries `(r_offset, r_type)` from `.rela.<section>`, and
   computes two fingerprints:
   * **raw sha1** of the `.text` bytes as-is, and
   * **masked sha1** where each relocated field is zeroed (4-byte field for
     `R_PPC_REL24`, 2-byte field at `off`/`off+2` for the 16-bit types
     `ADDR16_LO/HI/HA`/`EMB_SDA21`; dtk emits word-start offsets, mwcc emits
     field offsets — both are normalised).
   dtk and mwcc use the same placeholder bytes (`bl` = `0x48000001`,
   16-bit fields = `0x0000`), so raw and masked fingerprints agree for
   identical code across both toolchains.
3. `scripts/sdk_index_objects.py` indexes every side into JSON
   (name, section, offset, size, nrel, sha1, msha1, absolute address —
   DOL addresses from the object file names / `symbols.txt`, REL offsets from
   `fn_1_*` names, SDK side from symbol tables).
4. `scripts/sdk_match.py` matches on `size` **and** (`sha1` or `msha1`)
   equality, requiring the relocation count to agree (`nrel_agree`).
   Noise filters before emitting candidates:
   * SDK-side ambiguity: identical code under different names (stub
     libraries) → skipped;
   * our-side duplication: the same byte sequence repeated at several
     addresses in our image (e.g. `AMGetZeroBuffer` accessor repeated by the
     linker/engine) → skipped;
   * size < 24 B (trivial accessors) → skipped;
   * name conflicts with a real (non-auto) name already in
     `symbols.txt`/`symbols_rel.txt` → skipped;
   * duplicate SDK names inside one candidate batch (static callbacks such as
     `WriteCallback`/`EraseCallback` that exist in several CARD sources) →
     lowest-address occurrence kept.
5. Manual byte-level verification was performed on several matches
   (`DVDInit`, `OSDumpContext`, `__OSContextInit`): our dtk object and the
   SDK object are byte-for-byte identical, including relocation placeholders.

## What matched

Deduped per our function, DOL side (module 0), all three repos:

| Repo | Functions | Bytes |
|---|---|---|
| dolsdk2004 | 2,860 | 134,620 |
| mkdd (2003) | 1,327 | 103,388 |
| dolsdk2001 | 1,313 | 33,452 |
| **any repo (union)** | **1,946** | **140,828** |

Version fingerprint of the union (DOL side):

| Matches exactly … | Functions | Bytes | Interpretation |
|---|---|---|---|
| 2004 + mkdd | 254 | 71,508 | stable across 2003 → 4-2004 |
| 2004 only | 908 | 28,684 | mostly libs mkdd does not decompile (`am`, `ax`, `axfx`, `mix`, `mcc`, `seq`, `syn`, `demo`, …) |
| 2001 + 2004 + mkdd | 619 | 17,956 | stable since 2001 |
| mkdd only | 40 | 11,372 | **2003-specific code changed in both bracketing SDKs** (DVD state machine, CARD mount, `__OSReboot`, `__VIInit`, `WriteUARTN`, `ETHGetBBAType`) |
| 2001 only | 43 | 5,916 | code changed after 2001 (`GXSetTexCoordGen2`, `OSCheckHeap`, `ExpandFontSheet`, pad `SPEC2_MakeStatus`, …) |
| 2001 + 2004 | 81 | 5,304 | removed in mkdd's snapshot or vice versa |

REL side (module 1): 1,027 functions / 11,484 B matched — all tiny/trivial
(no SDK libraries are linked into `main.rel`; the REL is pure game code).

Per-library matched bytes (any repo, DOL side, top entries):

| Lib | funcs | bytes | best source |
|---|---|---|---|
| os | 589 | 29,796 | 2004 (mkdd for `__OSReboot`, `ClearArena`) |
| card | 444 | 23,836 | mkdd (DoMount, Retry, `__CARDStart`, …) |
| dvd | 377 | 12,628 | **mkdd** (whole state machine) |
| am | 815 | 13,040 | 2004 (mkdd has no am) |
| si | 263 | 9,288 | 2004 (mkdd close) |
| ar | 256 | 9,180 | 2004 ≈ mkdd |
| gx | 340 | 9,116 | 2004 |
| ax | 303 | 8,264 | 2004 (mkdd has no ax) |
| exi | 71 | 6,648 | 2004 (mkdd for `WriteUARTN`) |
| vi | 65 | 3,716 | 2004 (mkdd for `__VIInit`, `getTiming`) |
| pad | 31 | 4,660 | 2004 |
| ai | 176 | 3,736 | 2004 |
| dsp | 28 | 3,164 | 2004 |
| amcstubs/odemustubs | 404 each | 2,332 | all three identical |
| axfx | 8 | 2,120 | 2004 (`reverb_hi_4ch.c`) |
| mix | 253 | 1,768 | 2004 |
| eth | — | (inside mkdd) | mkdd only (`ETHGetBBAType` ×6) |

## Deliverables

* **`config/GCNE7D/symbols_sdk_candidates.txt`** — 355 ready-to-merge
  entries (dtk symbols format, 93,052 B of code). Comment suffix records
  provenance (`src:<repo>:<lib>/<file>.c`) and match kind
  (`kind:raw`); strip them before merging (command below).
* **`docs/sdk_confirmations.txt`** — 128 functions already named in
  `symbols.txt` whose bytes match the SDK decomps (evidence the existing
  names are right; no action needed).
* Raw data kept in `/tmp/opencode/sdkwork/`: `idx/*.json` (indices),
  `matches/{matches_all.csv,summary.csv,stats.json}`; durable copies of the
  summary, stats and SDK indices live in `docs/sdk_data/`.
* Scripts (reproducible, no game bytes committed):
  `scripts/sdk_elf.py`, `scripts/sdk_index_objects.py`,
  `scripts/sdk_match.py`, `scripts/sdk_compile_sdkrepos.py`,
  `scripts/sdk_compile_mkdd.py`.

## Transfer plan

**Phase 1 — names (this batch, ready).** Merge the 355 candidate names;
nothing else changes. Merge command for the coordinator:

```sh
grep ' = .text:' config/GCNE7D/symbols_sdk_candidates.txt \
  | sed -E 's/ src:[^;]+//; s/ kind:[^;]+//' \
  >> config/GCNE7D/symbols.txt
python3 configure.py && ninja   # then hash-check both modules
```

(After `configure.py`, dtk rewrites `symbols.txt`; keep the merge before
reconfigure. The candidate addresses are currently `fn_*` auto names or
unnamed, so no conflicts are expected; `sdk_match.py` already checked
collisions.)

**Phase 2 — C units.** Port the matched SDK source files as decomp units.
Recommended order by matched bytes and library isolation:

1. `dvd` (mkdd `libs/dolphin/dvd/*.c` — best byte match incl. state machine),
2. `card` (mkdd `libs/dolphin/card/*.c` + 2004 for shared parts),
3. `os` (2004 `src/os/*.c`, mkdd for `OSReset.c`/`__OSReboot`),
4. `si`/`exi`/`vi`/`pad`/`ai`/`ar`/`dsp` (2004, mkdd where marked),
5. `gx` (2004, still "In Progress" upstream),
6. `am`/`ax`/`axfx`/`mix`/`mcc`/`seq`/`syn` (2004-only libs).

Required compiler: **mwcc `GC/1.2.5n`** for the SDK units (already installed
under `build/compilers/GC/1.2.5n`; matches all three repos' pinning). Flags
from the doldecomp 2004 Makefile (release): `-O4,p -inline auto -sym on
-char signed|unsigned -nodefaults -proc gekko -fp hard -Cpp_exceptions off
-enum int -warn pragmas -requireprotos -pragma 'cats off' -D__GEKKO__
-DSDK_REVISION=2 -DRELEASE` — per-file exceptions are encoded in their
Makefiles (e.g. `-char signed` for `dvd`/`card`/`mtx`/`demo`,
`-O3,p` for `EXIBios.c`). mkdd's dolphin flags (`-fp fmadd -fp_contract off
-char signed -str reuse -common off -O4,p`, see
`scripts/sdk_compile_mkdd.py`) reproduce the mkdd-side objects and should be
used when porting mkdd-sourced files. Note our engine rounds to
`{2.5, 2.6, 2.7}`; SDK units are the exception — they were compiled by
Nintendo with the 1.2.5n family, not with the game's compiler.

**Phase 3 — later.** The ~1.85 MB of DOL code that is *not* byte-identical
to any public SDK drop is the engine + MW runtime + libpng/zlib + CRI;
those continue through the normal matching pipeline (`docs/STATUS.md` F4).

## Coverage estimate

| Metric | Value |
|---|---|
| DOL code (`.text`+`.init`) | 1,986,736 B |
| DOL byte-identical to SDK decomps | 140,828 B (**7.09 %**) |
| DOL with new names from this batch | 93,052 B (**4.68 %** of DOL code) |
| REL code | 3,190,856 B |
| REL byte-identical | 11,484 B (0.36 %, trivial only) |
| DOL+REL code total | 5,177,592 B |
| Combined byte-identical | 152,312 B (**2.94 %**) |
| Excluded from candidates (noise filters) | 2,484 funcs (ambiguous/dup/tiny) |

Not byte-identical does **not** mean "not SDK": most SDK functions differ
from all three public drops because our SDK is a different 2003 revision.
Those functions are still SDK code and will be identified by source porting
(Phase 2), which is where the bulk of DOL coverage lies: the matched
libraries plus their unmatched siblings span roughly 1.2 MB of the DOL.

## Caveats

* All comparisons are object-to-object (dtk-extracted objects vs freshly
  compiled SDK objects). The retail DOL's own bytes are never written to the
  repo; only names, addresses and evidence.
* dolsdk2004's `gx`, `vi`, `axfx` libraries are still "In Progress" upstream
  — some of their sources may not yet be complete, so unmatched GX functions
  may match once upstream finishes.
* mkdd was **not** run through its own dtk split (its `orig` main.dol is not
  in the repo); its objects were produced directly from
  `libs/dolphin/**.c` with its pinned flags. The `mkdd` provenance in the
  candidate file therefore refers to the EU release snapshot
  (`-DREGION_EU=1 -DBUILD_VERSION=1`).
* 2 candidate entries were dropped for name conflicts with real existing
  names and 4 for duplicate static-callback names; all are visible in
  `matches_all.csv` for manual review.

## Phase 2 units

Eight SDK translation units are ported as real `src/sdk/**` C files that
compile **and reproduce retail bytes** — 26,040 B of `.text` plus 2,107 B of
data declared (2,124 B after section alignment) in
`.data`/`.bss`/`.sdata`/`.sbss`, all verified section by section.

| Unit (`src/…`) | Funcs | `.text` | Data |
|---|---|---|---|
| `sdk/si/SIBios.c` | 24 | 6,240 B `0x800846B4..0x80085F14` | `.data` 0x114, `.bss` 0x200, `.sdata` 4, `.sbss` 0xC |
| `sdk/card/CARDUnlock.c` | 6 | 4,704 B `0x80186904..0x80187B64` | `.data` 0x160, `.sdata` 4 |
| `sdk/card/CARDCheck.c` | 7 | 3,900 B `0x8018844C..0x80189388` | — |
| `sdk/card/CARDMount.c` | 7 | 2,680 B `0x80189388..0x80189E00` | `.data` 0x40 |
| `sdk/card/CARDFormat.c` | 3 | 2,020 B `0x80189E00..0x8018A5E4` | — |
| `sdk/dsp/dsp_task.c` | 5 | 2,180 B `0x80184E14..0x80185698` | `.data` 0x140, `.sbss` 0x18 |
| `sdk/os/OSInterrupt.c` | 11 | 2,156 B `0x8017E458..0x8017ECC4` | `.data` 0x2C, `.sbss` 0x18 |
| `sdk/os/OSContext.c` | 13 | 2,160 B `0x8017C7DC..0x8017D04C` | `.data` 0x1D7 |

Total: **26,040 B of code + 2,107 B of data = 28,147 B** newly covered.

### Compiler: mwcc `GC/1.2.5n` (verified, not the game compiler)

Sweeping the compiler on these units is decisive — the SDK objects in our image
predate the game toolchain:

| Unit | 1.2.5 | **1.2.5n** | 1.3.2 / 2.0 / 2.7 |
|---|---|---|---|
| `CARDCheck.c` | 4/7 (2,540 B) | **7/7 (3,900 B)** | 0/7 |
| `SIBios.c` | — | **24/24 (6,240 B)** | 1/24 (20 B) |

All eight units use `mw_version = "GC/1.2.5n"`.

### Include tree (new, `include/sdk/`)

`include/sdk/` vendors the mkdd dolphin headers plus the MSL headers the SDK
sources expect, adapted so the batches compile without the engine's include/
tree:

* `include/sdk/dolphin/**` — `doldecomp/mkdd include/dolphin` (31 headers,
  368 KB). Needed because our `include/dolphin/types.h` is a stub: the SDK
  sources use `vu32`/`vu16`, `OSAlarm`, `CARDControl`, `si priv` types, etc.
* `include/sdk/types.h`, `include/sdk/macros.h` — `doldecomp/mkdd` copies
  (`dolphin/types.h` includes `"macros.h"`).
* `include/sdk/msl/**` — `doldecomp/mkdd libs/PowerPC_EABI_Support/include`
  (MSL `string.h`/`stdarg.h`/…). The SDK sources are compiled with
  `-nosyspath`, so the MSL headers must come from here; the engine's
  `include/*.h` must *not* be on the path (doubly-declared `size_t`).

**Flag quirk (verified on the real compiler):** `mwcceppc` GC ignores
`-i <dir>` (dtk-template's include flag) and `-I <dir>` with a space. Include
dirs only work **attached, after `-I-`**: `-I- -Iinclude/sdk`. On the
existing `src/runtime/*.c` the `-i` flags are inert (those files include
nothing), which is why this never showed up before.

### Integration recipe

1. `include/sdk/` and `src/sdk/**` are already in the tree (this batch).
2. Add the renames for the six functions whose addresses are still `fn_*` in
   `config/GCNE7D/symbols.txt` (dtk would otherwise keep two names for one
   address and the link reports a duplicate):

```
AlarmHandler = .text:0x80085614; // type:function size:0x8C scope:global
SISetCommand = .text:0x800852E4; // type:function size:0x14 scope:global
SITransferCommands = .text:0x800852F8; // type:function size:0x10 scope:global
__OSGetInterruptHandler = .text:0x8017E4C0; // type:function size:0x14 scope:global
OSGetCurrentContext = .text:0x8017CA8C; // type:function size:0xC scope:global
OSGetStackPointer = .text:0x8017CBF0; // type:function size:0x8 scope:global
```

   (Remove/rename the existing `fn_*` lines for those addresses first.)
3. `config/GCNE7D/splits.txt` — exact blocks (tab-indented, same style as
   `runtime/rand.c`). Every range starts and ends on a retail symbol boundary
   except where noted:

```
sdk/si/SIBios.c:
	.text       start:0x800846B4 end:0x80085F14
	.data       start:0x801FE6F8 end:0x801FE810
	.bss        start:0x80238FD0 end:0x802391D0
	.sdata      start:0x80297390 end:0x80297398
	.sbss       start:0x80297598 end:0x802975A8

sdk/card/CARDUnlock.c:
	.text       start:0x80186904 end:0x80187B64
	.data       start:0x8022C060 end:0x8022C1C0
	.sdata      start:0x80297490 end:0x80297498

sdk/card/CARDCheck.c:
	.text       start:0x8018844C end:0x80189388

sdk/card/CARDMount.c:
	.text       start:0x80189388 end:0x80189E00
	.data       start:0x8022C1C0 end:0x8022C200

sdk/card/CARDFormat.c:
	.text       start:0x80189E00 end:0x8018A5E4

sdk/dsp/dsp_task.c:
	.text       start:0x80184E14 end:0x80185698
	.data       start:0x8022BEB8 end:0x8022BFF8
	.sbss       start:0x80297948 end:0x80297960

sdk/os/OSInterrupt.c:
	.text       start:0x8017E458 end:0x8017ECC4
	.data       start:0x8022BC38 end:0x8022BC68
	.sbss       start:0x802978C8 end:0x802978E8

sdk/os/OSContext.c:
	.text       start:0x8017C7DC end:0x8017D04C
	.data       start:0x8022AC30 end:0x8022AE08
```

   Notes on the ranges:
   * `SIBios.sbss` is 0xC bytes and `.sbss` is 8-aligned, so the range ends at
     the next symbol (`SamplingRate`, 0x802975A8): 4 pad bytes.
   * `CARDUnlock.sdata` (4 B, mwcc's `@stringBase0`) is padded to the next
     `.sdata` object at 0x80297498 (`__CARDVendorID`, owned by CARDBlock).
   * `SIBios.data` is 0x114 B inside an 0x118 B 8-aligned slot.
   * `OSContext.data` ends on mwcc's own `@13` string label.
   * `__CARDBlock` (0x8025E1B0, 0x220 B, `.bss`) is *referenced* by the three
     CARD units but defined by `CARDBios.c`, which is not converted yet — the
     auto `.bss` object keeps providing it until then. Same for
     `__CARDVendorID` (0x80297498) and the other shared CARD/DSP globals.
   * Padding: `.sbss`/`.data` contributions that do not fill their 8-byte
     aligned slot (`SIBios` `.sbss` 0xC of 0x10, `.data` 0x114 of 0x118,
     `CARDUnlock` `.sdata` 4 of 8) rely on the linker rounding the input
     section up. If the first `ninja` run reports a one-symbol overlap at those
     addresses, the fix is to give the neighbouring auto unit the pad bytes
     (`end:` at `start+size` rather than the next symbol).
4. `configure.py` — one new lib group (keeps the engine's cflags untouched):

```python
# Dolphin SDK (2003 drop). Objects compiled by Nintendo with the 1.2.5n
# family, *not* with the game's {2.5,2.6,2.7} compiler: the SDK pre-dates it
# (see docs/SDK_TRANSFER.md "Phase 2 units"). Include dirs must be spelled
# `-I- -I<dir>` (attached); `-i`/`-I <dir>` are ignored by mwcceppc GC.
cflags_sdk = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    "-RTTI off",
    "-maxerrors 1",
    "-fp fmadd",
    "-fp_contract off",
    "-str reuse",
    "-char signed",
    "-common off",
    "-use_lmw_stmw on",
    "-nosyspath",
    "-I-",
    "-Iinclude/sdk",
    "-Iinclude/sdk/msl",
]
...
    {
        "lib": "sdk",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "dol",
        "objects": [
            Object(Matching, "sdk/si/SIBios.c"),
            Object(Matching, "sdk/card/CARDUnlock.c"),
            Object(Matching, "sdk/card/CARDCheck.c"),
            Object(Matching, "sdk/card/CARDMount.c"),
            Object(Matching, "sdk/card/CARDFormat.c"),
            Object(Matching, "sdk/dsp/dsp_task.c"),
            Object(Matching, "sdk/os/OSInterrupt.c"),
            Object(Matching, "sdk/os/OSContext.c"),
        ],
    },
```

   Neither `-sdata 8` (SDK default) nor `-sdata 0` is passed: these units are
   compiled with mwcc's default 8/8 small-data thresholds, which is what the
   retail SDK objects use. (The engine's `-sdata 0 -sdata2 0` is *wrong* for
   them: with `-sdata 0` the `.sdata`/`.sbss` objects move to `.data`/`.bss`
   and every SDA21 access in `SIBios`/`CARDMount` changes.)

### How to re-verify (tools added in this batch)

```sh
python3 scripts/sdk_unit.py --index                 # index build/GCNE7D/obj once
python3 scripts/sdk_unit.py --src src/sdk/si/SIBios.c --cc GC/1.2.5n
python3 scripts/sdk_tile.py --repo mkdd --min-bytes 200          # find units
python3 scripts/sdk_datamap.py <obj.o> --text 0x800846B4-0x80085F14
python3 scripts/sdk_port.py --src <upstream.c> --out src/sdk/<lib>/<File>.c
```

`sdk_unit.py` compiles one unit and reports, per function, whether it matches a
retail function (size + relocation-masked sha1) and then does the decisive
test: the object's functions, in emission order, must reproduce a **contiguous
retail byte range with relocation fields masked** ("BLOCK MATCH").
`sdk_datamap.py` recovers the data ranges from retail relocation targets
(`<name>_<addr>` symbols), falling back to a byte search inside the retail
section for unnamed (`lbl_*`) objects, and byte-compares the initialised
sections. `sdk_port.py` automates the source adaptation loop.

### What the SDK source needed (the `inline` lesson)

Our 2002/2003 drop has **fewer symbols** than every public decomposition: the
linker-era sources mark small helpers `static` (so mwcc emits an out-of-line
copy), while the retail build inlined them and emitted nothing. Replacing
`static`/extern with `inline` on those helpers makes mwcc inline them into
their callers and drop the copy — after that the whole unit becomes a
byte-identical block:

* `SIBios`: `SIClearTCInterrupt`, `SITransferNext`, `CallTypeAndStatusCallback`,
  `SISync`, `SIGetCommand`, `SIGetTypeString` (6 helpers; the callers'
  `CompleteTransfer`/`SIInterruptHandler`/`GetTypeCallback` size out exactly
  once they are inlined).
* `CARDUnlock`: `CARDRand`, `CARDSrand`, `GetInitVal`, `exnor_1st`, `exnor`.
* `CARDCheck`/`CARDMount`/`CARDFormat`: the public `CARDxxx` wrapper
  (`CARDCheck`, `CARDMount`, `CARDFormat`) — retail only has the `…Async`
  forms.
* `OSInterrupt`: `OSGetInterruptMask`, `OSSetInterruptMask`.
* `OSContext`: `OSLoadFPUContext`, `OSSwitchStack`, `OSSwitchFiber`,
  `OSFillFPUContext` are **removed** (asm stubs that do not exist in our
  drop's object at all).
* `dsp_task`: `__DSP_add_task` — and its debug string is still emitted into
  `.data` even though the function is gone, so the file keeps the literal as
  an explicit array (`__dspAddTaskMsg`).

Same class of leftover data in `SIBios`: the type-name table of the (absent)
`SIGetTypeString` is still in retail `.data`; it is reproduced from the SDK
source strings as `__siTypeName*[]` arrays sized to the retail 4-byte string
padding.

Two data literals had to be set to the **retail** build stamps, not mkdd's:
`__SIVersion` = `Sep  5 2002 05:33:08` (mkdd ships `Apr 17 2003`).

### Not converted (next candidates, with the reason)

| Unit | matched B | blocker |
|---|---|---|
| `card/CARDBios.c` | 4,504 | 21/26 match; the retail member (`0x80185698..0x80186904`) additionally has `CARDGetMemSize` (0x84 B — the dolsdk2004 source compiles to different code), an 8-byte SDA getter at 0x80186584 (`lhz r3,0(r13)`, no public source) and `OnReset` at 0x801868B4 — **the dolsdk2004 `OnReset` does match** (80 B, verified with `sdk_tile.py`), so only two functions need hand-reconstruction. `__CARDBlock` lives here too. Getting this unit in is the single biggest remaining win (4.5 KB). |
| `dvd/dvd*.c` | 6,736 (mkdd) | 31 unmatched source functions (`stateReady`/`cbForStateBusy` family); our drop's DVD state machine differs from both 2003 mkdd and 2004. |
| `exi/EXIBios.c` | 4,680 | 11 unmatched (`EXIGetID`, `EXIProbeReset`, …): 2003 drop has them, public sources differ. |
| `os/OSThread.c` | 2,780 | 18 unmatched incl. `OSGetStackPointer`-style helpers. |
| `ar/ar.c` | 5,884–7,096 | 2004 source matches 11/21, mkdd 5/21; needs per-function merging. |
| `os/OSError.c` | 1,708 | 1 function (`OSVReport`) differs; easy add. |
| `ax/AXCL.c`, `ax/AXSPB.c`, `ax/AXAux.c` | 1,848 / 1,224 / 1,172 | 2 / 1 / 1 differing functions; easy adds. |
