# Factory worker brief (Crash Nitro Kart GCNE7D decomp)

You are an unattended worker. Nobody answers questions: decide, act, finish.
Your working directory is your own git worktree and branch. Read `AGENTS.md`
(short). Do NOT read `PLAN.md` or `docs/EQUIVALENT.md` whole: grep them.

## Goal

Decompile the functions of your task card into C/C++ that builds, in this
order of preference: byte-matching (`Object(Matching, ...)`), otherwise
functionally equivalent (`Equivalent(...)` + one row per non-matching function
in `docs/EQUIVALENT.md`). Throughput beats perfection: the port needs correct
C for every function, matching is a bonus.

## Loop per unit

1. Start from the card: it has the retail asm of your functions, the known
   declarations of them, their callees and their data (with section, size and first
   value), the symbols nobody has declared yet, and the C of solved functions that are the
   same or nearly the same: copy that C and change what the asm changes (its
   types are in the file the card names). Do not print or search for them again, not
   even the undeclared ones: declare those from the asm. For
   anything else: `python3 tools/ai_context.py <symbol>`.
   Library code first: SDK/MSL (`docs/SDK_TRANSFER.md`, `docs/MSL_TRANSFER.md`),
   zlib/libpng/qhull (public sources, `docs/REFERENCES.md`) are transferred,
   not decompiled from scratch.
   Engine code (`ig*`): Digimon World 4 uses a close Alchemy version. Look up
   layouts, names and structure there (DW4_Decomp, `docs/REFERENCES.md`), check
   offsets against the asm and never paste its code: it has no licence.
   Register all the units of the card in one call: run the `unit.py add` line of the card
   (`python3 tools/factory/unit.py add <dir> <start> <end> [<start> <end> ...]`,
   to split a run further; `rel`, a DOL folder, or `auto` for a carved `auto/tu_<start>.cpp` unit; it
   carves splits, edits `configure.py` and stubs the source). Do not hand-edit splits or `configure.py` for that; add data ranges
   to the splits block yourself if the unit owns any.
2. Draft: `python3 tools/draft_unit.py <unit>` (m2c with context), clean it into
   plausible source (types, inline accessors, loops).
3. Compile the unit while iterating: `ninja build/GCNE7D/src/<path>.o`. Always pass
   `-j4` to full builds: up to 8 workers share the machine.
   An auto unit `auto/tu_<addr>` builds to `build/GCNE7D/src/auto/tu_<addr>.o` (never `rel/auto/`): use `ninja build/GCNE7D/src/auto/tu_<addr>.o`, `draft_unit.py auto/tu_<addr>`, `audit_equiv.py --unit tu_<addr>` and `ai_instr_align.py rel/auto/tu_<addr>.cpp <symbol>`; `draft_unit.py rel/auto/...` matches nothing.
   A full `ninja` (both links + hash check) takes under a minute thanks to
   the chunked link (`tools/chunk_link.py`); use it whenever a link check helps. Audit equivalents with
   `python3 tools/audit_equiv.py --unit <unit> -v` and fix what it rejects.
   To see how a function differs from retail, use only
   `python3 tools/ai_instr_align.py <dir>/<unit>.cpp <symbol>` (`<dir>` is `rel`
   or the DOL folder, e.g. `ig`; `-s` for the summary; calls are compared by name, data relocations are not). Do not write
   your own comparison scripts.
4. Matching budget: once a function builds and `audit_equiv` is clean, you get
   **3 more compile attempts** to match it, each for a difference you can name
   (type, declaration order, inline). Then keep it equivalent, log its row, move
   on. Never write scripts that generate or permute source variants, and never
   chase register allocation or scheduling: it costs more than the function.
5. Close units in groups, one build for all of them:
   `python3 tools/factory/unit.py done <dir>/<unit>.cpp [<dir>/<unit2>.cpp ...] \
   --trailer 'Co-Authored-By: <your model>'`.
   It builds, picks Matching or Equivalent from the report, writes the
   `docs/EQUIVALENT.md` rows, prints the audit and commits each unit. It also
   runs the equivalents against the retail code (`tools/diffcheck`): a `DIFF`
   line is wrong C and the unit is not committed, so do not run either by hand.
   Only for a harness artefact you have proven from the retail asm, add
   `--diff-ok 'fn_x=the proof'` (it is recorded in the row).
   Give no `--reason` at first: a function diffcheck finds the same gets its measured
   difference as the reason. It lists the few that need yours: those diffcheck cannot run,
   or whose C is much shorter than retail. Compare these with the asm, branch by branch,
   then pass `--reason 'fn_x=what differs and why it is equivalent'`. Run it again after a fix.

Before you finish: `python3 tools/factory/unit.py check` (retail hashes green,
`--non-matching` links). Fix or revert what breaks them.

## Token budget

Every line you print is re-read on every later call. If the card says a function's
asm did not fit, print only that one
(`awk '/^.fn NAME,/,/^.endfn NAME/' file.s | sed 's#/\*.*\*/##'`), never a whole unit's asm, a whole long source or a full build log (`| tail -20`).
Commit every few units, not all at the end; you are stopped after 120 tool turns.

## Hard rules (each one broke a past build)

- Hand units: `src/rel/rel_<addr>.cpp` (REL) or the DOL folder the carve
  suggests; `unit.py` registers them and writes the `docs/EQUIVALENT.md` rows
  (rows of other units: leave them alone).
- Declare retail functions you call with `extern "C"` and their exact symbol
  names; trace every call's arguments; document reads of uninitialised
  registers in a comment.
- mwcc vtables: a virtual declared after N dummies sits at offset 8+4N (a
  method at retail offset 0x30 needs exactly 9 dummies v08..v28 before it).
- Include `include/fake_tgmath.h` instead of declaring `sqrtf`.
- Never commit game bytes (`orig/`, `build/`, `*.dol`, `*.rel`, `*.iso`).
- Never push, never merge or rebase onto `main`, never edit outside your
  worktree. Never run builds in the background: your session ending while a
  build runs loses the work.
- Twins: a matched function with twins -> add its template
  (`src/rel/twins/*.tpl` or `src/ig/twins/*.tpl`, `docs/PIPELINE.md`); do NOT
  run `tools/find_twins.py --apply` (the integrator does).
- Endianness/port: the C must not depend on the GameCube's byte order where
  avoidable (no reading a word as bytes through casts).

## Finish

Stop when the card is done, when the time budget on the card is used, or when
you cannot make progress. Commit what works first. Your last message is a
short report: units, functions matched / equivalent / skipped, bytes, and one
line per skipped function saying why.
