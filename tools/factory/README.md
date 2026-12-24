# Decomp factory

Unattended pipeline that keeps the decomp moving without a coordinator
session: a deterministic loop finds work, hands it to the cheapest model that
can do it, validates, merges and pushes. LLMs only write C.

```
queue (census + repo state) -> lease -> task card -> worker -> gate -> merge -> push
                                     ^                          |
                                     +-- fix / conflict jobs ---+
```

## Pieces

| File | Role |
|---|---|
| `workqueue.py` | Pending functions (symbols, splits, `configure.py` states) grouped into contiguous batches of ~7 KB, ranked by census class (hot > cold > never), CPU samples and `priority_subsystems`. Recomputed from the repo every time. |
| `card.py`, `brief/worker.md` | Task card (functions, hints, earlier attempts, gate log, retail asm up to 60,000 characters, the `unit.py add` line, known declarations of the functions, callees and data and the symbols that have none, the C of the closest solved functions) and the worker rules. Workers never read PLAN.md or EQUIVALENT.md whole. |
| `workers.py` | Slots = persistent worktrees in `~/.local/state/cnk-factory/slots/fac-*`, one branch `factory/j<id>` per job from `origin/main`. `fac claim` only prepares the slot and the card for a subagent; the daemon starts `opencode run` / headless `claude -p` (lean: project settings only, no MCP). |
| `daemon.py` | Loop every 60 s: reap (process gone, time budget, no activity), rejected/conflict -> fix job one tier up, start integration, fill slots, daily digest. |
| `unit.py` | The mechanical half of a worker job: `add` carves and registers units, `done` builds once for all the units given, scores, runs `audit_equiv` and `diffcheck`, writes the EQUIVALENT rows (a function diffcheck finds the same gets a measured reason; the rest need `--reason`) and commits each, `check` runs both final builds. Test: `python3 tools/factory/test_unit.py`. |
| `patterns.py` | What the workers of the last session repeated, next to the session before: calls, characters and seconds per job by kind of command, and the failure lines several jobs share. Read from the transcripts, no tokens. The skill `factory-patterns` turns the top one into a script, card or brief change. |
| `automerge.py` | Resolves the merge conflicts that parallel additions cause in `configure.py`, `symbols*.txt` and `splits*.txt` (splits by unit block and address range, `configure.py` by unit entry). |
| `integrate.py` | In its own worktree `fac-integrate`, detached at `origin/main`: merge finished branches, gate (both retail hashes, `--non-matching` link, no function below its baseline score, compared by address), split a failing batch in halves, adopt twins, refresh README, push, fast-forward the main checkout, then delete the branches that are in main (local and origin). Goes on until no job waits. A verified behaviour fix that lowers the score of a non-matching function needs a `Score-drop: <function> <why>` line in its commit message. Test: `python3 tools/factory/test_integrate.py`. |
| `usage.py` | Claude plan budget from the `rate_limit_event` of headless runs (`five_hour` / `seven_day` utilisation). Claude jobs only while the week is under its paced share of `claude_weekly_cap_pct` and the 5 h window under `claude_five_hour_cap_pct` (60 %). Checked when a job is claimed: running workers finish, so usage can end a few points higher. Test: `python3 tools/factory/test_usage.py`. |
| `notify.py` | Alerts to `<state>/logs/alerts.log`, deduplicated per key. |
| `hooks/guard.py` | PreToolUse hook (`.claude/settings.json`): refuses whole reads of EQUIVALENT.md, large screenshots, the retired daemon, and pushes of build inputs to main outside the train. Test: `python3 tools/factory/hooks/test_guard.py`. |
| `factory.json` | Tunables: slots, batch size, class weights, tiers, fallbacks, budget. |

## Model ladder (`factory.json` `tiers`)

Each range escalates after its attempts at a tier are used up:
`opencode/muse-ember-1.1-free` (x2) -> `opencode-go/deepseek-v4.1-flash`
-> `claude-sonnet-5-6` -> `claude-opus-5-6` (hot code only). Provider failures are not
counted as attempts. A unit that hits a rate limit or a server error (5xx, overloaded)
is retried on the same model after backoff (`provider_retry`: 2, 5, 10 min, 3 retries).
This retry applies only to opencode workers. When the retries are used up the model cools down
(6 h for limits, 20 min for errors) and its `provider_fallback` models take over (muse-ember -> subq-savant
-> deepseek). Claude limits keep the old behaviour: the model cools down at once. When Claude is out of
budget (`usage.claude_allowed`) or its model is cooled, Claude tiers are skipped and the unit keeps going on
the free ladder without an attempt limit. A range with no tier left is parked (`fac park`).

**Routing (Claude first, SubQ Savant free when Claude is out).** `tiers[0]` is `opencode/subq-savant-1.4-free`
(`only_when_claude_out`, no other free model in `provider_fallback`). It takes a unit only while Claude has no budget
(`usage.claude_allowed`) or its models are cooled down; otherwise Claude does the work. The start tier of a batch is deterministic: the first rule of `routing.rules` in `factory.json` whose conditions
all hold (same batch and history, same tier):

| Order | Condition | Start tier |
|---|---|---|
| 1 | an earlier real attempt on the range | `claude-sonnet-5-6`, effort medium |
| 2 | batch >= 4096 B | Sonnet |
| 3 | a function >= 1200 B | Sonnet |
| 4 | hot and batch >= 2048 B | Sonnet |
| 5 | anything else | `claude-haiku-5-5`, CLI default effort (no `--effort` flag) |

The unit then climbs `routing.ladder` (haiku -> sonnet -> opus, opus only for hot code) as each tier's attempts are
used up. A failed gate escalates one step the same way (back to Claude when it has budget again). With Claude out and
SubQ spent or cooled the unit waits, it is not parked; a model that is missing (`Model not found`) cools for 12 h and
the unit skips to the next tier. SubQ keeps the `provider_retry` backoff for rate limits and 5xx. There are 4 Claude slots (`fac-claude1..4`) and 4 free ones; the weekly cap (`budget.claude_weekly_cap_pct`) is what limits throughput.

**Boost.** `boost` in `factory.json` overrides keys of the same name (one level deep; lists are replaced whole) until
its `until` epoch, then the file's normal values apply again with no action. Current boost (until the end of
2027-01-03 CET, while the Claude plan has double usage): 4 Claude slots, weekly cap 90 % paced over the days, 5 h cap 60 %,
usage probe every 5 min. Sonnet 5.6 at medium effort takes every first attempt except the trial below;
Opus 5.6 at high effort takes only retries and failed gates of Sonnet. Remove the key to end it early.

**Haiku trial (since 2026-12-23).** 30 batches whose functions are all <= 800 B, listed by start key in the boost
rules (`starts`): 10 on Haiku 5.5 medium, 10 on Haiku 5.5 high, 10 on Sonnet 5.6 medium as control. Failures go to
Sonnet, then Opus. Haiku stays for such batches if it costs at least 25 % less per integrated KB, retries included,
without more rejections. Then delete the three rules, whatever the result.

## Claude Desktop (since 2026-12-20)

`hooks/guard.py` refuses `fac run` (the headless daemon).
A Claude Desktop session, or the scheduled task `cnk-decomp-loop`, drives the same queue with subagents:

```sh
tools/factory/fac claim 8        # budget check, follow-ups first, then the next batches: slot worktree, branch, card
# one `decomp-worker` subagent (.claude/agents) per claimed job (model and effort from the claim output), told to work in its worktree and follow brief/worker.md
tools/factory/fac finish JOB     # commits -> done (uncommitted work saved to ~/.local/state/cnk-factory/patches/)
tools/factory/fac finish JOB --cut   # stopped by a usage limit or a dead session: does not count as an attempt
tools/factory/fac next JOB [--cut]   # finish + claim 1, with commits, saved work and jobs waiting for integration
tools/factory/fac submit BRANCH  # same for a hand-made or session branch: gate, merge, push, delete
tools/factory/fac integrate      # run the train by hand (the gate, the only way into main); finish, next and submit start it alone
```

## Use

```sh
tools/factory/fac status          # running jobs, what is not in main yet, unsubmitted branches, last integrations
tools/factory/fac queue 20        # next batches
tools/factory/fac card [RANGE]    # task card of a range (default: random) for a contributor's clone, no lease
tools/factory/fac run --dry-run   # what would start now
tools/factory/fac log [JOB] -f    # loop log or one worker's log (python3 tools/factory/view.py JOB: readable Claude stream)
tools/factory/fac usage           # fresh Claude plan reading
tools/factory/fac task add --model sonnet|opus --title T --file card.md   # tool task for a Claude slot
tools/factory/fac park [--clear KEY|all]
```

State (db, logs, cards) lives in `~/.local/state/cnk-factory/`, outside the
repo. The census input is `config/GCNE7D/census.tsv` (names, class, samples;
refresh with `fac census-import <census out>/functions.tsv`).
