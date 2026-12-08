# Harness archive (retired agentic workflow)

Reference copy of the agentic-workflow harness used during early F0–F2 work
(board lanes, task leases, inbox handoffs). Retired in favour of the plain
`AGENTS.md` + `PLAN.md` workflow; kept here so the conventions and scripts stay
recoverable.

Source: branch `greencalxtal/Mejoras-para-workflow-agéntico`
(last harness commit `ea487f6`, "docs: add context-hygiene rule and board.py
brief handoff"). Files are copied verbatim from that tree; paths were flattened
into this folder:

| archived file | original path |
|---|---|
| `RULES.md`, `TASKS.md`, `INBOX.md`, `AGENT_LOOP.md` | repo root / `docs/AGENT_LOOP.md` |
| `agents/executor.md`, `agents/planner.md` | `.opencode/agents/` |
| `scripts/board.py`, `scripts/inbox.py`, `scripts/step.sh` | `scripts/` |

Notes:

- The archived `CLAUDE.md` (a pointer to `RULES.md` and `AGENTS.md`) was
  removed in `14fee66`.
- `scripts/board.py` manipulates `TASKS.md` in the repository root via relative
  paths; the archived copy is a record, not a runnable tool.
- `TASKS.md` rows are historical: T1/T2 are done on `main` (byte-exact DOL and
  REL), T3–T6 continue under the current workflow and are tracked in `PLAN.md`
  and `docs/STATUS.md`.
- Do not resurrect these files at the repository root; copy them out of this
  folder if a workflow experiment needs them again.
