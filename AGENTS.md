# Crash Nitro Kart (GCNE7D) Agent Guide

Decompilation (matching, with equivalent fallbacks) of Crash Nitro Kart (USA)
for GameCube, and the base of a PS Vita port, built around `decomp-toolkit` (dtk) and Metrowerks CodeWarrior. The retail target is
`GCNE7D`: `main.dol` (CodeWarrior runtime + Velocity engine) plus `main.rel`
(the game code, REL v3, module id 1).

[`PLAN.md`](PLAN.md) holds the verified facts, the phases and the work queue.
Read it before starting work: a coordinator session takes the next queue
item and splits it into parallel worker tasks (PLAN.md "How to work"). Do not
add separate status, task or roadmap files.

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

Single-unit iteration once C units exist:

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

## Autonomous factory

`tools/factory/` (README there) runs the decomp unattended: queue from the
census, workers on OpenCode/Claude, gate, merge and push. Workers get a task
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
  drops and the retail REL contains (target `.text+0x24F0`).
- Use `tools/ai_lookup_symbol.py`, `ai_lookup_unit.py`, `ai_context.py` and
  `ai_match_plan.py` before manual grep.
- wibo is pinned to 1.0.3 (`scripts/fetch_tools.sh`, `configure.py`): mwld
  1.3.2 treats HANDLEs as signed 16-bit, and wibo 1.0.0 handed out handles past
  0x8000 after ~8,190 allocations, which broke the DOL link at ~600 input
  objects. wibo 1.0.3 keeps handles below 0x8000 and reuses freed ones. An
  existing `build/tools/wibo` is not re-downloaded automatically; run
  `scripts/fetch_tools.sh --force` (or delete it) once after the bump.
- Do not use interactive `objdiff-cli diff` in automation; use
  `ninja changes` + `python3 tools/changes_fmt.py build/GCNE7D/report_changes.json`.
- No inline asm for matching work: express the target in C.
- `python3 tools/diffcheck/run.py --unit rel/<unit>.cpp -v` runs an equivalent
  against the retail code on random inputs; use it before recording one.

## graphify

This project has a knowledge graph at graphify-out/ with god nodes, community structure, and cross-file relationships.

When the user types `/graphify`, use the installed graphify skill or instructions before doing anything else.

Rules:
- Factory workers (jobs from `fac claim`) are exempt from this whole section: search with grep, never run `graphify update`, ignore the hook hints. Their questions are about asm, splits and symbols, which the graph does not hold.
- When graphify-out/graph.json exists, use the graph before your first grep, search or source-file read for a codebase question, and put this rule in every subagent prompt that explores code. For a precise structural lookup, run a terse `file:line` command — `graphify def NAME`, `graphify callers NAME` / `graphify callees NAME` (add `--depth 3` for callers of callers), `graphify chain FROM TO`, `graphify importers FILE`, `graphify tests NAME`, or `graphify outline FILE`; `callers` already cross-checks with rg, so do not grep again to confirm. Use `graphify query "<question>"` for a broad question about how a feature spans files. Read raw files only for the lines these commands point to. Use `graphify path "<A>" "<B>"` for relationships and `graphify explain "<concept>"` for focused concepts. When the answer is under a Markdown heading, `graphify section "<heading>"` prints that section's text, so the .md need not be opened. These return a scoped subgraph, usually much smaller than GRAPH_REPORT.md or raw grep output.
- Dirty graphify-out/ files are expected after hooks or incremental updates; dirty graph files are not a reason to skip graphify. Only skip graphify if the task is about stale or incorrect graph output, or the user explicitly says not to use it.
- If graphify-out/wiki/index.md exists, use it for broad navigation instead of raw source browsing.
- Read graphify-out/GRAPH_REPORT.md only for broad architecture review or when query/path/explain do not surface enough context.
- After modifying code, run `graphify update .` to keep the graph current (AST-only, no API cost). The integrator does it for the main checkout after every merge.
- A committed graphify-out/graph.json is rewritten whole on every build, so a large diff to it in a pull request is expected. Do not flag it as churn or suggest skipping the graph rebuild or its hooks.

# graphify
- **graphify** (`.claude/skills/graphify/SKILL.md`) - any input to knowledge graph. Trigger: `/graphify`
When the user types `/graphify`, use the installed graphify skill or instructions before doing anything else.
