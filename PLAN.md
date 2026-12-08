# PLAN: Crash Nitro Kart (GameCube, `GCNE7D`) matching decompilation

This is the only planning document: roadmap, current queue and open items.
Progress numbers live in `README.md` (from `ninja progress`); history lives in
`git log`.

## How to start a session

1. Take the **first unchecked item in the queue** below. One item per session.
2. Read that subphase in section 4 and only the documents it names.
3. It is done when its "Done when" holds **and** the common checks pass.
4. Tick it here, remove it from the queue, update the README table if progress
   moved, commit, push, stop.

Prompt for a new chat: `Do the next item in the PLAN.md queue, then stop.`

**Common checks** (every item that touches the build):

- `ninja` is green with both retail hashes; `ninja changes` shows no regression.
- Every adopted unit is `MATCH` in `scripts/verify_units.py`. A unit that only
  differs in trailing data padding is accepted if it links byte-exactly; say so.
- No game bytes committed.

**Stuck rule:** after one serious attempt (or 4 iterations without
improvement), write what was tried under the item, commit and stop.

### Queue

1. F4.2 `rel_a5260`
2. F4.3 first engine unit (`igArena*`)
3. F5.1 progress report double count
4. F4.4 next REL translation unit

---

## 1. Verified facts

### 1.1 Disc image

Source: the user's own copy of `Crash Nitro Kart (USA).nkit.iso`. No game byte
is ever committed (`orig/` is gitignored).

| Item | Value |
|---|---|
| Game ID | `GCNE7D` (GCM header at 0x0) |
| Boot DOL | offset 0x1EC00, size 0x22C260 |
| FST | offset 0x24AF00, 6358 entries of 12 bytes, string table at 0x25D908 |
| `main.rel` | offset 0x4B16764, size 0x438308 |
| `main.dol` sha1 | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` |
| `main.rel` sha1 | `4a1c8e528035f18103d27bf77ce25026c8748e25` |

FST entry: `word0 = name_offset | (is_dir << 24)`, `word1` = absolute offset
(files), `word2` = size (files) or exclusive end index (directories). Entry 0 is
the root. `velocity-gcn.dol` on the disc is identical to the boot DOL.

### 1.2 Executables

| Module | Contents |
|---|---|
| `main.dol` | CodeWarrior runtime, Dolphin SDK, Velocity/Alchemy engine (`ig*`), middleware (CRI, libpng, zlib) |
| `main.rel` | REL v3, module id 1: the game code (C++) |

No DWARF and no symbol map: names come from string xrefs, vtables, REL tables
and the PS2 decomp.

### 1.3 External references

See `docs/REFERENCES.md`. The PS2 decomp (`YacaloX-Studios/cnk-decomp`) helps
with names, structs and formats, not with matching.

## 2. Goal

1. `ninja` rebuilds `main.dol` and `main.rel` with retail hashes, from C/C++.
2. Matched coverage measured by `ninja progress` / `report.json`.
3. Real names in `symbols*.txt` and logical units in `splits*.txt`.
4. A Vita port, later.

## 3. Decisions

| Code | Compiler and flags |
|---|---|
| Game (REL) | `GC/2.7`, C++, `-O4` without `,p`, `-sdata 0 -sdata2 0` |
| SDK | `GC/1.2.5n` (`cflags_sdk`) |
| MSL/Runtime | `cflags_msl`; `-inline auto,deferred` emits functions in reverse order |
| Engine (DOL) | family {2.5, 2.6, 2.7}; flags not yet confirmed by a whole unit |

- Linkers: DOL `mwld GC/1.3.2`, REL `mwld GC/2.7`.
- The success criterion is the module hash, not only `.text`.
- Work on `main`, small commits, push to `origin/main` (private).
- Matching order: runtime/SDK, then engine, then math, then game.
- No inline asm for matching.

## 4. Phases

### F0 Bootstrap (done)

- [x] F0.1 ISO extraction (`scripts/extract_iso.py`)
- [x] F0.2 Toolchain (`scripts/fetch_tools.sh`)
- [x] F0.3 Repo scaffold (`configure.py`, `tools/`)
- [x] F0.4 Initial splits and symbols

### F1 Byte-exact baseline (done)

- [x] F1.1 DOL and REL match retail (`docs/PIPELINE.md`, REL link facts)
- [x] F1.2 `ninja baseline` / `ninja changes`

### F2 Compiler and flags (done)

- [x] F2.1 Version sweep (`docs/TOOLCHAIN.md`)
- [x] F2.2 Flags per code family (section 3). The exact version inside
  2.5-2.7 is open; the three emit identical code, so nothing depends on it.

### F3 Symbols (ongoing, supports F4; take an item when naming blocks matching)

- [x] F3.1 DOL string-xref and `getMetaObject` renames (`docs/SYMBOLS.md`)
- [x] F3.2 First REL symbols (event handlers, `getMetaObject`)
- [ ] F3.3 Merge PS2 candidate names (`docs/PS2_TRANSFER.md` sections 4 and 6),
  `sort_assign_rank` and `script_step*` first.
  Done when: each candidate is applied or rejected with a reason.
- [ ] F3.4 Re-attribute the 3 REL functions reverted for name collisions
  (`docs/SYMBOLS.md`, coordinator follow-ups).
  Done when: each has an evidence-backed name or a recorded rejection.
- [ ] F3.5 Name classes and methods from engine vtables.
  Done when: one class family is named and the build stays green.
- [ ] F3.6 Check whether the REL uses common `.bss` (`docs/REFERENCES.md`).
  Done when: the answer and its evidence are in `docs/PIPELINE.md`.

Long-term target: 60 % of functions named. Today most are still `fn_*`.

### F4 Matching by unit (current)

Read `docs/PIPELINE.md` for the adoption steps and integration rules.

#### Game (REL)

Read `docs/GAME_FIRST_UNITS.md` section 8 (per-TU static initializer). As
reference for register allocation, see how `fn_1_A416C` was matched in
`src/rel/rel_a3e2c.cpp` (auto-inlined helper, locals declared up front, `int`
instead of `s32`).

- [x] F4.1 `src/rel/rel_a48a0.cpp`
- [ ] **F4.2 `src/rel/rel_a5260.cpp`** (495/573 words, not wired).
  `fn_1_A5884` (78 words): stack order of two local boxes.
  Only `.text` was compared, with relocations masked; check data and
  relocation targets too. Carve: `.bss` 0x24AF8..0x24B04.
  What closed F4.1 (`rel_a48a0.cpp`), worth trying here: locals declared up
  front in varying order, inline accessors (`v.X()`) instead of member reads,
  a downcast to a subclass to keep a pointer copy, reading a `Vec4` through a
  `Vec3` reference, and checking the width of callee parameters (`u8`, not
  `s32`).
  Done when: the unit is wired and `MATCH`.
- [ ] **F4.4 Next REL translation unit**, one per session. Boundaries below are
  inferred from 0x30-byte initializers; confirm them before carving.

  | `.text` | Functions | Bytes |
  |---|---|---|
  | 0xA5B54..0xA5ED0 | 6 | 892 |
  | 0xA5ED0..0xA60F4 | 6 | 548 |
  | 0xA60F4..0xA6328 | 5 | 564 |
  | 0xA6328..0xA6560 (holds `evt_apply_setters_a6328`) | 5 | 568 |
  | 0xA6560..0xA66A0 | 5 | 320 |

  Done when: one unit is wired and its row is removed.

#### Engine (DOL, `.text` 0x800094EC onwards)

- [ ] **F4.3 First engine unit.** Start from
  `tools/seeds/igArena_getMemorySize.c` (26/86 words) and
  `include/ig/ig_arena.h`; if it stays stuck, pick another small `ig*`
  function. This also confirms the engine flags.
  Done when: one engine unit is wired and its flags are in `configure.py`.
- [ ] F4.5 `igMemory*` units
- [ ] F4.6 `igObject*` units
- [ ] F4.7 `igMeta*` units
- [ ] F4.8 Engine math

#### Runtime and SDK leftovers

Method: `docs/MSL_TRANSFER.md`, `docs/SDK_TRANSFER.md`.

- [ ] F4.9 MSL gaps in 0x80077A34..0x8007EA28 (`bsearch`, `fread`, `printf`,
  `strtok`, ...; table in `docs/MSL_TRANSFER.md`). One unit per session.
- [ ] F4.10 VI, PAD, AI (0x80171FD8..0x80175EC8)
- [ ] F4.11 ARQ, AX, OS and others (0x80177A80..0x80181428). One library per
  session.
- [ ] F4.12 OS, CARD and others (0x8018274C..0x8018A5E4). One library per
  session.
- [ ] F4.13 CodeWarrior runtime and TRK (0x80005980..0x800094EC)

#### Later

- [ ] F4.14 Middleware and the rest of the DOL after 0x8018A5E4
- [ ] F4.15 Game systems in the REL: karts, physics, AI, track, HUD, menus,
  audio. Split into subphases once the units are identified.

### F5 CI and reporting

- [ ] **F5.1 Progress report double count.** The "DOL" category of
  `ninja progress` shows twice the real matched bytes (`configure.py`,
  `progress_categories`); the "All" total is correct.
  Done when: DOL + REL categories add up to the total.
- [ ] F5.2 Checkout in CI. Every run so far has failed: the repository uses
  sha256 objects and `actions/checkout@v4` initializes sha1
  (`mismatched algorithms`).
  Done when: the checkout step passes.
- [ ] F5.3 CI build (needs the user: private `crashnk-decomp-orig` repo and a
  `GH_PAT` secret; the repository has no secrets).
  Done when: a run is green and uploads `report.json`.
- [ ] F5.4 Optional: list the project on decomp.fun (needs F5.3 and the user).

### F6 Vita port (not started)

Needs a stable base of matching engine and runtime code.

- [ ] F6.1 Feasibility review reusing the `crashwoc-vita` `ppc2c` pipeline
- [ ] F6.2 `port/` scaffold pinned to a commit of this repo
- [ ] F6.3 Split into subphases after F6.1

## 5. Risks

| Risk | Mitigation |
|---|---|
| Register allocation stalls | Stuck rule; move to another unit |
| About 22,000 functions | Work by unit and priority, never at random |
| No symbols or DWARF | Name only with evidence |
| Game assets / IP | `orig/`, `build/`, `*.iso`, `*.dol`, `*.rel` stay gitignored |
