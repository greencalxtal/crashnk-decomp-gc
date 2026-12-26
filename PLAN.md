# PLAN: Crash Nitro Kart (GameCube, `GCNE7D`) decomp and PS Vita port

This is the only planning document: goal, method, queue and open items.
Progress numbers live in `README.md` (from `ninja progress`); history lives in
`git log`. Rewritten on 2026-12-09 (plan v2, see section 0).

## 0. Why the plan changed (2026-12-09)

After 3 days and 63 commits the decomp stood at 2.53 % (DOL 5.7 %, REL game
code 0.50 %, 15 KB of 3.09 MB). One small unit per session gives 0.5-2 KB of
REL per session: thousands of sessions. The method, not the goal, was wrong.

What the ports that run well on the Vita did (studied 2026-12-09):

| | Strikers Charged Vita | Galaxy Vita |
|---|---|---|
| Code base | `mscharged-decomp`, **100 % matched** | Petari, **100 % matched** (+ GalaxyQuest port base) |
| How the game runs | native ARM build of the decomp source; it **replaced an older PowerPC-recompiled runtime** | native ARM build of the decomp source |
| Renderer | VGX: GX on a patched vitaGL (Aurora-derived), shader pack precompiled on hardware | the same VGX family |
| Build | Clang 18 ThinLTO `-O2`, ARMv7 NEON PGO, math-neon | Clang, PGO, armhf qemu harness for CI |
| Clocks | 444 MHz by default; 500 MHz (PSVshell) and the 4th core (CapUnlocker) recommended | measured at 500 MHz + 4th core; 28 fps instead of 30 without the 4th core in the worst scene |
| Result | 60 fps with dynamic resolution | 30 fps at up to 960x544, 45-60 in Performance mode |

The facts that decide the plan:

1. **A good Vita port is a native build of complete C/C++ source.** A
   recompiled runtime was the stepping stone Strikers dropped; the Riders
   recomp's own Vita study estimates 50-90 ms per game step at 444-500 MHz,
   1.6-2.7x over budget. Recompilation is not the shipping path.
2. **A complete decomp of this size is weeks, not years, at the right
   throughput.** `mscharged-decomp` (5.07 MB, 17,689 functions; CNK is
   5.06 MB, 22,049) went from empty to 100 % between 2026-08-21 and late
   October 2026, 300 commits, one main author, by subsystem: each commit
   reconstructs a whole system ("goalie, fielder and the scene manager").
3. **Matching is the verification, not the goal.** It is the only automatic
   oracle that a function is right. A function that resists matching gets
   functionally equivalent C and the build moves on.
4. **The port layer can be reused**: Galaxy Vita is public domain
   (Unlicense), so its VGX renderer, vitaGL patches, platform layer, shader
   pack tooling and armhf harness can be adopted with their notices.
   GameCube and Wii share GX.

Decisions:

- Goal: CNK playable on the PS Vita, native, from decompiled source.
  Target 30 fps steady in races at 444 MHz; 500 MHz + 4th core is an accepted
  requirement for 60 fps or the heaviest tracks.
- Throughput first: parallel workers by subsystem (section 4), daily merges,
  a measured pace and a gate that forces a rethink if the pace is missed.
- No full static recomp. `ppc2c` (the `crashwoc-vita` method) is kept only
  for the last stubborn functions once the decomp is past ~95 %.
  Under review (queue item 3, decided 2026-12-09): a hybrid where code that
  runs every frame is decompiled natively and cold code goes through `ppc2c`.
  It is decided from an execution census and a `ppc2c` probe, not before.
- Havok is decompiled, not replaced, and comes last of the REL work: another
  physics library would change kart handling and collisions, and the game's
  physics uses Havok classes directly.

## How to work

**Default since 2026-12-15: the factory** (`tools/factory/README.md`). A
deterministic loop replaces the coordinator session: it builds the queue from
the census and the repo state, leases disjoint ranges, sends task cards to the
cheapest model that can do them (OpenCode free model -> OpenCode Go -> Claude
Sonnet -> Claude Opus for hot code), gates, merges and pushes `main`, and
writes alerts to `alerts.log`. Claude stays under 70 % of
the Pro plan's weekly limit (`tools/factory/usage.py`). Why: in W1/W2 the
coordinator sessions used 52 % of all Claude tokens (2 sessions at ~190k context, 962-1010 calls each),
and 70 of the 78 worker escalations were stalls a script can handle.
A daily Claude planner session reads `fac status` and the digest, updates the
queue tunables (`tools/factory/factory.json`) and this file.

**Coordinator session** (manual fallback; the one that reads this file): takes the queue item,
splits it into worker tasks, launches workers, merges, measures, updates the
queue and the pace table. Prompt: `Coordinate the next PLAN.md queue item.`

**Worker session**: owns one subsystem or address range (30-100 KB of code)
in its own worktree and branch. It works through the per-function loop
(section 4.2) without stopping at each unit, commits per unit, and reports
matched / equivalent / stubborn counts at the end. Workers never edit the same
`splits*.txt` region; the coordinator assigns disjoint ranges.
`tools/find_twins.py --apply` acts on a whole module (`--module rel` or
`dol`): workers commit their templates (`src/rel/twins/*.tpl` for the REL,
`src/ig/twins/*.tpl` for the DOL engine shapes), and only the coordinator
commits the adoption (twins.txt, splits, symbols), after merging.

**Common checks** (before any merge to `main`):

- `ninja` green with both retail hashes; `ninja changes` shows no regression.
- Every matched unit is `MATCH` in `scripts/verify_units.py`.
- Equivalent (non-matching) functions build with `--non-matching` and are
  listed in `docs/EQUIVALENT.md` with their fuzzy score and a one-line reason
  (rules there). Reconfigure without the flag afterwards.
- No game bytes committed.

**Stuck rule (per function, not per session):** 30 minutes or 6 compile
iterations without improvement -> write the best C as an equivalent function,
note it, move on. A function never blocks a unit; a unit never blocks a worker.

### Queue

1. **W1** First parallel wave: 4 workers, each on a 30-100 KB range: 2 on the
   Alchemy engine core (`igMemory*`, `igObject*`, `igMeta*`, engine math), 1 on
   REL rendering and effects, 1 on REL GUI and menus (`docs/SUBSYSTEMS.md`).
   Measure the pace (section 4.3).
   Twin groups (`tools/find_twins.py`, `docs/PIPELINE.md`): each of the top
   unsolved ones goes to exactly one worker. The GUI worker owns `fn_1_1B228C`
   and `fn_1_1B21D0` (45 copies each, 26 KB); the three widest (`fn_1_C084`,
   `fn_1_17A7A0`, `fn_1_C018`, 70 KB) are assigned in the REL briefs.
   Status 2026-12-09: E1, R1, R2 merged (E1 branch DOL 7.21 %); E1's long tail,
   E2's remaining range and the R1/R2 leftovers are W2 tasks. Twin adoption
   +121 KB, REL 5.50 %.
2. **P0** (in parallel with W1, one worker) Port scaffold: see section 5.
   Status 2026-12-09: scaffold merged (`port/`), and the second pass merged:
   the PC build links and runs, 1 of 5 init stages pass. Next blockers in
   order: `igObject` constructor (0x8005894C), `fn_80028178`,
   `igMemoryPool_getMetaObject`, `fn_1_4030`.
   Status 2026-12-10: third pass merged, 2 of 5 stages pass (host-dev, 64-bit).
   Stages 3 and 4 need `fn_80057158` and `fn_80057240`, then the
   `igMemoryPool_getMetaObject` chain. Stage 5 faults because the REL boot code
   that fills `lbl_1_bss_730` is not decompiled (next callee `fn_1_136A10`).

### W2 status (2026-12-10, for a fresh coordinator after compaction)

`main`: All 13.67 % matched, DOL 23.32 %, REL 7.52 % (7.72 % functional),
both retail hashes green (after merging `w2-rel` at 703a542).

| Line | State |
|---|---|
| E2 objects/meta (DOL 0x80050000..0x80064000) | ~32 KB left, fresh worker running |
| P0 port (section 5) | third pass merged, 2 of 5 stages pass |
| REL Range A 0x1D4AEC..0x1EDB38 + B 0x1985F0..0x1B8000 | merged (18 units plus their twins); the handoff session has stopped |
| E1 (DOL 0x80010000..0x80028000) | stopped, ~60 KB left, blocked families |
| DOL twins | exhausted, ~80 KB blocked; stubborn groups in `docs/PIPELINE.md` |

Night of 2026-12-10: the user asked the coordinator to keep working, which
defers the plan v3 stop below. Run `run_785b5d7a5813`, opencode workers:
E2 (`w2-e2`), REL ranges (`n1-rel`), port boot code (`n1-boot`), README tool
and near twins (`n1-tools`). The coordinator merges, runs
`find_twins.py --apply`, checks both hashes and pushes.
The separate Claude session on DOL 0x8001D258..0x8001E83C and the arena unit
0x80010760..0x800194D0 has finished and is merged: both ranges are covered
(16 new equivalent units, 39,340 B, none matched; scores in
`docs/EQUIVALENT.md`). Open items from it:

- `tools/arena_diff/run.py` runs the retail arena and ours side by side under
  `qemu-ppc` and compares heap, state and results after every operation. They
  are identical over 72 runs of 3,000 operations (9 pool configurations, 72 %
  of the arena instructions executed). It found three bugs, now fixed: two
  virtual calls through the wrong vtable slot (`igArena_14514`,
  `igArena_149e8`) and a chunk overhead read as a word instead of a byte
  (`igMeta_800130FC`). Run it after touching these units; the same approach
  fits other self-contained equivalent code.
- The arena C reads chunk headers through bitfields and some words by offset;
  it has only been tested big endian, not on the Vita. Test it there or
  replace the allocator in the port.
- Matching lead: `#pragma optimization_level 1` + `#pragma peephole on`
  reproduces retail's string-header release in the 0x8001D258 unit. Not tried
  on `fn_80058140` or `fn_800564E0`.

Coordination conventions: a hand-written `ig/` unit wins over a twin unit
covering the same range (drop the twin from `splits.txt` and `twins.txt`);
workers commit templates, the coordinator runs `tools/find_twins.py --apply`;
`docs/EQUIVALENT.md` is append-only (`merge=union`).
3. **Plan v3** (from the review of the
   [BFM-decomp wiki](https://github.com/Druthulu/BFM-decomp/wiki), 2026-12-09).
   Starts once the tasks running on 2026-12-09 have merged (`w2-e1`,
   `w2-rel`, `w3-twins`). After merging them the coordinator **stops**: it
   launches no new wave or worker, reports the pace row, and the user starts
   plan v3 in a new session. BFM's lesson: with
   agents the bottleneck is instruments that report a true number about a
   narrower scope, integration into the build, and a supply of ready work,
   not cracking functions. In order:
   1. **Execution census** (decides the hybrid): a per-function profile in
      Dolphin over boot -> menus -> race -> results. Classify every function
      as hot (runs every frame), cold (runs, rarely) or never run, and sum the
      bytes per subsystem in `docs/SUBSYSTEMS.md`. Tool and a first automated
      run merged 2026-12-11 (`tools/census/`, `docs/CENSUS.md`): 44.8 % of code
      bytes entered over boot -> menus -> track load. Open: a human `--play`
      session through a race and the results screen.
   2. **`ppc2c` probe without DWARF** (done 2026-12-10, `docs/PPC2C_PROBE.md`:
      `ppc2c` translates 96.8 % of the functions without C, but only the 41.1 %
      of bytes that use 32-bit and float accesses can be expected to work on
      little endian): translate one cold unit with the
      `crashwoc-vita` tool and measure what it costs here. There `ppc2c` keeps
      native memory and takes the data byte swaps and native call types from
      DWARF; CNK has no DWARF, so the types must come from our headers, and
      narrow accesses through untyped pointers read the wrong byte.
   3. **Decided 2026-12-15: no hybrid.** Everything is decompiled natively
      (matched or equivalent); `ppc2c` is not a shipping path. Reasons: without
      DWARF only 41 % of the bytes translate correctly on little endian (item
      2), while equivalent C now comes at ~350 KB/day from free-model workers
      (2026-12-11), and translated code is slower on the Vita. Order: hot code
      (306 KB left), then cold code on the port's boot path, then the rest of
      cold by subsystem, never-run code last (factory `class_weight` and
      `priority_subsystems`). Matching effort only where it pays: twin
      templates and hot functions. Trap stubs only for code shown unreachable
      on the Vita (GBA link, network setup, debug), after census runs on more
      tracks and modes. The new bottleneck is verification of equivalent code
      (`arena_diff` found 3 bugs in 39 KB): a differential oracle runs the retail
      function and our compiled PowerPC object under `qemu-ppc` on the same
      inputs (both big endian, no translation), generalising `arena_diff` and
      `tools/ppc2c_probe/fuzz.py`; it is the next tooling item.
      Original wording: **Decide the cut** with the user from 1 and 2: hot -> native decomp
      (matched or equivalent); cold -> the cheaper of a quick equivalent and
      `ppc2c`; never run -> trap stub. If `ppc2c` is cheap, running both
      versions of a function on the same inputs becomes the oracle that
      equivalent functions lack today.
   4. **Cheap adoptions** (independent of 3; one worker or the coordinator):
      - README progress written by a tool from `report.json` (the README said
        3.07 % while this file recorded 6.22 %).
      - `find_twins.py`: a near band (edit distance) besides the exact
        normalised hash (BFM found 3.4x more usable twins), ranked by the
        work each needs.
      - Measure integration per worker: drafts that match byte for byte vs
        units adopted. A large gap means reconcile tooling, not more workers.
      - Route models by size: a cheap model for functions under ~50
        instructions, the strong one above; measure on one small wave first.
      - Task cards built at no token cost: the solved twin, the declarations
        of the destination file, the function's attempt history.
      - A minimal differential oracle run on a schedule: `verify_units.py`
        against the module hash (the `extab` twins scored 100 % on `.text`
        and only the hash caught them), and every scanner asserting its
        coverage.
   5. **decomp.me** (by hand, never automated traffic): request a CNK preset
      (GC/2.7 with the REL and engine flags) and set `scratch_preset_id` in
      `configure.py`; share the recurring classes of `docs/EQUIVALENT.md` as
      scratches when community help is wanted. It has no compiler between
      GC/2.7 and GC/3.0a3 that we lack. Scratches are public.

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
| `main.rel` | REL v3, module id 1: the game code (C++), plus Havok (about 515 KB), qhull (about 205 KB) and zlib (`docs/SUBSYSTEMS.md`) |

No DWARF and no symbol map: names come from string xrefs, vtables, REL tables
and the PS2 decomp.

### 1.3 External references

See `docs/REFERENCES.md`. The PS2 decomp (`YacaloX-Studios/cnk-decomp`) helps
with names, structs and formats, not with matching.


## 2. Goal

1. CNK playable on the PS Vita as a native build of decompiled source
   (section 5), at 30 fps in races at 444 MHz (500 MHz + 4th core accepted).
2. `ninja` rebuilds `main.dol` and `main.rel` with retail hashes; matched plus
   equivalent code reaches 100 %, matched as high as the pace allows.
3. Real names in `symbols*.txt` where the port needs them (classes, subsystems).

## 3. Decisions

| Code | Compiler and flags |
|---|---|
| Game (REL) | `GC/2.7`, C++, `-O4` without `,p`, `-sdata 0 -sdata2 0` |
| SDK | `GC/1.2.5n` (`cflags_sdk`) |
| MSL/Runtime | `cflags_msl`; `-inline auto,deferred` emits functions in reverse order |
| Engine (DOL) | `GC/2.7` (family {2.5, 2.6, 2.7}), C++, `cflags_engine`: `-O4,p -sdata 0 -sdata2 0` |

- Linkers: DOL `mwld GC/1.3.2`, REL `mwld GC/2.7`.
- The success criterion is the module hash, not only `.text`.
- Work on `main`, small commits, push to `origin/main` (private).
- Matching order: section 4.1.
- No inline asm for matching.


## 4. Decomp at scale (W phases)

### 4.1 Order

By port value, not by address:

1. Alchemy engine core in the DOL (`ig*` memory, object/meta system, math,
   scene graph, IGB loading): everything else sits on it.
2. REL game subsystems, largest first: kart physics, race logic, AI, track,
   camera, HUD, front end, audio glue.
3. SDK and MSL leftovers by source transfer (`docs/SDK_TRANSFER.md`,
   `docs/MSL_TRANSFER.md`): bulk, one worker, mostly mechanical.
4. Middleware (CRI, libpng, zlib, qhull) from public sources where they exist.
5. CodeWarrior runtime and TRK last; the port replaces most of it.

Havok (REL) follows the other REL subsystems of item 2. Before assigning it,
check whether the game runs its text-file parsers (from 0x24001C,
`docs/SUBSYSTEMS.md`): code it never runs can stay out of the port.

### 4.2 Per-function loop (worker)

1. `tools/draft_unit.py <unit>` -> m2c draft with context (`docs/PIPELINE.md`).
2. Clean the draft into plausible source (types, inline accessors, loops).
3. Compile and score with objdiff; iterate on code shape (tips in 4.4).
4. Only register-allocation diffs left -> `decomp-permuter`, time-boxed.
5. Not matched within the stuck rule -> equivalent function, logged.
6. Name what is evident (strings, vtables, PS2 names); never guess names.
7. A matched function with twins -> add its template (`docs/PIPELINE.md`).

### 4.3 Pace and gate

Pace target: **60 KB of code per day** matched or equivalent (about
`mscharged-decomp`'s rate; 4.9 MB left -> ~12 weeks). The coordinator logs
each merge here.

| Date | Matched % | Equivalent % | KB/day (7-day avg) | Workers |
|---|---|---|---|---|
| 2026-12-09 | 2.53 | 0 | n/a (old method) | 1 |
| 2026-12-09 | 2.53 | 0.01 | n/a (W0.3, tooling) | 1 |
| 2026-12-09 | 2.54 | 0.01 | n/a (W0.4, two equivalent rows) | 2 |
| 2026-12-09 | 3.07 | 0.01 | n/a (W0.5, twins: +26 KB copies) | 1 |
| 2026-12-09 | 3.52 | 0.01 | n/a (W1 partial: E1 merge, DOL 6.88 %) | 4 |
| 2026-12-09 | 6.22 | 0.10 | n/a (W1 merges + 121 KB twins) | 5 |
| 2026-12-17 | 16.85 | 16.11 | n/a (planner: sonnet 17 done/3 empty, haiku 7/3, opus 0/3 on cooldown, free tier mostly provider_limit; claude 7d 40 %) | 3 |
| 2026-12-20 | 16.87 | 16.12 | 0 new (factory down 12-18..12-20; claude 7d 70 % = cap, sonnet/haiku cooled 6 h; 172 jobs ready, integration pending; plan-context None bug re-queued as tool task) | 1 |
| 2026-12-21 | 18.15 | 16.95 | ~16 (about +66 KB since 12-17; 12-20 evening integrated j558..j563, 12-21 j565 sdk/mix tail matched; j564 conflicts with main; claude 5h 93 %, 7d 82 %) | 1 |
| 2026-12-22 | 18.56 | 17.16 | ~17 (about +87 KB matched since 12-17; functional 38.61 %; boost started: 6 opus + 2 sonnet workers at high effort; claude 5h 6 %, 7d 1 % after the weekly reset) | 8 |
| 2026-12-23 | 19.51 | 17.69 | ~22 (7-day avg since 12-17: about +135 KB matched; functional 41.16 %; all integrations green after conflict retries; claude 5h 93 %, 7d 25 %) | 4 |
| 2026-12-24 | 24.24 | 20.80 | ~53 matched (16.85 % -> 24.24 % since 12-17); functional 66.25 %; sprint of 12-slot haiku/sonnet workers; claude 5h 85 % (cap), 7d 64 % | 4 |
| 2026-12-24 | 24.20 | 20.80 | ~34 (7-day avg since 12-18: about +229 KB matched since 12-17 over 7 days; functional 65.08 %; 12-worker Haiku sprint, about 48 jobs; claude 5h 58 %, 7d 60 %) | 12 |
| 2026-12-25 | 28.69 | 23.03 | ~85 (about +600 KB matched since 12-18; functional 88.71 %; 6 workers, jobs j1292..j1309; claude 5h 51 %, 7d 15 % after the weekly reset) | 6 |
| 2026-12-26 | 30.96 | 23.90 | ~115 (one day: about +115 KB matched since 12-25; functional 98.92 %; 6 workers; claude 5h 0 %, 7d 45 %) | 6 |

**Gate after 14 days of W1+:** below 30 KB/day -> stop and decide between
more workers, looser stuck rule, or the hybrid fallback (decomp for engine and
hot code, `ppc2c` for the cold rest, as `crashwoc-vita` does).

### 4.4 Open matching notes (carried over)

- REL compiler: `GC/2.7`, C++, `-O4` without `,p`, `-sdata 0 -sdata2 0`.
  See `docs/GAME_FIRST_UNITS.md` section 8 (per-TU static initializer) and
  `src/rel/rel_a3e2c.cpp` (`fn_1_A416C`: auto-inlined helper, locals up
  front, `int` instead of `s32`).
- Shapes worth trying: locals in varying order, inline accessors
  (`v.X()`, `array->get(i)`), a downcast to keep a pointer copy, reading a
  struct through a reference to another vector type, compound operators
  behind a `static inline` helper (`fn_1_A5884` in `rel_a5260.cpp`), callee
  parameter widths (`u8`, not `s32`).
- Deferred rows 0xA5ED0..0xA60F4 and 0xA60F4..0xA6328, closed by W0.4
  (2026-12-09): both are equivalent units now (`rel/rel_a5ed0.cpp`,
  `rel/rel_a60f4.cpp`). All 20 GC compilers plus flag variants were swept:
  GC/2.7 (identical 1.3.2..2.7) matches every function of both rows except
  `fn_1_A5ED0` (same 37 instructions, different schedule) and `fn_1_A6008`;
  the 3.0a3+ family folds `lis`+load and gets `fn_1_A6008` to 25/26 words but
  regresses the rest (`cmpwi` for `cmplwi`, no `__sinit`, other pooling). No
  flag or source shape (extern global, array, address taken, reused local,
  struct wrapper, float local/static) changes the fold: GC/2.7 never folds
  `lis`+load for an extern global, while retail does. The retail profile
  suggests an intermediate compiler between 2.7 and 3.0a3 that is not in
  `build/compilers/GC`. The `__sinit` `.bss` blocks were carved
  (0x25260..0x25278 and 0x25618..0x25630, 12 bytes of pad before the float
  statics); both static initializers now match 100 %.
- Adopted REL units so far: `rel_a33cc`, `rel_a3e2c`, `rel_a451c`,
  `rel_a48a0`, `rel_a5260`, `rel_a5b54`, `rel_a6348`, `evt_*`, and
  `rel/twins/*` (`config/GCNE7D/twins.txt`).
- Twins, open after W2 (DOL adoption): `find_twins.py --apply` takes a module,
  and the DOL adopted 2,689 copies (164,308 B in 2,237 units, 33 templates)
  for DOL 16.89 % matched. wibo 1.0.3 lifted the mwld 1.3.2 handle limit that
  had stopped the first batches, and `--draft-templates` expands the
  `IG_GMO_*` groups so every symbol is a placeholder. 248 DOL copies
  (11,364 B) in 64 groups are still candidates: most have a different symbol
  pattern from their matched member, some sit in hand-written units, and
  copies whose retail function carries an `extab`/`extabindex` entry or lives
  in `.init` are refused (template source can emit neither). 148 float static
  initializers (7,104 B, 45 instruction variants) still look like
  `float_sinit_pad12` with other pad sizes (not tried).
- The port build (P0) must generate the twin sources first
  (`tools/find_twins.py --sources`).

### 4.5 Symbols (supports W)

- [ ] Merge PS2 candidate names (`docs/PS2_TRANSFER.md` sections 4 and 6).
- [ ] Re-attribute the 3 REL functions reverted for name collisions
  (`docs/SYMBOLS.md`).
- [ ] Name engine classes and methods from vtables and `getMetaObject`.
- [ ] Check whether the REL uses common `.bss` (`docs/REFERENCES.md`).

## 5. Vita port (P phases)

Model: `crashwoc-vita` (`port/` next to the decomp, `#ifdef PORT` only, the
GameCube build untouched) with the renderer and platform pieces of
`galaxy-vita` (public domain) and the build recipe of both Wii ports.

- [ ] **P0 Scaffold** `port/`: CMake, `-DPORT`, force-included prelude,
  Linux x86-32 target (32-bit keeps the GameCube pointer layout), links
  whatever is decompiled and stubs the rest with loud traps.
  Done when: the engine core initialises in the PC build.
- [x] **P1 Reuse audit**: what of `galaxy-vita` (VGX renderer, vitaGL
  patches, platform layer, shader pack and PGO tooling, armhf harness)
  applies to a GameCube Dolphin-SDK game; what `crashwoc-vita` adds
  (endian swaps at load, `gen_dol_data.py`, DTK audio, CARD on files).
  Done when: a table of components, licence and adaptation cost exists.
  Result: `port/README.md` "Reuse audit" (our `src/sdk/gx` feeding VGX; the
  rest mostly from `crashwoc-vita`).
- [ ] **P2 Assets**: IGB/GFC/GOB loading. The GFC is big-endian, the IGB files are
  little-endian (no swap on Vita/PC): `port/README.md`, "Assets".
- [ ] **P3 PC playable**: boot -> menus -> one race, sound, saves.
  Reference for behaviour and pictures: Dolphin.
- [ ] **P4 armhf harness** (qemu-arm, Cortex-A9) in CI: crashes, alignment,
  instruction counts.
- [ ] **P5 Vita bring-up**: vitaGL/VGX, memory budget, input, audio, saves.
- [ ] **P6 Vita performance**: Clang ThinLTO `-O2`, NEON PGO, math-neon,
  444 MHz requested at start, 500 MHz and 4th core detected and used
  (audio and render prep off the game thread), precompiled shader pack,
  dynamic resolution. Measure on hardware only.
- [ ] **P7 Release**: installer from the player's disc image, LiveArea,
  settings screen, notices for every reused component.

### Borrowed from the PS2 recomp port (`crash-nitro-kart-pc`, analysed 2026-12-13)

Only their engineering lessons are adopted here (measured there on an
i7-9750H + RTX 2060; every number must be re-measured on Vita hardware).
Ordered by how much each accelerates decomp/port work, not by port phase:

| Priority | Lesson | Destination / trigger |
|---|---|---|
| **High** | Scripted headless input (`--press player:frame:button`) plus in-race load state for short runs, modelled on their MIT `pad_test.cpp`. The embedded retail menu snapshot itself does not transfer (our native state is not retail RAM; Dolphin savestates already cover the retail side) — revisit only if the port gains its own serialization in P3. | Extend the P0 host build now; formalised in the P4 armhf harness. Gives deterministic boot->menu->race regression over `boot_stubs.py` roots (e.g. `fn_1_8`, ~258 stubs) and equivalent units without manual Dolphin play: this is the main decomp-verification accelerator in this set. |
| **High** | Per-frame log (their `PS2_FRAME_LOG`/`PS2_DRAW_TIME` split: wall/cpu, waits, shapes/draw parts) adapted as: GX calls converted, stubs hit, paint/audio waits. | P0/P3, from the first frame the port completes. Makes P3 progress measurable and ranks hot stubs and GX conversions, feeding the decomp order (census-style) instead of guessing it. |
| **High (note, zero cost)** | Measurement protocol: measure from an in-race state over ~360 frames, never boot->race over ~8,900 (15 % thermal drift inside one session); alternate builds A/B/A/B in one session and compare medians; never measure with threads off; never compare headless fps against windowed fps. | Rules for P5/P6, written down now so no perf claim rests on a single run. |
| **Medium (note, zero cost)** | Negative threading results already paid for there: a submit thread made the frame worse (17.6 -> 19.9 ms) and thread pinning by affinity changed nothing; the core that paid was a render-prep helper thread (22.4 -> 19.4 ms). | P6 threading decision: do not re-run the submit-thread experiment; first candidate for the 4th core is batch/render prep, then verify on hardware. |
| **Medium** | Batching checklist from their GS optimisations, translated to GX/VGX: index repeated state setups instead of full compares, reject out-of-viewport work before building its converted record, page-table (8 KiB) texture-dependency lookups instead of range walks. Expected gain is smaller than on GS because GX is already batched by the engine. | Checklist items in the P1 reuse audit; implement in P5 only if profiling shows the cost. |
| **Low (product, P3/P5)** | Fast-load pacing: same picture for 8 refreshes with no active video -> run unthrottled (loading measured ~405 fps, ~14x faster than the limiter); on picture change, drop queued sound and reset the pacing clock. | Platform/pacing layer in P3. No development acceleration today (no pacing loop exists yet, port is pre-menu); pure load-time win later. |
| **Low (perf only, P6)** | Paired singles: the census already shows a small hot set (skinning/transform `fn_800B4188`/`4284`/`4310` among the top CPU samples) and scalar equivalents already exist for them (`docs/EQUIVALENT.md`), so never extend `ppc2c` for this (7.5 % of bytes, `docs/PPC2C_PROBE.md`). | Only a P6 NEON/math-neon pass over those equivalents, and only if hardware profiling still ranks them. Correctness is already covered; this buys CPU, not progress. |

## 6. CI and reporting

- [x] Progress report double count fixed (`ninja progress`: "DOL" and
  "Modules").
- [ ] Checkout in CI: the repository uses sha256 objects and
  `actions/checkout@v4` initializes sha1 (`mismatched algorithms`).
- [ ] CI build (needs the user: private `crashnk-decomp-orig` repo and a
  `GH_PAT` secret).
- [ ] Optional: list on decomp.fun (needs the CI build).

## 7. Risks

| Risk | Mitigation |
|---|---|
| Pace below target | Gate in 4.3; equivalent functions; more workers |
| Merge conflicts between workers | Disjoint ranges; coordinator owns `splits*.txt` merges |
| Equivalent code is subtly wrong | Logged in `docs/EQUIVALENT.md`; checked against Dolphin in P3 |
| Vita CPU budget | Native code, PGO, 500 MHz + 4th core, measure from P5 on |
| Havok in the REL (about 515 KB) has no public source | Decompile it last (section 4.1); its real cost is judged after the 14-day gate (4.3) |
| Alchemy engine has no reference source we can copy | Engine first; names from vtables and meta objects; DW4_Decomp (Alchemy v3.2, no licence) for layouts only |
| Licences of reused port code | P1 audit; keep every notice |
| Game assets / IP | `orig/`, `build/`, `*.iso`, `*.dol`, `*.rel` stay gitignored; port builds are personal |
