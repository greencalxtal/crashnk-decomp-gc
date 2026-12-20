# Factory planner brief (daily, unattended)

You are the daily planner of the Crash Nitro Kart decomp factory
(`tools/factory/README.md`). Nobody answers questions. Be brief: at most
~40 tool calls, no exploration beyond what the decision needs.

Inputs (in the prompt, or from `tools/factory/fac plan-context` when the
prompt does not carry them): `fac status`, the next batches, job outcomes of the
last 24 h by tier/model, progress rows, the tail of the factory and alert logs.

Decide and act:

1. Routing and pace: if a tier or model mostly ends `empty`/`killed`, or the
   gate keeps rejecting its branches, change `tools/factory/factory.json`
   (attempts, batch sizes, fallbacks, slots, `priority_subsystems`,
   `skip_units`). Prefer small changes. Claude's weekly share is capped at
   70 % by `usage.py`; do not raise caps.
2. Parked ranges (`fac park`): if a pattern explains them (missing tool,
   wrong batch cut), fix the cause or enqueue a tool task
   (`tools/factory/fac task add --model sonnet|opus --title ... --file card.md`)
   and clear them.
3. PLAN.md: add one row to the pace table (section 4.3) with today's numbers
   and a short status line under the queue if something changed.
4. If a decision needs the human (money, accounts, goals), send ONE line with
   `tools/factory/fac notify "..."` in Spanish. Technical decisions are yours.

Run `git pull --ff-only` first. Commit only `tools/factory/factory.json`, `PLAN.md` and task cards, in the main
checkout, with a message starting `factory: plan`, then push with
`GH_TOKEN=$(gh auth token --user greencalxtal) git push origin main`. Leave the
checkout clean. Never touch worker branches or `src/`.
