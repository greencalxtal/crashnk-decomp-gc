---
name: factory-patterns
description: Finds what the decomp factory's workers repeat (searches, refusals, failed commands) and moves the costliest one into a script, the task card or the brief. Use after a factory run, or when asked why workers are slow or how to speed up the decomp loop.
---

# Factory patterns

One improvement per run of this skill, measured before and after.

1. Measure: `python3 tools/factory/patterns.py` (last session next to the one before; pass ids to choose).
   Trust per-job numbers only over about 10 jobs of a similar kind: DOL and REL jobs, and retries, differ.
2. Take the top candidate that is mechanical and shared by at least a third of the jobs:
   - many characters or calls: the card could already contain the answer;
   - a refusal or a failed command: the script could do that step itself, or print the exact command.
   Look at 3 real cases in the transcripts first. The cause is often not the one the line suggests.
3. Fix it at the first level that works. A script costs no tokens and always does the same; text costs
   tokens in every worker and is followed only most of the time.
   1. `tools/factory/unit.py` or another tool does the step.
   2. `tools/factory/card.py` puts the fact in the card.
   3. `tools/factory/brief/worker.md` gets a rule. Remove one it replaces.
   Do not write a skill for the workers: `decomp-worker` has no Skill tool, and preloading one costs its
   full text in each worker.
4. Check it against past jobs: run the new code on the cards or units of the last sessions and compare with
   what the workers did by hand. Run `python3 tools/factory/test_unit.py`.
5. Commit with the number the change should move ("`unit.py done` per job: 2.3 now"). After the next run,
   repeat step 1. If that number did not move, revert the change.

Do not relax a check to save time: a function that diffcheck cannot prove still needs a reason, and a DIFF
still refuses the unit. Slots, effort, models and usage caps are the user's to change.
