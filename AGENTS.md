# Crash Nitro Kart (GCNE7D) Agent Guide

Matching decompilation of Crash Nitro Kart (USA) for GameCube, built around
`decomp-toolkit` (dtk) and Metrowerks CodeWarrior. The retail target is
`GCNE7D`: `main.dol` (CodeWarrior runtime + Velocity engine) plus `main.rel`
(the game code, REL v3, module id 1).

**Read [`RULES.md`](RULES.md) first.** It contains the fixed, non-negotiable rules
(including **English-only** for all replies, commits, tasks, and docs).

## Document map

| File | Purpose | Churn |
| --- | --- | --- |
| [`RULES.md`](RULES.md) | Fixed invariants (language, IP hygiene, evidence, git) | Rare |
| [`AGENTS.md`](AGENTS.md) | Build/verify commands, repo map, target pitfalls | Low |
| [`PLAN.md`](PLAN.md) | Strategic blueprint: verified binary facts, decisions, phases | Low |
| [`TASKS.md`](TASKS.md) | Live tactical board (edited **only** via `scripts/board.py`) | High |
| [`docs/STATUS.md`](docs/STATUS.md) | Current verified hashes, toolchain, baseline findings | Medium |
| [`INBOX.md`](INBOX.md) | Human-to-loop order channel (`scripts/inbox.py`) | As needed |
| [`docs/AGENT_LOOP.md`](docs/AGENT_LOOP.md) | Autonomous planner/executor loop and lane routing | Low |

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
```

## Reverse engineering & matching workflow

- **Understanding & naming (REA MCP):** When a Ghidra/disassembler session is active,
  prefer **REA MCP** (`rea_*` tools: `procedure_assembly`, `inspect_native_api`,
  `inspect_native_data_type`, `trace_call_path`, `define_native_data_types`,
  `set_address_name`, `set_comment`) for struct recovery, xref tracing, and
  persisting symbols. Note: `tools/ai_ghidra.py` is unconfigured legacy scaffolding
  from `crashwoc-vita` (`CRASHWOC_GHIDRA_*` / `analyzeHeadless.bat`).
- **Exact matching verification:** Always confirm final instruction/byte matching with
  `ninja`, `objdiff-cli`, `ninja changes` + `tools/changes_fmt.py`, and retail SHA-1s.
- **Task board:** Use `scripts/board.py` for all `TASKS.md` edits; never hand-edit table rows.

## Generated files (do not hand-edit)

- `build.ninja`, `objdiff.json`, `compile_commands.json`
- `config/GCNE7D/config.generated.yml`, `config/GCNE7D/splits.generated.txt`
- everything under `build/`

Edit `configure.py`, `config/GCNE7D/config.yml`, `splits.txt` or `symbols.txt`,
then rerun `python3 configure.py`.

## Repo map

- `config/GCNE7D/`: `config.yml`, `splits.txt`, `symbols.txt`, `build.sha1`, `module_ldscript.tpl`
- `configure.py`: compiler/linker flags, object matching status
- `tools/`: dtk-template build helpers plus `ai_*.py` agent tooling
- `scripts/`: `extract_iso.py`, `fetch_tools.sh`, `board.py`, `inbox.py`, `step.sh`
- `.opencode/agents/`: `planner.md` and `executor.md`
- `asm/pad_sections.s`: section-index padding for the REL (see below)
- `orig/GCNE7D/files.txt`: full file table of the image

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
- Do not use interactive `objdiff-cli diff` in automation; use
  `ninja changes` + `python3 tools/changes_fmt.py build/GCNE7D/report_changes.json`.
- No inline asm for matching work: express the target in C.
