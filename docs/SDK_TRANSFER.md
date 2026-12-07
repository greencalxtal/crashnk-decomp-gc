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
