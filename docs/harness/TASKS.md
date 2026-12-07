# TASKS.md

Tactical execution board for `GCNE7D`.
**Agents must read and edit this table only through `scripts/board.py`** so rows never become malformed.

## Lanes

- **`offline`** — C/C++ matching, compiler/flag sweeps, build/split scripts.
- **`decomp`** — REA MCP / Ghidra analysis, symbol/struct recovery, PS2 reference transfer.
- **`device`** — Console/emulator testing (if applicable).
- **`docs`** — `PLAN.md`, `docs/STATUS.md`, `docs/TOOLCHAIN.md`, `docs/SYMBOLS.md`.

## States

- `ready` — Available for an executor to claim via `scripts/board.py take`.
- `doing` — Currently leased by an executor (45 min default lease).
- `held` — Owned by the human; never taken or reaped by executors.
- `blocked` — Waiting on a dependency or human decision (see below).
- `done` — Verified against its literal `done when` condition with recorded evidence.

| id | lane | task | done when | state |
| --- | --- | --- | --- | --- |
| T1 | offline | F0 Bootstrap: ISO extraction, toolchain install, dtk scaffold, 100% splits | `scripts/extract_iso.py` validates retail SHA-1s and `ninja` builds `report.json` | done |
| T2 | offline | F1 Baseline: byte-exact `main.dol` and `main.rel` matching retail SHA-1s | `ninja baseline` green; both DOL and REL SHA-1s match `config/GCNE7D/build.sha1` | done |
| T3 | offline | F2 Compiler sweep: disambiguate `mwcc` 1.3.2–2.7 on DOL/REL seed functions | `docs/TOOLCHAIN.md` records exact winning `mwcc` version/flags and at least one non-trivial C function matches 100% | ready |
| T4 | decomp | F3 Symbolization: expand string/xref naming (`ig*`/`vv*`/asserts) and vtable/RTTI pass | `symbols.txt` updated with verified candidates, `docs/SYMBOLS.md` updated, and `ninja` builds cleanly | ready |
| T5 | decomp | F3 PS2 transfer: map high-value `ig*` and game symbols/structs from `cnk-decomp` into `include/` and `symbols.txt` | Recovered headers compile cleanly in `ninja` and `docs/SYMBOLS.md` attributes PS2-derived names | ready |
| T6 | docs | Keep `docs/STATUS.md` and `PLAN.md` aligned after F2/F3 milestones | `docs/STATUS.md` reflects current match %, symbol count, and locked toolchain version | ready |

## Blocked on you

- None currently.
