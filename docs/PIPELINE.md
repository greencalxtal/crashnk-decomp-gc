# Unit adoption pipeline

Tools for turning a reconstructed source file into an integrated, verified
unit. All of them are read-only against the build configuration.

## `scripts/lookup.py`

Map an address or symbol to its carve, nearest split object and the retail
disassembly.

```sh
python3 scripts/lookup.py 0x8001C578 --disasm 16
python3 scripts/lookup.py --rel 0xA25C0 --disasm 16
python3 scripts/lookup.py igArenaMemoryPool_getMetaObject
```

Example output:

```
REL target: evt_spinout @ 0xa25c0
carve: rel/evt_handlers_a.cpp .text:0xa25c0..0xa33cc
nearest auto object: build/GCNE7D/main_rel/obj/auto_00_000A20E4_text.o
   a25c0:	94 21 ff e0 	stwu    r1,-32(r1)
   ...
```

## `tools/update_readme.py`

Write the progress table of `README.md` from `build/GCNE7D/report.json`, so
the README cannot drift from the build.

```sh
python3 tools/update_readme.py          # update README.md in place
python3 tools/update_readme.py --check  # exit 1 if it is out of date
```

It prints the same numbers as `ninja progress` (matched code and functions,
plus the partial functions of the units marked `Equivalent(...)` in
`configure.py`).

## `scripts/verify_units.py`

Compare every carved unit's built C object against its dtk target object,
per section, word-masked where either side has a relocation (the same
semantics as objdiff). This is the ground truth for "does my source
reproduce retail bytes".

```sh
python3 scripts/verify_units.py            # all carved units
python3 scripts/verify_units.py --only msl # runtime/MSL_C only
python3 scripts/verify_units.py --only sdk
python3 scripts/verify_units.py --only rel
```

Verdicts are written to `build/f2/unit_verdicts.json` (`MATCH` = empty list).

## `tools/draft_unit.py`

m2c first draft of every function of a unit (auto or adopted, DOL or REL).
Run `ninja` first; the tools come from `scripts/fetch_tools.sh`.

```sh
python3 tools/draft_unit.py rel_a6348
python3 tools/draft_unit.py tu_08ac70 --context include/ig/ig_types.h
python3 tools/draft_unit.py rel_a6348 -- -f fn_1_A63A4   # extra m2c arguments
```

Output: `build/GCNE7D/draft/<unit>.c` and `<unit>.ctx.c`. Drafts are derived
from the game code: copy what you clean up into `src/`, never commit the draft.

- The context is the unit's source plus every `--context` file, expanded by
  `decompctx.py` and reduced to C (m2c cannot parse C++). Classes become
  structs, virtual methods one `vtable` pointer; dropped declarations are
  listed at the top of the `.ctx.c`.
- `.rodata` / `.data` objects owned by other units are passed to m2c, so
  constants and switch jump tables resolve.
- The draft is a reading aid, not compilable source.

decomp-permuter: `build/tools/venv/bin/python
build/tools/decomp-permuter/permuter.py <dir>`, with `build/tools/binutils` on
`PATH` and `<dir>` written by `tools/perm_setup.py`. Its parser is C only
(workaround: `docs/GAME_FIRST_UNITS.md`).

## `tools/carve_rel.py`

Keeps all of the REL's `.text` assigned to units. `auto/tu_<address>.cpp`
entries of `splits_rel.txt` are generated (cuts at the per-TU static
initializers); every other entry is hand-written and preserved. The subsystem
map is `docs/SUBSYSTEMS.md`.

```sh
python3 tools/carve_rel.py                   # rebuild the auto units
python3 tools/carve_rel.py --unit tu_08ac70  # data sections a unit uses
```

After a merge conflict in `splits_rel.txt`, keep both sides' hand-written
entries and run it again. `.dtors` lines in auto units are written by dtk.

## `tools/find_twins.py`

Twins are functions with the same instructions once data symbols, call targets
and local label names are ignored. Run `ninja` first.

```sh
python3 tools/find_twins.py                    # list and rank (REL and DOL)
python3 tools/find_twins.py --near             # near twins (edit distance)
python3 tools/find_twins.py --near --module rel --near-distance 4
python3 tools/find_twins.py --template fn_1_X  # start a template from a solved function
python3 tools/find_twins.py --apply --module rel   # adopt every copy of every template
python3 tools/find_twins.py --apply --module dol   # same for the DOL
python3 tools/find_twins.py --draft-templates      # expand the GMO groups
python3 tools/find_twins.py --apply --module dol --max-units 350
python3 tools/find_twins.py --apply --module dol --template-only getmeta
python3 configure.py && ninja && python3 scripts/verify_units.py --only rel
```

- **Listing**: `build/GCNE7D/twins/report/{rel,dol}_twins.{txt,json}`. Unsolved
  groups come first, ranked by `unlock` (size x unmatched members): the bytes
  that solving one member gives. Pick from the top; the span column shows the
  subsystems involved (`docs/SUBSYSTEMS.md`).
- **Near band**: `--near` adds `{rel,dol}_near.{txt,json}`: every unsolved
  function within `--near-distance` edits (default 8) of a solved shape (a
  matched function or a template reference), ranked by edit distance and then
  by the bytes the shape covers, with the shapes that have the most near
  functions around them. Levenshtein runs over the normalized instructions
  with a common prefix/suffix trim, a mnemonic-multiset lower bound and a
  banded DP, so a full module takes seconds. It only reports: `--apply`
  requires identical instructions, so a near miss is a hand-written unit, not
  a template.
- **Solving a group once**: match one member in a normal unit, then write a
  template: its source with `${name}` for the function and `${s1}`, `${s2}`...
  for the symbols, numbered by first use in the retail code (`--template`
  prints this skeleton), plus `//@ reference: <that function>`. The REL
  templates are in `src/rel/twins/` and use `include/rel/twins.h`; the DOL
  engine templates are in `src/ig/twins/` and use `include/main/twins.h`
  (self-contained types, so they do not clash with the engine headers).
- **Applying**: `--apply --module {rel,dol}` adds the copies that are still in
  auto units to `config/GCNE7D/twins.txt` (one manifest for both modules: REL
  stems stay `t_<offset>`, DOL units are `main/twins/t_<address>`), then to the
  module's splits and symbols (`splits_rel.txt`/`symbols_rel.txt` or
  `splits.txt`/`symbols.txt`), one unit `<module>/twins/t_<address>.cpp` per
  contiguous run. `configure.py` writes one source per unit into
  `build/GCNE7D/twins/` and adds the REL units to the `rel` lib and the DOL
  units to the `engine` lib, so no per-copy file is committed. It is
  incremental: running it again changes nothing.
- **Limiting a run**: `--max-units N` adopts at most N units, largest first;
  `--template-only NAME` restricts the run to one template (repeatable). Use
  them to bisect a bad template or to keep an adoption under a linker limit.
- **Checking**: same instructions does not mean same source. `verify_units.py`
  masks relocated words, so only the retail hash proves that each copy refers
  to the right symbols: always finish with a full `ninja`.
- **Taking over**: when you decompile a whole TU, add its hand-written unit to
  the splits, move the functions into your source and run `--apply`: it drops
  the twin units your range covers. (Remove an overlapping twin block by hand
  if the build already refuses the splits.)
- **Static initializers** (`float_sinit*.tpl`, `rel/float_statics.h`): the
  unit also takes the `.ctors` word and the `.bss` pool, and the tool cuts the
  `.bss` symbols. Where other functions of the TU read the pool, the floats are
  globals with their retail labels, which mwcc pools like the statics.

REL candidates measured on 2026-12-09: 721 unmatched copies of matched
functions (26,872 B) in 11 groups. PLAN.md's 713 was taken before the two
equivalent units of W0.4 added matched functions. 720 (26,868 B) are adopted in
609 units; the exception:

| Not adopted | Functions | Bytes | Reason |
|---|---|---|---|
| `fn_1_1870C0` | 1 | 4 | an empty static initializer (`.ctors` names it): mwcc emits one only for a static object, whose `.bss` address is unknown |

DOL twins (2026-12-09): 2,689 copies (164,308 B) are adopted in 2,237 units
from 33 templates (the REL-derived ones plus the engine shapes:
`gmo_fields_14`, `gmo_meta_any`, `gmo_init_14`, `gmo_full_*`, `create3_14`,
`create5_14`, `list_init`, `singleton`, ...). The listing reports 248 copies
(11,364 B) in 64 groups as still candidates, and some copies are refused:

- `fn_80007578`, `fn_80008910`: their retail functions have
  `extab`/`extabindex` entries. The split hands those sections to the twin
  unit, but template source has no exception handling to emit them, so
  `--apply` parses `extabindex` and rejects such copies. (The `.text` still
  scores 100 %, which is why only the module hash catches it.) A companion
  asm-backed unit for the exception table would be needed to keep them.
- Functions in `.init`: a C object emits `.text` only, so they cannot fill
  that section (the SDK init code stays asm).

Many remaining candidates belong to groups whose copies use a different
symbol pattern (a zero argument where the matched member passes one), to
groups with no matched member yet, or are in hand-written units already.

`--draft-templates` covers the biggest families automatically: for every
group with a matched member whose source is a `IG_GMO_*` macro invocation it
writes `src/ig/twins/auto_<address>.tpl`, an expansion of that macro that
names every symbol as a placeholder (`--apply` tries every template of a
group, so these sit next to the hand-written ones).

The DOL link once limited adoption: mwld 1.3.2 truncates its 16-bit guest file
handle at 0x8000 (about 8,190 opens), and old wibo handed out handles past
that, so the link died around 380 twin units. wibo 1.0.3 fixed the handle
values and the full set links. Raising `ulimit -n` never helped (the shell
already runs at 524,288).

The REL now links 1,787 units (627 before) with `mwld GC/2.7`; no linker limit
was hit.

## `scripts/adopt_unit.py`

Validate one candidate unit and print its full integration recipe.

```sh
python3 scripts/adopt_unit.py --unit rel/evt_handlers_a.cpp \
    --section .text --start 0xA25C0 --end 0xA33CC
```

Output: the section comparison verdict, the exact `splits_rel.txt` /
`splits.txt` block, the `configure.py` `Object()` line with the right
`mw_version` (runtime/MSL/REL `GC/2.7`, SDK `GC/1.2.5n`), and a
cross-module name-collision check (a REL function must never share a name
with a DOL symbol it imports - this broke the REL link once).

## Workflow

1. Reconstruct the source and place it under `src/`.
2. Add a temporary carve to `splits*.txt` + an `Object()` line to
   `configure.py` (REL: then run `tools/carve_rel.py`), then `python3 configure.py && ninja <unit>.o`.
3. Run `adopt_unit.py` for the unit. If it prints `MISMATCH`, iterate on
   the source (permuter: `tools/perm_setup.py <va> <size> [--rel]`,
   `tools/perm_rank.py`).
4. When it prints `MATCH`, keep the carve, rebuild fully
   (`ninja`) and confirm both retail hashes, then commit.

## Equivalent units

When a function resists matching but its unit is otherwise complete: add the
carve and symbols as for a matching unit, write `Equivalent("<unit>")` instead
of `Object(Matching, "<unit>")` in `configure.py`, and list the non-matching
functions in `docs/EQUIVALENT.md` (rules and checks there). `ninja progress`
prints "Functional" = matched + equivalent. `verify_units.py` reports such a
unit as `EQUIVALENT`.

## `scripts/mwcc_rel_sweep.py`

REL twin of `mwcc_sweep.py` (promoted from the game-round scratch): compiles a
source and scores it word-by-word against retail REL `.text` (file offset
0xFC + address), masking relocations per section.

```sh
python3 scripts/mwcc_rel_sweep.py --source src/rel/evt_apply_setters_a6328.cpp \
    --offset 0xA6328 --size 0x20 \
    --flags "-O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off \
             -fp_contract on -str reuse -enum int -proc gekko -nodefaults \
             -align powerpc -sdata 0 -sdata2 0 -c -lang c++"
```

Note the game-code flags: `-O4` (no `,p`) and `-lang c++`.

## Integration rules

Each one cost a debugging cycle.

- Verify every unit with `scripts/verify_units.py` before integrating it,
  including units delivered by a worker.
- Give `cflags_*` explicitly, without duplicated base flags: mwcc uses the
  **first** occurrence of `-inline` / `-str`.
- A unit with statics owns their retail `.sdata`/`.sbss` slots.
- Split dtk symbols that cross a carve boundary.
- Functions referenced from other TUs must be global in the object (no
  `static` in vendored headers).
- Duplicate names (e.g. `fclose`) break the link with CW objects that carry
  `.comment`: rename one.
- A carve may include a trailing pad only when the next fragment is at least as
  aligned; otherwise it shifts that fragment and breaks the hashes.
- A function nothing references needs `force_active` in
  `config/GCNE7D/config.yml`, or mwld deadstrips it.
- `delete self` on a class with a virtual destructor makes mwcc emit weak
  implicit destructors unless the class declares its own.
- An auto `.rodata` symbol that spans past the carve end cannot be split
  (carves must end on symbol boundaries): reference the table as an extern
  object instead and let the aggregate copy reproduce the `.text`.
- With `-inline auto,deferred`, list functions last-to-first.
- A function that instantiates a template member is emitted after the
  functions that follow it in the source; use a concrete type.
- `symbols_rel.txt` is not a ninja dependency of the split step: touch
  `splits_rel.txt` after editing it.
- A unit whose symbols nothing references (a lone static initializer) loses
  its `.ctors` word and code in the `-strip_partial` link: use
  `#pragma force_active on` (dtk's `FORCEACTIVE` list cannot name locals).
- dtk takes a gap under 8 bytes before an 8-aligned `.bss` split for padding
  and drops a symbol living there ("Failed to find symbol lbl_1_bss_*"): add
  `align:4` to the following `.bss` split.
- mwcc pools global variables like file statics (same `...bss.0` addressing).

## REL link facts

- dtk rewrites `symbols_rel.txt` on every split;
  `tools/filter_rel_symbols.py` reduces it to `.text`/`.bss`, because dtk 1.9.1
  cannot load REL entries for sections not named yet.
  `tools/dedupe_rel_symbols.py` resolves duplicate addresses in favour of the
  user's name.
- `mwld GC/1.3.2` fails above about 1170 objects (`is not a valid library
  file`), so the REL uses `GC/2.7` (`linker_version_by_module`).
- Retail has `.text` at section index 3. `asm/pad_sections.s` and
  `config/GCNE7D/module_ldscript.tpl` add two empty sections before it.
- Two HA/LO relocations (`.text:0x135D2A`/`0x135D32`, target section 2 +
  0x24F0) point into an empty section in retail; `add_relocations` in
  `config.yml` recreates them against `dtk_pad2`.

## Stubborn twin groups (seam exhausted, 2026-12-10)

After the twin campaign the remaining DOL groups resist the approaches below;
revisit only with a genuinely new idea.

- **`fn_800D054C` / `fn_800D025C` / `fn_800D0E2C`** (~10 KB): the same source
  shape (two draw loops, refcounted holder assignment, virtual calls at
  0x84/0x8C vs 0x68/0x98/0xD0). Best hand draft scores 56/139 instructions;
  decomp-permuter (three 15-minute rounds, base fed back each time) reached
  91/138 retail words with the exact size and frame, but the loop-body
  register allocation never converges. No member is matched yet, so there is
  no template reference either.
- **Create-with-destructor-chain factories** (~17 KB, `fn_8002C9D0`,
  `fn_8002C4A8`, `fn_8001F49C`, ...): the `new` + read `globals->_390` +
  `delete` expansion. The released member is a string handle (`{data,
  refcount}` header 8 bytes before the pointer, destroyed through
  `fn_8006BD54`/`fn_800590E4`), but mwcc folds the `addi r4,r3,-8` base
  adjustment in every C shape tried, and the exact class hierarchy behind the
  vtable stores is unknown. Real C++ classes cannot be templated because each
  copy stores different vtable symbols.
- **sda21 SDK/runtime copies** (`srand`, `__AXGetCommandListCycles`, ...):
  retail addresses the globals through `r13`, but twin units always compile
  with the engine flags (`-sdata 0`). Needs per-twin `cflags_sdk` support in
  `configure.py`/`find_twins.py`.
- **`fn_80007578`, `fn_80008910`**: retail functions carry `extab`/
  `extabindex`; template source cannot emit them. Needs a companion
  asm-backed unit for the exception table.
- Functions in `.init` (a C object emits `.text` only) and `TRKNubWelcome`
  (operand is not a plain symbol) stay refused.
