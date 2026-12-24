# Crash Nitro Kart (GCNE7D) Agent Guide

Decompilation (matching, with equivalent fallbacks) of Crash Nitro Kart (USA)
for GameCube, and the base of a PS Vita port, built around `decomp-toolkit` (dtk) and Metrowerks CodeWarrior. The retail target is
`GCNE7D`: `main.dol` (CodeWarrior runtime + Velocity engine) plus `main.rel`
(the game code, REL v3, module id 1).

[`PLAN.md`](PLAN.md) holds the verified facts, the phases and the work queue.
The factory ("Autonomous factory" below) is the default way of working. Read
`PLAN.md` before you coordinate work by hand (its "How to work"). Do not add
separate status, task or roadmap files.

## Build and verify

Requires the GameCube image (`orig/GCNE7D/sys/main.dol` + `main.rel`, extracted
by `scripts/extract_iso.py`) and the toolchain in `build/` (`scripts/fetch_tools.sh`).

```sh
python3 scripts/extract_iso.py     # ISO -> orig/GCNE7D/sys/{main.dol,main.rel}
scripts/fetch_tools.sh            # dtk, binutils, compilers, wibo, objdiff-cli
python3 configure.py              # writes build.ninja, objdiff.json, compile_commands.json
ninja                            # build + hash check + report.json + progress
ninja progress                   # print progress from build/GCNE7D/report.json
ninja baseline                   # save build/GCNE7D/baseline.json
ninja changes                    # compare report.json against baseline
```

Single-unit iteration:

```sh
ninja build/GCNE7D/src/<unit>.o
ninja build/GCNE7D/src/<unit>.ctx
python3 tools/ai_lookup_unit.py <unit>
python3 tools/ai_context.py <symbol>
python3 tools/draft_unit.py <unit>   # m2c drafts, docs/PIPELINE.md
```

## Generated files (do not hand-edit)

- `build.ninja`, `objdiff.json`, `compile_commands.json`
- `config/GCNE7D/config.generated.yml`, `config/GCNE7D/splits.generated.txt`
- everything under `build/`

Edit `configure.py`, `config/GCNE7D/config.yml`, `splits.txt` or `symbols.txt`,
then rerun `python3 configure.py`.

## Repo map

- `config/GCNE7D/config.yml`: dtk input (modules, hashes, reloc overrides)
- `config/GCNE7D/splits.txt`: unit/section ownership (REL: `splits_rel.txt`,
  whose `auto/` entries come from `tools/carve_rel.py`; map in
  `docs/SUBSYSTEMS.md`)
- `config/GCNE7D/symbols.txt`: symbol names and addresses
- `config/GCNE7D/twins.txt`: copies of solved functions, written by
  `tools/find_twins.py --apply` from `src/rel/twins/*.tpl` (`docs/PIPELINE.md`)
- `config/GCNE7D/build.sha1`: expected hashes of `main.dol` and `main_rel.rel`
- `configure.py`: compiler/linker flags, object matching status
- `tools/`: dtk-template build helpers plus agent tooling
- `scripts/extract_iso.py`, `scripts/fetch_tools.sh`: reproducible setup
- `port/`: native port scaffold (CMake, `-DPORT`, trap stubs; `port/README.md`),
  separate from the GameCube build
- `asm/pad_sections.s`: section-index padding for the REL (see below)
- `orig/GCNE7D/files.txt`: full file table of the image

## Instruction files

- `AGENTS.md` is the single source of truth for repo guidance. Do not add a
  root `CLAUDE.md`: Claude Code 2.1+ reads `AGENTS.md` when `CLAUDE.md` is absent.
- If a tool requires `CLAUDE.md`, make it a one-line `@AGENTS.md` import, never a copy.

## Outside contributors

If `origin` is not `greencalxtal/crashnk-decomp-gc`, or your user is not its
maintainer, follow "With an AI assistant" in [`CONTRIBUTING.md`](CONTRIBUTING.md) instead
of the next section: work on a branch of the fork and finish with a pull
request. Do not run `fac claim`, `finish`, `next`, `submit` or `integrate`, and
never push to `main`.

## Autonomous factory

`tools/factory/` (README there) runs the decomp: queue from the census, Claude
subagents started by a Claude Desktop session or the scheduled task
`cnk-decomp-loop`, gate, merge and push. Workers get a task
card and `tools/factory/brief/worker.md`; they do not read `PLAN.md` or
`docs/EQUIVALENT.md` whole (grep them). Check `tools/factory/fac status`
before starting manual work on a range.

Finished, verified work is committed and goes to `main` without asking: commit it
on a branch and run `tools/factory/fac submit <branch>`. That starts the gate,
merges, pushes and deletes the branch (`fac status` shows what entered and when).
Docs or tools only: a direct push to `main` is fine. Never force-push.

# Compact instructions

Keep: the task or card, the files and units touched, the best objdiff score
and the attempts already tried, open errors, and the next step. Drop: build
logs, file dumps, assembly listings already acted on.

## Repo-specific notes

- **Never commit game bytes.** `orig/`, `build/`, `*.dol`, `*.rel`, `*.iso`,
  `*.gfc`, `*.gob` are gitignored.
- `main.dol` matches the retail hash with `mwld GC/1.3.2`; `main.rel` needs
  `mwld GC/2.7` (1.3.2 cannot link more than ~1170 objects). This is configured
  per module with `linker_version_by_module` in `configure.py`.
- The REL ELF needs `.text` at section index 3 to line up with the retail REL
  section table; `asm/pad_sections.s` + `config/GCNE7D/module_ldscript.tpl`
  provide two empty pad sections for that.
- `add_relocations` in `config.yml` recreates two HA/LO relocations that dtk
  drops and the retail REL contains (target `dtk_pad2+0x24F0`, REL section 2).
- Use `tools/ai_lookup_symbol.py`, `ai_lookup_unit.py`, `ai_context.py` and
  `ai_match_plan.py` before manual grep.
- wibo is pinned to 1.0.3 (`scripts/fetch_tools.sh`, `configure.py`): mwld
  1.3.2 treats HANDLEs as signed 16-bit, and wibo 1.0.0 handed out handles past
  0x8000 after ~8,190 allocations, which broke the DOL link at ~600 input
  objects. wibo 1.0.3 keeps handles below 0x8000 and reuses freed ones. An
  existing `build/tools/wibo` is not re-downloaded automatically; after a pin
  change, run `scripts/fetch_tools.sh --force`.
- Do not use interactive `objdiff-cli diff` in automation; use
  `ninja changes` + `python3 tools/changes_fmt.py build/GCNE7D/report_changes.json`.
- No inline asm for matching work: express the target in C.
- `python3 tools/diffcheck/run.py --unit rel/<unit>.cpp -v` runs an equivalent
  against the retail code on random inputs; use it before recording one.
