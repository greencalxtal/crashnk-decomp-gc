# Equivalent functions

Functions whose C behaves like retail but does not reproduce its bytes
(`PLAN.md`, stuck rule). Their unit is `Equivalent(...)` in `configure.py`:
the normal build links the retail object, `--non-matching` links the source.

## Rules

- An equivalent unit defines **every** function of its carve, with the retail
  symbol names (retail vtables and callers link against them).
- Compare the disassembly before listing a function: only differences that do
  not change behaviour (register choice, scheduling, address folding).
- One row per non-matching function: objdiff fuzzy score and one-line reason.
  Matched functions of the same unit are not listed.
- When the whole unit matches, change it to `Object(Matching, ...)` and drop
  its rows.

## Check

```sh
python3 configure.py --non-matching && ninja   # must link (hashes differ)
python3 configure.py && ninja                  # back to matching: hashes OK
```

Always finish with the second line: both modes write the same `build/` outputs.

## List

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_a5ed0.cpp` | `fn_1_A5ED0` | 148 | 82.0 | same 37 instructions, different schedule: retail hoists both vtable `addi`s, GC/2.7 sinks each next to its `stw`; no compiler or shape changed it (W0.4) |
| `rel/rel_a5ed0.cpp` | `fn_1_A6008` | 104 | 88.8 | retail folds `lis`+load for the extern global and the float literal, GC/2.7 never folds extern-global loads (emits `lis; addi; load`, 8 bytes longer); GC/3.0a3 folds but emits `cmpwi` for `cmplwi`, no compiler/flag/shape matches (W0.4) |
| `rel/rel_a60f4.cpp` | `fn_1_A60F4` | 212 | 99.6 | two-word scheduler order in the first `fn_1_179E94` argument setup (`mr r4,r30` / `mr r5,r31` swapped, same registers at the call); every other word and all other functions match GC/2.7 |
| `rel/rel_1d4aec.cpp` | `fn_1_1D4B20`, `fn_1_1D4EC8` | 472 | 99.0 | instantiate chain: the deepest string-handle release gets its header from `fn_1_19FE2C`; retail copies the result (`mr r4,r3`) and loads the count into r3, GC/2.7 loads into r4 (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D5260`, `fn_1_1D5F04`, `fn_1_1D59B4` | 436, 436, 544 | 98.9-99.1 | same chain with the inline string release: retail keeps `p-8` in r4 and reads the count from `-4(p)`, GC/2.7 folds every access onto `p` (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D55DC` | 120 | 48.1 | retail holds the string-pool base in r31 across the calls (`addi r31,r4,@l` before the first call), GC/2.7 recomputes it at each use; the `.data` strings are not owned, so the base is an extern array (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D5DAC` | 312 | 82.6 | same string-base hoist as `fn_1_1D55DC` (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D58DC` | 216 | 97.3 | `cmplw` operand order in the hash search and the first-arg register of the meta pointer copy (W1-R1) |
| `rel/rel_1d947c.cpp` | `fn_1_1D947C` | 160 | 96.2 | list insert: retail homes the `item` argument in a stack slot that is never read (the inlined find parameter) and keeps it in r31; GC/2.7 drops the dead store, the rest of the 39 instructions is identical (W1-R1) |
| `rel/ui_1b228c.cpp` | `fn_1_1B228C` | 396 | 94.0 | same instructions, register numbers swapped: retail keeps `n`, the byte size, the factory member and the new object in r26 and the item array in r27, GC/2.7 colours the size and the object r27 and the array r26; about 25 shapes tried (locals order, items hoisting, `n *= 4`, size helper), the retail `tmp` slot needs a `RefPtr&` bound to `*&tmp` (a destructor emits a weak `__dt`). 44 more copies in `tu_1b1a94` wait for it (W1-R2) |
| `rel/gui_aspect_198ba0.cpp` | `fn_1_198BA0` | 204 | 89.3 | same 51 instructions, register choice and schedule only: retail loads the aspect pointer into r3 as a call-argument temp (`lis; addi; lwz`) and keeps the cached value in r28, GC/2.7 loads it straight into r29; six shapes tried (locals, struct member, array element, direct use), no better than 10 differing words |
