# Tool task: differential checker for equivalent functions (tools/diffcheck)

Why: equivalent units link the retail object in the normal build, so the gate
never executes our C. ~620 KB of equivalent code is unverified; `arena_diff`
found 3 real bugs in 39 KB. PLAN.md plan v3 item 3 makes this the next tool.

Build `tools/diffcheck/` that, for an `Equivalent(...)` unit (or one function):

1. Takes the retail object (dtk split object under `build/GCNE7D/obj/...`) and
   our compiled object (`ninja build/GCNE7D/src/<unit>.o` with the source the
   `--non-matching` build uses).
2. Links each function into a small big-endian PowerPC harness like
   `tools/arena_diff` (harness.cpp + start.s, run under `qemu-ppc`), once with
   retail code and once with ours. External calls are stubbed by the harness:
   record the callee, its arguments and return a deterministic value, so a
   difference in what is called, with what, and in what order is caught.
   Globals the function touches get the same initial bytes on both sides.
3. Runs N seeded trials per function: random argument registers (ints,
   floats, pointers into a seeded scratch heap), compares return registers,
   the scratch heap and globals after the call, and the call trace.
   `tools/ppc2c_probe/fuzz.py` and `driver.c` show the seeding and memory
   layout already working for leaf functions; generalise them.
4. Classifies each function: `same`, `different` (with the first differing
   trial), `untestable` (with the reason: paired singles, privileged
   instructions, unresolvable relocation...).

Deliverables:
- `python3 tools/diffcheck/run.py --unit <unit> | --function <name> | --all-equivalent [--seeds N]`,
  machine-readable output (`--json`) plus a short text summary.
- The header of `tools/diffcheck/run.py`: method, limits, and the result of `--all-equivalent`
  (counts per state and the list of `different` functions, with unit and
  first difference). Do not fix the different functions here: list them.
- Factory wiring, off by default: in `tools/factory/integrate.py`, an
  optional step (`factory.json` `integrate.diffcheck: "report"|"enforce"|"off"`)
  that runs it on the equivalent units a merged branch touched. `report`
  only logs; `enforce` rejects the branch with the trace as the gate log.
  Leave it at `report`.
- Keep runtime reasonable: the whole `--all-equivalent` sweep should finish
  in well under an hour on 12 cores (parallelise per unit).

Constraints: qemu-ppc is the only new dependency and it is NOT installed (no
root available). Fetch it without root: `apt download qemu-user` (or
`qemu-user-static`), `dpkg -x <deb> build/tools/qemu`, and use that binary via
`$QEMU_PPC` like `tools/arena_diff/run.py`; add this step to
`scripts/fetch_tools.sh` (skipped when already present). No game bytes in the repo.
Both retail hashes must stay green. Commit in small steps on your branch.
