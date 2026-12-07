# RULES.md

**Fixed, non-negotiable rules for every agent and every session in this repository.**
Do not override, soften, or reinterpret these rules unless the user explicitly updates this file.

## 1. Language (Strict)

- **English only everywhere.** All agent responses to the user, commit messages, PRs, task rows, `PLAN.md`, `TASKS.md`, `docs/`, code comments, and log notes **must be written in English**.
- The user may write prompts in Spanish or another language; **always reply in English**, concise and direct.

## 2. Intellectual Property & Binary Hygiene

- **Never commit copyrighted game bytes.** `orig/`, `build/`, `*.dol`, `*.rel`, `*.iso`, `*.nkit.iso`, `*.gfc`, `*.gob` must remain in `.gitignore`.
- Store only reproducible extraction/setup scripts, hashes (`sha1`/`sha256`), offsets, and clean-room source code or disassembly metadata.

## 3. Evidence Before "Done"

- **No evidence, no `done`.** Every task row in `TASKS.md` has a literal `done when` condition. Only mark a task `done` after running the exact verification commands (`ninja`, `ninja progress`, `ninja changes`, `sha1sum`, etc.) and observing the required output.
- Never extrapolate, estimate, or report unrun checks as passing.

## 4. Matching & Reverse Engineering Discipline

- **No inline assembly** for matching C/C++ work: express the target behavior in C/C++.
- **Never guess compiler flags or linker layout blindly.** Confirm with `ai_flag_sweep.py`, seed functions, and section/relocation diffs.
- Keep `RULES.md`, `AGENTS.md`, `PLAN.md`, `TASKS.md`, and `docs/STATUS.md` in their strict roles (do not mix daily task churn into `PLAN.md` or `RULES.md`).

## 5. Git & Workspace Hygiene

- **Always commit (or cleanly revert) before ending an executor turn**, even if a task is incomplete (`WIP <id>: <what is done, what remains>`).
- Stage only the files you touched (`git add <paths>`). Never `git add -A` or `git add .` blindly.
- Never `git push --force` and never rewrite shared history.
- Committing and pushing to `origin` (this repository) is authorized without asking for explicit approval. Never push to external/third-party remotes or open external PRs without asking.
- Keep commits small, atomic, and prefixed with the task ID when applicable (`T3: ...` or `WIP T3: ...`).

## 6. Autonomy, Context & Safety Boundaries

- If a task does not fit within ~30 tool calls, stop early, commit WIP, split the remaining work into smaller `TASKS.md` rows via `scripts/board.py add`, and report what was completed.
- Check `build/loop/PAUSE` before starting autonomous work; if present, stop immediately and make no changes.
- **Interactive context hygiene:** Keep one chat per subsystem/milestone. After a clean commit + `TASKS.md`/`docs/STATUS.md` update (or after ~2–3 compactions), recommend starting a fresh chat so the next session loads clean state from disk instead of stale chat history. A fresh chat begins with `python3 scripts/board.py brief` (see `docs/AGENT_LOOP.md`).
