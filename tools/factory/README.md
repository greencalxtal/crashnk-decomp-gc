# Decomp factory

Unattended pipeline that keeps the decomp moving without a coordinator
session: a deterministic loop finds work, hands it to the cheapest model that
can do it, validates, merges and pushes. LLMs only write C.

```
queue (census + repo state) -> lease -> task card -> worker -> gate -> merge -> push
                                     ^                          |
                                     +-- fix / conflict jobs ---+   alerts -> Orca chat
```

## Pieces

| File | Role |
|---|---|
| `workqueue.py` | Pending functions (symbols, splits, `configure.py` states) grouped into contiguous batches of ~6 KB, ranked by census class (hot > cold > never), CPU samples and `priority_subsystems`. Recomputed from the repo every time. |
| `card.py`, `brief/worker.md` | Task card (functions, hints, earlier attempts, gate log) and the worker rules. Workers never read PLAN.md or EQUIVALENT.md whole. |
| `workers.py` | Slots = persistent worktrees in `~/orca/workspaces/crashnk-decomp-gc/fac-*`, one branch `factory/j<id>` per job from `origin/main`. Launches `opencode run` or headless `claude -p` (lean: project settings only, no MCP). |
| `daemon.py` | Loop every 60 s: reap, watchdog (time budget, 25 min without activity), rejected/conflict -> fix job one tier up, start integration, fill slots, daily digest. |
| `integrate.py` | In the main checkout: merge finished branches, gate (both retail hashes, `--non-matching` link, no regressions vs baseline), bisect a failing batch, adopt twins, refresh README, push. |
| `usage.py` | Claude plan budget from the `rate_limit_event` of headless runs (`five_hour` / `seven_day` utilisation). Claude jobs only while the week is under its paced share of 70 % and the 5 h window under 80 %. |
| `notify.py` | Alerts to the Orca chat "CNK factory alerts" (OpenCode, free model) and `alerts.log`. |
| `hooks/guard.py` | PreToolUse hook (`.claude/settings.json`): refuses whole reads of EQUIVALENT.md and large screenshots. |
| `factory.json` | Tunables: slots, batch size, class weights, tiers, fallbacks, budget, integration cadence. |

## Model ladder (`factory.json` `tiers`)

Each range escalates after its attempts at a tier are used up:
`opencode/muse-ember-1.1-free` (x2) -> `opencode-go/deepseek-v4.1-flash`
-> Claude Sonnet -> Claude Opus (hot code only). A model that hits its usage
limit cools down (6 h) and its `provider_fallback` models take over; that is
not counted as an attempt. A range with no tier left is parked
(`fac park`).

## Use

```sh
tools/factory/fac status          # running jobs, counts, Claude usage, last integration
tools/factory/fac queue 20        # next batches
tools/factory/fac run --dry-run   # what would start now
tools/factory/fac log [JOB] -f    # loop log or one worker's log
tools/factory/fac usage           # fresh Claude plan reading
tools/factory/fac park [--clear KEY|all]
systemctl --user {start,stop,status} cnk-factory   # the loop (tools/factory/cnk-factory.service)
```

State (db, logs, cards) lives in `~/.local/state/cnk-factory/`, outside the
repo. The census input is `config/GCNE7D/census.tsv` (names, class, samples;
refresh with `fac census-import <census out>/functions.tsv`).
