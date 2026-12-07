# PLAN — Matching Decompilation of Crash Nitro Kart (GameCube, `GCNE7D`)

Strategic blueprint for `GCNE7D`. Method adapted from `crashwoc-vita`
(`greencalxtal/crashwoc-decomp-gc`, branch `vita-port`): reproducible **dtk**
project, measurable matching build, agent tooling, and phased execution.
This repo is the GameCube leg; the PS Vita port is a later phase reusing the
`ppc2c` pipeline.

**Tactical tasks live in [`TASKS.md`](TASKS.md)**, not here. Current hashes and
baseline findings live in [`docs/STATUS.md`](docs/STATUS.md).

- Source disc: user's original copy at
  `/mnt/linux_games/roms/gamecube/Crash Nitro Kart (USA)/Crash Nitro Kart (USA).nkit.iso`.
  **Never** commit any game bytes (`orig/` is in `.gitignore`).

---

## 1. Verified Facts (Reconnaissance 2026-12-07)

### 1.1 Disc Image

| Field | Value |
| --- | --- |
| File | `Crash Nitro Kart (USA).nkit.iso` (1,442,787,328 B) |
| Game ID | `GCNE7D` (valid GCM header at `0x0`; `.nkit.iso` filename is misleading) |
| Boot DOL | offset `0x1EC00`, size `0x22C260` (2,277,984 B) |
| FST | offset `0x24AF00`, `6,358` entries of 12 B, string table at `0x25D908` |
| `main.dol` SHA-1 | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` |
| `main.rel` SHA-1 | `4a1c8e528035f18103d27bf77ce25026c8748e25` |

The image is a scrubbed NKit ISO, but **file contents are intact** and the FST
uses a custom layout:

- 12 B entry: `word0 = name_offset | (is_dir << 24)`, `word1 = absolute offset in image` (files only), `word2 = size` (files) or exclusive end index (dirs).
- Root = entry 0 (`word2` = entry count).
- `main.rel` is at offset `0x4B16764`, size `0x438308`.
- `velocity-gcn.dol` (offset `0xE1ACA34`) is **byte-identical** to the boot DOL (same SHA-1).

### 1.2 Executables

| Module | Format | Compiler | `.text` | Notes |
| --- | --- | --- | --- | --- |
| `main.dol` | DOL, entry `0x80005324` | Metrowerks CodeWarrior (TRK) | `0x1E0798` @ `0x80005980` | CW runtime + `Velocity` engine; `ig*` strings with function names and errors |
| `main.rel` | REL v3, module id 1, 22 sections | Metrowerks CodeWarrior | `0x2F3170` (3.1 MB) | Game code; `.rodata` contains type names (`igBoolMetaField`, ...) |

- `main.str` contains `c:\velocity-build\temp.plf` -> **Velocity/Alchemy** build.
- `dtk dol split` produces **22,049 functions**, 1,285 objects (78 DOL + 1,207 REL). Use **dtk v1.9.1** (`rel merge` in 1.8.4 crashes).
- Symbol recovery sources: 584 `ig*` strings in DOL and ~2,096 strings in REL. No DWARF or symbol map exists; names are recovered via string xrefs, vtables/RTTI, REL tables, and comparison with the PS2 decomp.

### 1.3 Useful External References

- `YacaloX-Studios/cnk-decomp` (PS2): docs for `GFC/GOB`, `IGB v5`, `symbols.csv`, `logic_signatures.h`, `recovered_structs.h`. Same game and engine; useful for names, signatures, structs, and formats (not matching, different CPU/compiler).
- `Cwf1997/crashnitrokart` (Xbox): empty (README only).
- `RayCarrot/CrashNitroKart-GBA-Decomp`: different game (GBA), not applicable.

---

## 2. Goal & Definition of "Done"

1. **Matching build:** `ninja` rebuilds `main.dol` and `main.rel` with **identical retail SHA-1** (first from dtk asm, then incrementally from C).
2. **Coverage:** Functions matched 100% in C with `ninja progress` / `objdiff` as ground truth and `report.json` in CI.
3. **Symbols:** `symbols.txt` with real names (engine, game, libc) and `splits.txt` organized into logical units (not `auto_*`).
4. **PS Vita port:** Later phase reusing `crashwoc-vita` (`ppc2c`, `vita-port` branch, `patches/DECOMP_COMMIT`). Not started until DOL+REL base is stable.

---

## 3. Architectural Decisions

- **D1 — Compiler:** Metrowerks CodeWarrior (not ProDG). Identify exact `mwcc` version via sweep (`compilers_20251118`) on known DOL seed functions (`__start`/`memset`, `igArena*`). Baseline flags: `-O4,p -inline auto -fp hardware -Cpp_exceptions off -RTTI off -fp_contract on -str reuse -enum int -proc gekko`; REL also `-sdata 0 -sdata2 0` (adjust only with evidence).
- **D2 — Symbols:** Layered pipeline: (a) strings/xrefs, (b) REL tables, (c) RTTI/vtables, (d) PS2 decomp name transfer, (e) manual REA MCP / Ghidra review. `symbols.txt` is ground truth.
- **D3 — REL linking:** Built with `mwld GC/2.7` (`1.3.2` fails above ~1,170 objects) + `asm/pad_sections.s` + `module_ldscript.tpl` + `add_relocations` in `config.yml`. Criterion is full retail REL SHA-1, not just `.text`.
- **D4 — Priority order:** Byte-exact DOL + REL baseline from day 1; C matching starts with runtime/libc and engine (`ig*`), then game code.
- **D5 — Repository:** `main` is the working branch; small atomic commits; never commit game assets.

---

## 4. High-Level Phases

- **F0 — Bootstrap (Done):** `scripts/extract_iso.py`, toolchain in `build/` (`dtk` 1.9.1, `gc-wii-binutils` 2.42, `compilers_20251118`, `wibo` 1.0.0, `objdiff-cli` 3.5.1), dtk scaffold, 100% split coverage.
- **F1 — Byte-Exact Baseline (Done):** Both `main.dol` and `main.rel` match retail SHA-1 (`ninja baseline` green).
- **F2 — Compiler & Flag Identification:** Disambiguate `mwcc` 1.3.2–2.7 family (`3.0a*` ruled out) on seed functions; lock version/flags in `configure.py` and `docs/TOOLCHAIN.md`.
- **F3 — Symbolization:** Extract `ig*`/`vv*`/assert strings, analyze vtables/RTTI/REL tables, import PS2 names/structs (recorded in `docs/SYMBOLS.md`), replace `auto_*` with real units. Acceptance: >= 60% named functions, 0 unresolved link symbols, stable `splits.txt`.
- **F4 — Unit Matching:** One function at a time, single-object builds, max 4 iterations without progress before documenting blocker and moving on. Order: `runtime`/libc -> `igArena/igMemory/igObject/igMeta` -> math -> karts/physics/AI -> track/HUD/menus/audio.
- **F5 — CI & Documentation:** GitHub Actions (`ninja` + `report.json`), final `AGENTS.md`, format docs.
- **F6 — PS Vita Port (Future):** `port/` reusing `ppc2c` once F1–F2 are stable and engine+runtime C coverage reaches critical mass.

---

## 5. Risks & Mitigations

| Risk | Mitigation |
| --- | --- |
| Unknown `mwcc` version | Systematic sweep on recognizable CW runtime and `ig*` functions; compare bytes, not intuition |
| REL section/reloc quirks | Solved in F1 (`mwld GC/2.7`, `pad_sections.s`, `add_relocations`); keep regression-tested via `ninja` |
| No symbols or DWARF | Strings + xrefs + PS2 ref + REA MCP; name only with evidence |
| 22k functions | Unit-by-unit and priority-ordered; never random isolated functions |
| Scrubbed NKit ISO | Custom stdlib FST parser validated (§1.1); `files.txt` records offsets/sizes |
| Assets/IP | `orig/`, `build/`, `*.iso`, `*.dol`, `*.rel` strictly gitignored |
