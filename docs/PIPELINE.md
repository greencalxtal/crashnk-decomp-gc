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
   `configure.py`, then `python3 configure.py && ninja <unit>.o`.
3. Run `adopt_unit.py` for the unit. If it prints `MISMATCH`, iterate on
   the source (permuter: `tools/perm_setup.py <va> <size> [--rel]`,
   `tools/perm_rank.py`).
4. When it prints `MATCH`, keep the carve, rebuild fully
   (`ninja`) and confirm both retail hashes, then commit.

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
