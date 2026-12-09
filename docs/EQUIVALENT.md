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
| `rel/rel_a5ed0.cpp` | `fn_1_A5ED0` | 148 | 82.0 | order of the two vtable address loads and stores (W0.4) |
| `rel/rel_a5ed0.cpp` | `fn_1_A6008` | 104 | 88.8 | retail folds `lis`+load, GC/2.7 emits `lis; addi; load`; 8 bytes longer (W0.4) |
| `rel/rel_a5ed0.cpp` | `__sinit_rel_a5ed0_cpp` | 48 | 99.8 | retail's `.bss` pool has 12 unidentified bytes before the three float statics |
