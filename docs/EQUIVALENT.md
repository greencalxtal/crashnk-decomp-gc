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
| `ig/igNamedObject.cpp` | `fn_80058140` | 188 | 97.5 | inlined `igStringRef` destructor: retail materialises the header in `r4` (`addi r4,r3,-8`) and stores the count through it; GC/2.7 keeps `_p` in `r4` and folds every access to `_p-8`/`_p-4` (0xB8 vs retail 0xBC) |
| `ig/igObjectRefArrayMetaField.cpp` | `igObjectRefArrayMetaField_getMetaObject` | 292 | 78.1 | return-value copy: retail copies the local ref to a temporary, destroys the local, then copy-constructs the return slot; GC/2.7 elides the temporary (67 vs 73 words). The builder call and its relocation targets match |
| `ig/igObjectRefArrayMetaField.cpp` | `fn_8005D290` | 76 | 89.5 | same class-meta guard, two extra words around the meta load |
| `ig/igObjectRefArrayMetaField.cpp` | `fn_8005D2EC` | 140 | 57.0 | same field-registration calls in the same order; two extra words and different register choices |
| `ig/igObjectRefArrayMetaField.cpp` | `fn_8005D378` | 144 | 90.8 | same list registration; one word shorter |
| `ig/igObjectArray.cpp` | `fn_8005D484` | 152 | 97.1 | retail keeps the element index unscaled in `r30` while GC/2.7 scales it into `r31` and swaps the value register; same loads, stores and refcount sequence |
| `ig/igObjectArray.cpp` | `fn_8005D51C` | 36 | 77.8 | one `lwz` scheduled after the prologue store instead of before; same call |

`ig/igNonRefCountedObjectList.cpp` and `ig/igObjectList.cpp` have every function
at 100 % in objdiff but stay `Equivalent`: when a function's address is taken
before its definition, GC/2.7 emits it at the end of the object instead of in
source order, so the object's function order differs from retail even though
each function matches. `-inline auto,deferred` was tried and reverses the whole
object (it changes the code as well), so it is not the retail setting.
