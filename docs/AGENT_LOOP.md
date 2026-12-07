# Autonomous Agent Loop

Three roles, one board (`TASKS.md`), one inbox (`INBOX.md`).

## Roles & Model Routing

1. **Planner** (`.opencode/agents/planner.md`, `anthropic/claude-opus-5-5`; fallback `opencode-go/qwen3.8-flash`):
   - Read-only on source code. Edits only `TASKS.md`, `PLAN.md`, and `build/loop/planner.log`.
   - Reviews `report.json` / summaries, marks verified rows `done`, splits oversized tasks, and keeps `offline`/`decomp` queues stocked from `PLAN.md`.
2. **Offline / Docs Executor** (`.opencode/agents/executor.md`, `opencode-go/deepseek-v4.1-flash`):
   - Claims **one** `ready` row from `offline,docs` via `scripts/board.py take`.
   - Executes builds, sweeps, and C matching, verifies against `done when`, and commits (even WIP) before exiting.
3. **Decomp Executor** (`scripts/step.sh exec-decomp`, `anthropic/claude-opus-5-5`; fallback `opencode-go/glm-5.3`):
   - Claims **one** `ready` row from `decomp` for Ghidra / REA MCP analysis, struct recovery, and symbolization.

## Running Manually

```sh
python3 scripts/inbox.py
scripts/step.sh plan
scripts/step.sh exec-offline
scripts/step.sh exec-decomp
python3 scripts/board.py list
python3 scripts/board.py brief
```

## Interactive Sessions (Human in the Chat)

The loop already rotates context for free: every `scripts/step.sh` step is a fresh
`opencode run` process. A human chat is the only long-lived context in the system, so
rotate it on purpose:

- **One chat per milestone.** New subsystem, new phase, or a change of lane → new chat.
- **Rotate after a clean commit** plus a `TASKS.md` / `docs/STATUS.md` update, after
  ~2–3 compactions, or as soon as the chat's idea of the board stops matching
  `python3 scripts/board.py list`.
- **Never hand-write the handoff.** A new chat resumes from disk with
  `python3 scripts/board.py brief` (branch, HEAD, tree state, pause flag, first `ready`
  row per lane, last executor notes), then `RULES.md` + `AGENTS.md`.

No script in this repository can close or restart a chat: that is a client action. What
*is* automated is the handoff (`board.py brief`) and the loop's own rotation; `RULES.md`
§6 keeps the human side honest.

## Steering & Pausing

- **Pause:** `touch build/loop/PAUSE` (or write `pause` in `INBOX.md`).
- **Resume:** `rm build/loop/PAUSE` (or write `resume` in `INBOX.md`).
- **Logs:** `build/loop/planner.log`, `build/loop/executor.log`, `build/loop/inbox.log`.
