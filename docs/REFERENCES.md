# Reference resources (decomp.wiki GC/Wii analysis)

Analysis of [Decompedia — GameCube & Wii](https://decomp.wiki/platforms/gamecube-wii)
and what each resource means for this project. Updated 2026-12-07.

## Already in use

- [decomp-toolkit](https://github.com/encounter/decomp-toolkit) — our split
  and symbol workflow (dtk 1.9.1).
- [objdiff](https://github.com/encounter/objdiff) — report.json / unit diffing;
  also the report format [decomp.fun](https://decomp.fun) reads from CI.

## High-value transfer sources

| resource | what it gives us | action |
|---|---|---|
| [doldecomp/dolsdk2001](https://github.com/doldecomp/dolsdk2001), [dolsdk2004](https://github.com/doldecomp/dolsdk2004) | C source + symbols for Dolphin SDK libraries (OS, DVD, GX, MTX, PAD, CARD, EXI, VI…). GCNE7D (Nov 2003) sits between both releases; many SDK functions are byte-stable across versions. | Compare our SDK object code against both versions function by function; import matching objects/names wholesale. This could cover a large share of the 22k functions (SDK + MetroTRK + MSL) without writing them from scratch. |
| [doldecomp/mweppc](https://github.com/doldecomp/mweppc) | A decompilation of the Metrowerks CodeWarrior toolchain (mwcc/mwld). | Use to confirm F2 findings from source: the 2.5/2.6/2.7 ".comment version byte" tie, the by-value struct hidden-pointer ABI, the `-O4,p` pipelining. Understanding the scheduler helps finish the partial seeds (fn_800D23C4, fn_801A60C0). |
| [doldecomp/mkdd](https://github.com/doldecomp/mkdd) (Mario Kart: Double Dash!!, GC, 2003, 47.9 %) | Same era, same console, same SDK + MSL versions, racing genre. | Reference for conventions, CMake/ninja layout, and SDK/MSL object extraction done in a similar repo. Their splits.txt/symbols.txt conventions for SDK objects are directly reusable. |
| [DW4_Decomp](https://github.com/crashbashash/DW4_Decomp), [dw4-gc](https://github.com/ivanno4317/dw4-gc) (Digimon World 4) | The closest engine source: Intrinsic Alchemy v3.2 (ours is v3.0). Class layouts, method names and code structure of `ig*`; its `igArenaMemoryPool` took our arena units from 38-86 % to 69-100 %. | Look up layouts, names and structure, then write our own code: `src/` and `data/` of DW4_Decomp grant **no licence**, so do not paste them. Check every offset against our asm: the versions differ (the chunk header has `words:3, size:20` here, `words:4, size:19` there). |
| [doldecomp/decomp-training](https://github.com/doldecomp/decomp-training) | Step-by-step building of a GC executable for analysis. | Onboarding material only. |

## Tools worth adding

- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter):
  automated source-form permutation to find matches. Directly useful for the
  partial seeds stuck on register-allocation ties (ronda 5 report, section c).
- [decomp.me](https://decomp.me): scratch compilation against MWCC versions
  with presets; good for hand-solving one function collaboratively.
- [m2c](https://github.com/matt-kempster/m2c) / [Ghidra +
  Ghidra-GameCube-Loader](https://github.com/doldecomp/Ghidra-GameCube-Loader):
  decompilers; useful for first-draft C of game logic, not for matching.

## Wiki pages that are link hubs only

The wiki pages for GC/Wii, [Dolphin/Revolution
SDK](https://decomp.wiki/libraries/dolphin-sdk) and
[MWCC](https://decomp.wiki/compilers/MWCC) contain component lists and
PS2-focused lore, not reusable material for us. Two exceptions worth noting:

- MWCC page documents the **interprocedural optimization** pattern: `static`
  functions allow cross-call register reuse within a unit. If a retail
  function matches everywhere except call-site argument reloads, try making
  the callee `static` (same translation unit).
- MWCC GC/Wii debug info: DWARF 1 before 3.0, DWARF 2 from 3.0 — irrelevant
  for GCNE7D (no debug sections), but useful if a demo/prototype ever
  surfaces with debug info.

## Progress hub status

- [decomp.dev](https://decomp.dev) — **sunsetting** (index closed to new
  projects, Oct 2026). Do not plan around it.
- [decomp.fun](https://decomp.fun) — successor; progress is read from each
  project's own GitHub Actions objdiff reports on the default branch. To list
  GCNE7D: CI workflow that uploads `build/GCNE7D/report.json` as an artifact
  (needs the ISO via secret), then paste the repo at `/submit/`.
  JSON API for scripts: `/<owner>/<repo>/history.json`,
  `/<owner>/<repo>/<build>/units.json`.

## Not applicable to GCNE7D

- EGG, NintendoWare (NW4R), JSystem, MusyX — engine libraries of other
  GC/Wii games. GCNE7D uses Intrinsic Alchemy v3.0 + CRI Sofdec/ADX + custom
  Velocity engine; none of these transfer. For Alchemy itself see DW4_Decomp
  above.

## dtk-template adoption status

`configure.py` and the repo layout already derive from
[dtk-template](https://github.com/encounter/dtk-template). Items adopted or
pending from the template after the 2026-12-07 review:

| item | status |
|---|---|
| `.github/workflows/build.yml` (report artifact for decomp.fun) | **adopted** (needs private `crashnk-decomp-orig` repo + `GH_PAT` secret) |
| `.comment` section doc | **adopted** — see `docs/TOOLCHAIN.md` "Ronda 5" addendum: our compilers emit `.comment` version 10 (1.3.2–2.6) / 11 (2.7) / 15 (3.0a5); the version byte is metadata only, retail DOL/REL carry none, so the {2.5,2.6,2.7} code tie stands |
| Common BSS (`docs/common_bss.md`) | **pending** — before writing REL game C units, check whether GCNE7D uses common `.bss` (missing section symbols in `.bss`, XREFs from early `.text` to late `.bss`) and mark those regions `common` in `splits.txt`; we link the REL with `mwld GC/2.7` so the ≤2.6 inflation bug does not apply |
| `mw_comment_version` config knob | not needed (split objects carry no `.comment`; `mwld` keeps current behavior) |
| sjiswrap | not needed (`shift_jis = false`) |
- DS/3DS/Wii-U specific tools and SDK components (WPAD, NAND, NWC24…).
