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
| `rel/rel_1db9b4.cpp` | `fn_1_1DB9B4` | 52 | 84.6 | same 13 instructions; retail loads the rodata float into r5, GC/2.7 into r4 (one word), and the retail schedule (lfs before the 0x118 store) only comes out with the float loaded into a local first (W2-A) |
| `rel/rel_a60f4.cpp` | `fn_1_A60F4` | 212 | 99.6 | two-word scheduler order in the first `fn_1_179E94` argument setup (`mr r4,r30` / `mr r5,r31` swapped, same registers at the call); every other word and all other functions match GC/2.7 |
| `rel/rel_1d4aec.cpp` | `fn_1_1D5260`, `fn_1_1D5F04`, `fn_1_1D59B4` | 436, 436, 544 | 100.0, 100.0, 28.9 | same chain with the inline string release: retail keeps `p-8` in r4 and reads the count from `-4(p)`, GC/2.7 folds every access onto `p` (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D55DC` | 120 | 48.1 | retail holds the string-pool base in r31 across the calls (`addi r31,r4,@l` before the first call), GC/2.7 recomputes it at each use; the `.data` strings are not owned, so the base is an extern array (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D5DAC` | 312 | 82.6 | same string-base hoist as `fn_1_1D55DC` (W1-R1) |
| `rel/rel_1d4aec.cpp` | `fn_1_1D58DC` | 216 | 97.3 | `cmplw` operand order in the hash search and the first-arg register of the meta pointer copy (W1-R1) |
| `rel/rel_1d947c.cpp` | `fn_1_1D947C` | 160 | 96.2 | list insert: retail homes the `item` argument in a stack slot that is never read (the inlined find parameter) and keeps it in r31; GC/2.7 drops the dead store, the rest of the 39 instructions is identical (W1-R1) |
| `rel/ui_1b228c.cpp` | `fn_1_1B228C` | 396 | 94.0 | same instructions, register numbers swapped: retail keeps `n`, the byte size, the factory member and the new object in r26 and the item array in r27, GC/2.7 colours the size and the object r27 and the array r26; about 25 shapes tried (locals order, items hoisting, `n *= 4`, size helper), the retail `tmp` slot needs a `RefPtr&` bound to `*&tmp` (a destructor emits a weak `__dt`). 44 more copies in `tu_1b1a94` wait for it (W1-R2) |
| `rel/gui_aspect_198ba0.cpp` | `fn_1_198BA0` | 204 | 93.7 | same 51 instructions, register choice and schedule only: retail loads the aspect pointer into r3 as a call-argument temp (`lis; addi; lwz`) and keeps the cached value in r28, GC/2.7 loads it straight into r29; six shapes tried (locals, struct member, array element, direct use), no better than 10 differing words |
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
| `ig/igMeta_8001F580.cpp` | `fn_8001F580` | 288 | 87.5 | getMetaObject 0x120 variant: same 72 instructions, 9 words scheduled differently around the fn_80057240 argument setup (retail interleaves the `lis`/`stw` pairs); no macro or source order changed the schedule |
| `ig/igMeta_8001F010.cpp` | `fn_8001F010` | 140 | 42.9 | field setup: retail hoists the `lbl_801F0F00` base into r31 before the first call and keeps 3 values live (`_savegpr_29`), GC/2.7 rematerialises the base after the call and needs only 2 (plain `stw`); locals order and an explicit base local did not change it |
| `ig/igMeta_80052CA4.cpp` | `fn_80052CA4` | 140 | 57.0 | field initialiser with the same calls and table offsets; GC/2.7 rematerialises the table base (`lis`/`addi`) instead of holding it in a callee-saved register across the calls, so the prologue saves two registers instead of three (0x94 vs 0x8C) |
| `ig/igMeta_800607E0.cpp` | `fn_800607E0` | 140 | 57.0 | same shape as `fn_80052CA4` with another class table; same rematerialised base |
| `ig/igMeta_8005B1E8.cpp` | `fn_8005B1E8` | 148 | 88.9 | same two vtable slots and the same `fn_80059848` call; the `lbz` of the flag and the argument copy are scheduled in the other order and one `add` takes its operands swapped |
| `ig/igMeta_80055FB0.cpp` | `fn_80055FB0` | 188 | 79.2 | same addRef/release sequence as `IG_META_RETURN` around a pooled instance; GC/2.7 keeps the instance in a callee-saved register instead of the retail stack slot, so every reload becomes a register move |
| `ig/igMeta_80060AB8.cpp` | `fn_80060AB8` | 184 | 94.8 | same class-ready test and the same three calls; GC/2.7 keeps the created object in r31 where retail bounces it through r0, 8 bytes shorter |
| `ig/igMeta_800519B0.cpp` | `fn_800519B0` | 240 | 99.2 | same vtable calls, loop structure and `fn_800326E4` call; GC/2.7 colours the id and inner-index locals into swapped callee-saved registers (r30/r28 vs retail r28/r30) |
| `ig/igMeta_80058074.cpp` | `fn_80058074` | 204 | 92.5 | same field initialiser calls and table offsets; GC/2.7 rematerialises the table base (`lis`/`addi`) instead of holding it across the calls (the same known difference as `fn_80052CA4`) |
| `ig/igMeta_80063930.cpp` | `fn_80063930` | 240 | 81.8 | same allocation, member releases and delete; register allocation and the materialised member addresses differ |
| `ig/igMemoryPool_52764.cpp` | `fn_800527D4` | 128 | 96.6 | same per-element loop, call and returned byte count; GC/2.7 colours the running offset, the saved start and the index in r27/r31/r30 where retail uses r30/r29/r28 |
| `ig/igMemoryPool_52764.cpp` | `fn_80052854` | 136 | 96.8 | the 4-aligned variant of `fn_800527D4` through `fn_80060F98`; same register-colouring difference |
| `ig/igObject_d548.cpp` | `fn_8005D5B8` | 80 | 98.8 | same load and conditional addRef; GC/2.7 puts the object temporary in r4 and the count in r3 where retail uses r5/r4 |
| `ig/igMeta_80062E24.cpp` | `fn_80062E24` | 20 | 60.0 | same table element load; GC/2.7 merges the +0x10 into the index register (`slwi r4,r4,2; addi r0,r4,16`) where retail folds it into the base load (`lwz r3,16(r3)`) and shifts into r0 |
| `ig/igDirEntry_b960.cpp` | `fn_8005B960` | 152 | 97.6 | same release loop and clear; GC/2.7 colours the count and index the other way round (r29/r30 vs r30/r29) |
| `ig/igDirEntry_b960.cpp` | `fn_8005BA54` | 100 | 98.0 | same addRef loop and `fn_8002878C` call; GC/2.7 keeps the object in r7 instead of retail r8 |
| `ig/igA_55178.cpp` | `fn_80055178`, `fn_800551A0`, `fn_800551C8` | 40 each | 99.0 | sign-extended byte forwarded to `fn_800550D0`; one word differs in the argument move |
| `ig/igA_557E8.cpp` | `fn_800557E8`, `fn_80055810`, `fn_80055838` | 40 each | 89.5 | same forwarders through `fn_80055750`; register choice differs |
| `ig/igA_5695C.cpp` | `fn_80056984` | 28 | 41.4 | same two loads and null check, different schedule |
| `ig/igA_569A8.cpp` | `fn_800569A8` | 20 | 58.8 | same table element load; GC/2.7 splits the address add from the load instead of one `lwzx` |
| `ig/igDirEntry_bab8.cpp` | `fn_8005BAB8` | 248 | 96.6 | same release loop, clear loop, capacity clamp and memset; GC/2.7 colours the count and loop index the other way round (r30/r29 vs retail r29/r30) |
| `ig/igMeta_80020084.cpp` | `fn_80020084` | 240 | 96.7 | instance creation + delete of a 0x18-byte class with two igRef fields: the instruction sequence is exact (constructor, destructor with both releases) but the class vtable is an unnamed retail symbol (`lbl_801F1054`), and a C++ class can only reference its own `__vt__` |
| `ig/igDirEntry_bbb0.cpp` | `fn_8005BBB0` | 196 | 98.6 | same release loop, `fn_80028808` call and clear loop; GC/2.7 colours the count and loop index the other way round |
| `rel/rel_40a8.cpp` | `fn_1_40A8` | 644 | 99.2 | register choice only: retail colours allocator r29/text r26, reader r28, i r25, entry r26, line r27; GC/2.7 rotates those four (24 of 159 words differ by register number, identical instruction sequence). Declaration/scope order, `entry` as reference or `base + i`, and `i + 1` inline vs a `line` local were tried; the `j`-after-loop argument is reproduced |
| `ig/igA_bc74.cpp` | `fn_8005BC74` | 236 | 93.6 | register colouring: retail keeps the found index in the loop register `r6` and copies it to `r29` only for the erase call, GC/2.7 joins it into `r29` early; retail also homes the value argument (`stw r5,8(r1)`), GC/2.7 does not |
| `ig/igA_bc74.cpp` | `fn_8005BD60` | 296 | 97.0 | same colouring and the same missing argument home stores as `fn_8005BC74` |
| `ig/igA_bc74.cpp` | `fn_8005BE88` | 124 | 96.6 | identical instructions; GC/2.7 uses a 16-byte frame where retail's 32-byte frame keeps the value argument in its home slot |
| `ig/igA_bc74.cpp` | `fn_8005BF04` | 212 | 93.0 | string-header release folded onto `_p` (the known GC/2.7 fold, see `fn_80058140`) plus a callee-saved register rotation |
| `ig/igA_c150.cpp` | `fn_8005C150` | 388 | 96.3 | same bubble sort and ref-counted setters; GC/2.7 swaps the count and element registers (r31/r29) and lays the loop exits out differently |
| `ig/igA_62f98.cpp` | `fn_80062F98` | 184 | 97.4 | same release loop, clear loop and tail call; GC/2.7 colours self, the list and the index in r28/r30/r28 where retail uses r27/r28/r30 |
| `ig/igA_636a8.cpp` | `fn_800636A8` | 76 | 85.5 | same static name table and per-class list lookup; GC/2.7 folds the base into the load (`add` + `lwz -40`) where retail scales the index and uses `lwzx` |
| `ig/igA_616a8.cpp` | `fn_800616A8` | 120 | 50.2 | same registration calls and table offsets; GC/2.7 rematerialises the table base (`lis`/`addi`) at each use instead of holding it in `r31` across the calls, so the frame and every register differ |
| `ig/igA_ef2c.cpp` | `fn_8005EF2C` | 144 | 57.4 | same registration calls, hook store and table offsets; GC/2.7 rematerialises the table base instead of holding it in `r31` across the calls (the same shape as `fn_800616A8`) |
| `ig/igA_60420.cpp` | `fn_80060420`, `fn_800604A0` | 128, 136 | 96.6, 96.8 | same element loop, accumulate and byte-count return (the second rounds up); GC/7.2 colours the buffer, offset, index and saved start in a cyclic shift of retail's r31/r30/r28/r29 |
| `ig/igMeta_8001C204.cpp` | `fn_8001C204` | 200 | 88.0 | pool allocation accounting: same 50 instructions except the register of the 64-bit zero test's high half (r5/r6) and the branch layout of the -1 return; both are allocator choices no source order changed |
| `ig/igMeta_8001F12C.cpp` | `fn_8001F12C` | 216 | 88.9 | string flag parser: same 54 instructions except `addi r4,r31,0` versus `mr r4,r31` for the format argument and addic/subic for the boolean; every spelling of the format expression folded to `mr` |
| `ig/igA_f5a0.cpp` | `fn_8005F5A0` | 392 | 94.6 | same field registration sequence, `fn_80069550` call and table offsets; GC/2.7 rematerialises the table base instead of holding it in `r31` across the calls |
| `ig/igA_cd10.cpp` | `fn_8005CD10` | 136 | 96.8 | same element loop, accumulate and rounded-up return as `fn_800604A0`; GC/2.7 colours the buffer, offset, index and saved start in a cyclic shift of retail's registers |
| `ig/igA_633c4.cpp` | `fn_800633C4` | 740 | 65.9 | same list walk, id/name match, ref-counted replace-or-create and borrowed return; GC/2.7 assigns the callee-saved set differently and hoists the default-name load, so most words differ only in registers |
| `rel/rel_1a63c4.cpp` | `fn_1_1A63C4` | 272 | 67.3 | container append-if-absent: retail spills the inlined finder's reference parameters (`bool& found` at sp8/spC, key sp10, container sp14) and reloads them per iteration; GC/2.7 promotes them to registers and the frame is 0x20 instead of 0x30 (220 vs 272 bytes). Natural loop, `bool*` local and an inlined reference-taking helper were tried |
| `rel/rel_1a7754.cpp` | `fn_1_1A7754` | 104 | 99.8 | one word: the virtual call's vtable load is `r4` in retail and the `r12` chain in GC/2.7; same slot 0x20 and the rest identical (fn_1_1A77BC matches) |
| `ig/igA_f7fc.cpp` | `fn_8005F7FC` | 372 | 94.3 | same name rebind, sub-object replace and vtable finalise; GC/2.7 folds the string header onto the data pointer (the known fold) and emits `cmplwi` where retail moves to `r0` and tests |
| `ig/igA_63050.cpp` | `fn_80063050` | 464 | 86.6 | same ini loop (line read, comment/name/key-value dispatch, handle probe, set) and tail default; GC/2.7 colours the three stack buffer pointers in different callee-saved registers |
| `ig/igA_62ab0.cpp` | `fn_80062AB0` | 524 | 90.3 | same path-pattern walk, `strstr` anchor, numeric `sscanf` branch and token copy into the 256-byte buffer before the parser call; GC/2.7 colours the pointers differently and splits a few compares |
| `ig/igA_61f38.cpp` | `fn_80061F38` | 76 | 50.9 | same count loop over the id field; GC/2.7 strength-reduces the counted loop to `bdnz` while retail reloads the count at the bottom test, so the layout differs although the result is the same |
| `ig/igA_61f38.cpp` | `fn_80061F84` | 208 | 81.4 | same ordinal scan with addRef/release of the out slot; the same `bdnz`-versus-reload loop difference and a callee-saved register rotation |
| `ig/igA_d060.cpp` | `fn_8005D060` | 228 | 82.7 | same 0x44-byte allocation, base constructor, vtable store, context default-value read and inlined destroy/delete; GC/2.7 keeps the object and result in different callee-saved registers and folds the string header (the known fold) |
| `rel/rel_1d714c.cpp` | `fn_1_1D714C`, `fn_1_1D72A4` | 344 | 96.8 | branch layout after the item check: retail emits `beq zero; call; beq zero; b done; zero:` and GC/2.7 inverts the second test; the `\|\|` form, `&&`/else, `!item`, and an inlined validator (value and reference) all give the same 2-word layout, and the loop's i/item registers swap with it |
| `ig/igA_fbb8.cpp` | `fn_8005FBB8` | 240 | 91.6 | same 16-byte allocation, base construction, vtable store, context default-value read and inlined destroy/delete; GC/2.7 colours the object and result differently and folds the string header (the known fold) |
| `rel/rel_1d8070.cpp` | `fn_1_1D8070` | 64 | 61.6 | POD vector forwarding: retail copies the 12-byte vector with `lfs`/`stfs` per field, GC/2.7 copies it as three integer words; aggregate init, temporary aggregate and field-wise assignment (x,y,z and y,x,z) were tried, same call and frame |
| `ig/igA_ec8c.cpp` | `fn_8005EC8C` | 272 | 82.2 | same 0x14-byte allocation, two vtable stores, two string clears, context default-value read and inlined destroy/delete of both string members; GC/2.7 colours the object and result differently and folds the string headers (the known fold) |
| `ig/igA_cabc.cpp` | `fn_8005CABC`, `fn_8005CBB0` | 244 each | 90.8 | twin field-merge loops (merge, adopt or release each pair, stop at the first empty pair); GC/2.7 colours the loop index, offset and element registers differently |
| `ig/igA_dff0.cpp` | `fn_8005DFF0` | 184 | 67.1 | same two creators, extra-field configuration from a global and nested field initialisation; GC/2.7 rematerialises the table base instead of holding it in `r31` across the calls |
| `ig/igA_dd0c.cpp` | `fn_8005DD0C` | 184 | 80.5 | same meta-ready test, pool selection, object creation through the pool, vtable constructor dispatch and registration; GC/2.7 colours the meta, argument and result in different callee-saved registers |
| `ig/igA_f2b0.cpp` | `fn_8005F2B0` | 344 | 89.5 | same 0x18-byte allocation, four member clears, context default-value read and inlined destroy/delete of three references and one string; GC/2.7 colours the object and result differently and folds the string header (the known fold) |
| `ig/igA_fe40.cpp` | `fn_8005FE40` | 240 | 73.2 | same four creators, lazily built global field and two flag clears; GC/2.7 rematerialises the table base instead of holding it in `r31` and reloads the meta pointer differently |
| `ig/igA_c704.cpp` | `fn_8005C704` | 128 | 96.6 | same serialise loop as `fn_800604A0` with the count at +0x40; GC/2.7 colours the buffer, offset, index and saved start in a cyclic shift of retail's r31/r30/r28/r29, every instruction is otherwise identical |
| `ig/igA_e598.cpp` | `fn_8005E598` | 256 | 87.5 | same pool-backed name, entry creation, field stores, list append and release; GC/2.7 colours the arguments and entry pointer in different callee-saved registers |
| `ig/igA_eb80.cpp` | `fn_8005EB80` | 188 | 93.6 | same list walk feeding each element to the sink's +0x54 slot through a ref-counted local; GC/2.7 colours the loop and local differently |
| `ig/igA_60f98.cpp` | `fn_80060F98` | 424 | 89.0 | same element lookup, unknown-id error reporting through fn_80064468 and the owner notify; GC/7.2 colours the arguments differently and elides one 4-byte sequence, the error blocks and globals are the retail ones |
| `ig/igA_60280.cpp` | `fn_80060280` | 228 | 61.2 | same creator, lazy global field, table registration and +0x3C hook store; GC/2.7 rematerialises the table base instead of holding it in a callee-saved register |
| `ig/igA_60554.cpp` | `fn_80060554` | 228 | 80.7 | same 0x3C-byte allocation, constructor call, vtable store, context default-value read and inlined destroy/delete; GC/2.7 colours the object and result in different callee-saved registers and folds the string header (the known fold) |
| `ig/igA_ff30.cpp` | `fn_8005FF30` | 400 | 89.7 | same teardown: per-element double vtable gate, slot +0xA4 callback, slot +0x50/+0x54 dispatch and release, then the release-and-clear pass; GC/2.7 colours the loop and temporaries differently and elides one 8-byte sequence |
| `ig/igA_63bb8.cpp` | `fn_80063BB8` | 308 | 79.0 | same three creators, -1 field value, shared lazy global on two fields and table registration; GC/2.7 rematerialises the table base instead of holding it in a callee-saved register |
| `ig/igA_61e00.cpp` | `fn_80061E00` | 312 | 87.5 | same static-name scan, per-class list scan with default name, create-on-miss through the string pool and append, and the release of the new entry; GC/2.7 colours the loop counters and pointers differently |
| `ig/igA_f9d8.cpp` | `fn_8005F9D8` | 404 | 86.8 | same owner stream lookup, cached-buffer allocation, memset and read, with the three failure paths logging and calling the owner's +0x58 slot; GC/2.7 colours the owner, buffer and locals differently |
| `ig/igA_62194.cpp` | `fn_80062194` | 324 | 89.7 | same lookup-or-create, reference slot swap, optional setter and local release, boolean return; GC/2.7 colours the entry, local and out pointers differently |
| `ig/igA_617f0.cpp` | `fn_800617F0` | 1176 | 93.1 | same ini open/retry/commit structure and calls; GC/2.7 keeps the interned name in a callee-saved register where retail spills it to a stack slot and reloads it, colours the callee-saved set differently, and folds the string header access to `p-8`/`p-4` (the known difference) |
| `ig/igA_622d8.cpp` | `fn_800622D8`, `fn_80062454` | 380, 864 | 96.7, 81.6 | same lookup-or-create with the caller's string slot swap, and the same stream name-list rebuild with the bounds-checked array store and the comma-joined fallback; GC/2.7 folds the string header access to `p-8`/`p-4` (the known difference) and colours the callee-saved set differently |
| `ig/igA_528e8.cpp` | `fn_800528E8` | 220 | 99.1 | same guard, nested element walk and vtable +0x40 call; only the callee-saved colouring of the two loop indices and the two byte offsets is permuted (r29/r30/r31 vs r30/r29/r31) |
| `ig/igA_548f8.cpp` | `fn_800548F8` | 268 | 83.4 | same lazy class-descriptor and command-table registration calls and table offsets; GC/2.7 schedules the global loads and the field stores differently and rematerialises the lazy-global base instead of holding the slot pointer |
| `ig/igA_5463c.cpp` | `fn_8005463C` | 292 | 95.4 | same allocation, retail vtable store, context-slot read and member destructor chain (igRef/igStringRef); GC/2.7 colours the member addresses into registers and folds the string header access to `p-8`/`p-4` (the known difference) |
| `ig/igA_576fc.cpp` | `fn_800576FC` | 172 | 92.8 | same allocation, constructor call, context-slot read and member destructor chain; GC/2.7 folds the string header access to `p-8`/`p-4` (the known difference) and colours the member address differently |
| `ig/igA_57da0.cpp` | `fn_80057DA0` | 300 | 90.3 | same allocation, chained retail vtable stores, context-slot read and member destructor chain (igRef/igStringRef); GC/2.7 colours the member addresses into registers and folds the string header access to `p-8`/`p-4` (the known difference) |
| `ig/igMeta_800130FC.cpp` | `fn_800130FC` | 860 | 73.4 | arena range validator: the control flow, constants and chunk walk follow retail, but mwcc allocates six callee-saved registers where retail uses eight (retail keeps the lbl_801EEB98 and lbl_80232898 table bases live); declaring those bases as locals flips the parameter assignment and scores lower |
| `ig/igA_b4c0.cpp` | `fn_8005B4C0` | 352 | 91.6 | same allocation, chained retail vtable stores, context-slot read and igRef/igStringRef member teardown; GC/2.7 colours the member addresses into registers and folds the string header access to `p-8`/`p-4` (the known difference) |
| `ig/igA_529e4.cpp` | `fn_800529E4` | 280 | 82.4 | same allocation, retail vtable chain, context-slot read and igRef/igStringRef teardown; GC/2.7 folds the string header access to `p-8`/`p-4` (the known difference) and elides some duplicated null checks of the inlined base destructors |
| `ig/igMeta_8001A618.cpp` | `fn_8001A618` | 116 | 96.6 | arena block-size accounting: identical 29 instructions except the pinuse test, where mwcc emits `rlwinm` instead of the retail `extrwi` (same bit and flags); every bitfield and expression spelling tried gave `rlwinm` |
| `ig/igA_5a8b4.cpp` | `fn_8005A8B4` | 36 | 77.8 | same +4 byte load and forwarded context call; GC/2.7 schedules the load after the LR save, retail before it |
| `ig/igA_aff4.cpp` | `fn_8005AFF4`, `fn_8005B074`, `fn_8005B0D8` | 128, 100, 148 | 62.8, 95.8, 94.3 | stream helpers calling the +0x60/+0x4C slots, a function-pointer member at +0x40 and the byte accounting; GC/2.7 colours the arguments and call targets differently and schedules the vtable loads apart |
| `ig/igA_b27c.cpp` | `fn_8005B27C` | 148 | 88.9 | same double +0x60 size read, writer call and position advance; GC/2.7 loads the +0xAC argument before moving the third argument, retail the other way |
| `ig/igA_53be0.cpp` | `fn_80053BE0`, `fn_80053C98` | 184, 256 | 100.0, 88.6 | same pooled create-or-register and context-slot factory shapes with retail vtable chains; GC/2.7 colours the globals, arguments and result differently and folds the string header access to `p-8`/`p-4` (the known difference) |
| `ig/igA_b7b0.cpp` | `fn_8005B7B0` | 432 | 80.1 | same 5-entry command-group registration, list index scan, handler construction and table registration; GC/2.7 colours the many temporaries differently and materialises the table bases per use instead of holding them |
| `ig/igA_636f4.cpp` | `fn_800636F4` | 492 | 82.8 | same include-line sscanf, quote/angle validation, nesting counter, target resolve, fallback name and field propagation with releases; GC/2.7 orders the calls and loads differently and allocates the stack slots in another order |
| `ig/igMeta_800595EC.cpp` | `fn_800595EC` | 216 | 90.4 | instance-size sum over a class's fields: identical instructions; retail keeps the meta pointer in r31 through the ready byte check and copies it to r30 only before the first call, GC/2.7 colours it r30 from the start and reuses r4 for the else value, 4 bytes shorter |
| `ig/igMeta_800596C4.cpp` | `fn_800596C4` | 388 | 95.0 | field-record layout into a caller buffer (header words, per-field size walk, registration table): same instruction sequence and calls; GC/2.7 keeps the output pointer in the argument copy, retail colours it into a separate saved register |
| `ig/igA_1d258.cpp` | `fn_8001D258` | 420 | 96.7 | root string setup; only the string-table singleton creation differs (retail keeps the new object in r0, level 1 keeps it in r3). The unit needs `optimization_level 1` + `peephole on`: only then does GC/2.7 materialise the string header (`addi r4,r3,-8`) as retail does, which may also explain the `fn_80058140` class of rows |
| `ig/igA_1d258.cpp` | `fn_8001D3FC` | 1508 | 90.2 | engine start-up; same calls and control flow, register choice, argument load order and the singleton creation differ |
| `ig/igA_1da3c.cpp` | `fn_8001DA3C` | 1580 | 90.8 | engine shutdown; loop induction variables and the cached owner of the cleared references use other registers |
| `ig/igA_1e258.cpp` | `fn_8001E258` | 1508 | 82.7 | engine exit and meta system teardown; retail strength-reduces the loop offsets into a second register, ours recomputes them |
| `rel/rel_1366c8.cpp` | `fn_1_1368C4` | 316 | 96.7 | same 79 instructions and registers except the loop latch: retail emits `addi r29,r29,16; lwz r0,0(r29)`, GC/2.7 fuses them into `lwzu r0,16(r29)`; every other word matches (pool-array unit) |
| `rel/rel_3ef4.cpp` | `fn_1_3EF4` | 316 | 94.5 | first table loop: same instructions and registers, mwcc schedules the `lwzx`/`add`/two `addi`s in a different order inside the body; the rest of the function matches word for word (pool-table init) |
| `ig/igArena_10760.cpp` | `fn_80010760` | 1024 | 98.0 | arena set-up; the address of the bin loop is folded differently |
| `ig/igArena_10b60.cpp` | `fn_80010B60`, `fn_80010ECC`, `fn_8001157C`, `fn_80011970`, `fn_80011EE0` | 876, 1712, 1012, 1392, 192 | 97.9-100 | chunk checks; `fn_80010ECC` and `fn_80011970` differ in register allocation and one header reload, the other three match |
| `ig/igArena_11fa0.cpp` | `fn_80011FA0` | 3264 | 95.6 | whole-arena check; same walk and asserts, register allocation and header reloads differ |
| `ig/igArena_12c60.cpp` | `fn_80012C60` | 596 | 95.1 | address range list; register allocation only |
| `ig/igArena_14514.cpp` | `fn_80014514` | 796 | 97.4 | trim of the top chunk; register allocation only |
| `ig/igArena_149e8.cpp` | `fn_800149E8`, `fn_80014E1C` | 1076, 264 | 69.1, 90.1 | range trim and bin unlink; register allocation and block order |
| `ig/igArena_16344.cpp` | `fn_80016344` | 508 | 97.5 | chunk header writer; retail widens the `flag2` argument once more |
| `ig/igArena_16540.cpp` | `fn_80016540` | 2452 | 97.2 | arena free; same paths, register allocation and address folding |
| `ig/igArena_16ed4.cpp` | `fn_80016ED4` | 1692 | 96.3 | consolidate; register allocation and address folding |
| `ig/igArena_17570.cpp` | `fn_80017570` | 5124 | 94.3 | arena realloc; same paths and calls, register allocation differs |
| `ig/igArena_14f24.cpp` | `fn_80014F24` | 5152 | 90.2 | arena malloc: same search order and calls; register allocation and address folding differ |
| `ig/igArena_13458.cpp` | `fn_80013458` | 4284 | 94.3 | arena sysmalloc: same paths and calls; register allocation and address folding differ |
| `ig/igArena_18974.cpp` | `fn_80018974` | 2908 | 92.7 | arena memalign: same paths and calls; register allocation and address folding differ |
| `ig/igMeta_80057158.cpp` | `fn_80057158` | 232 | 99.5 | meta registration runner: same getter call through the hidden result pointer, the reference copy/adopt/release sequence and the callback loop; GC/2.7 colours the list pointer and the callback count the other way round (r30/r29 vs retail r29/r30), 5 words of 58 |
| `ig/igMeta_80057240.cpp` | `fn_80057240` | 864 | 88.4 | same builder structure, flag tests, calls and reference sequence; GC/2.7 folds the `lbl_802329D0` base into the load where retail materialises `lis`+`addi`, colours the parameter block and the meta/tmp registers differently, and does not reproduce retail's `a13` pre-load (retail loads `a13[0]` before the loop and calls it twice on entry) |
| `ig/igMeta_80059D78.cpp` | `fn_80059D78` | 340 | 75.0 | recursive class-field debug dump: same prints, allocation, parent-count loop bound, per-field vtable call and free; GC/2.7 colours self/name/depth and the meta/loop registers differently (retail keeps the string base in r27 and the field list in r26), so most words differ only in register numbers |
| `ig/igMeta_80059848.cpp` | `fn_80059848` | 780 | 93.9 | field-layout walker: same kind dispatch, vtable slots, parent-count loop bounds and size-cursor stepping; GC/2.7 colours the arguments and loop counters differently and schedules the two increments and the tail call apart, and the `lbl_802337FC` base folds into the load (the known fold) |
| `ig/igMeta_80059B54.cpp` | `fn_80059B54` | 548 | 90.1 | table-driven variant of the layout walker: same object table index, moving size limit from the table's short array, kind dispatch and vtable slots, exact size; GC/2.7 colours the arguments, table and loop counters differently and schedules the two increments apart |
| `rel/rel_8.cpp` | `fn_1_8` | 512 | 91.5 | same boot sequence (arena carve, heap create, engine init, manager create/run/teardown); GC/2.7 colours the arena/heap temporaries differently and sets up the `OSReport` arguments and the manager-pointer reuse in another order |
| `rel/rel_344.cpp` | `fn_1_344` | 376 | 81.1 | same ctor sequence, vtable stores and 624-entry hash seed loop; retail keeps the table base in r7 and passes the extra `fn_80007024` arguments (0, 0x10, 5) from immediates, GC/2.7 rebuilds the base and materialises the vtable addresses differently |
| `rel/rel_344.cpp` | `fn_1_4BC` | 108 | 44.8 | same three chained base-destructor vtable stores and the conditional `fn_80006E00`; retail re-tests the object after every store (nested ifs), GC/2.7 merges them into one test (0x54 vs 0x6C bytes) |
| `rel/rel_3db0.cpp` | `fn_1_3DEC` | 264 | 56.8 | same heap carve, page alignment and arena create; GC/2.7 spills the live values (system base, size, aligned size, carved base) to a 0x30 frame where retail keeps them in r31/r30/r29 in a 0x20 frame |
| `ig/igA_51390.cpp` | `fn_80051390` | 40 | 80.0 | same 10 instructions; retail issues the first `lwz` before the LR spill, GC/2.7 spills LR first (scheduler); both loads feed `strcmp` the same way |
| `ig/igA_55a78.cpp` | `fn_80055A78` | 108 | 57.4 | same row-reversal loop (width from `_14`, `width >> 1` swaps, bdnz); GC/2.7 colours the volatile registers differently and keeps the high-side index in an extra register |
| `ig/igA_55ae4.cpp` | `fn_80055AE4` | 56 | 71.4 | same 14 instructions; retail loads the pool base offset before the vtable, GC/2.7 hoists the vtable load and sinks the `add` |
| `ig/igA_4fe60.cpp` | `fn_8004FE60` | 232 | 99.4 | same instructions; retail keeps the context pointer in r6 and the old pool in r5, GC/2.7 colours them the other way round (6 words) |
| `ig/igA_50a68.cpp` | `fn_80050A68` | 2344 | 89.0 | same config-read sequence, context stores, pool creation and string releases; GC/2.7 keeps 0x284 more bytes (string-reference temporaries and vtable call setup) |
| `ig/igA_513b8.cpp` | `fn_800513B8` | 1108 | 79.4 | same pool block-statistics dump (block list walk, sorted array, per-block print) and collection sweep; GC/2.7 keeps the pool statistics block in a 0x40 smaller frame and folds two loop counters |
| `ig/igA_513b8.cpp` | `fn_8005180C` | 420 | 81.0 | same de-duplicated collection walk and name formatting; the stack name buffer and the string copy differ by 60 bytes |
| `ig/igMeta_800530DC.cpp` | `fn_800530DC` | 376 | 87.0 | slot rebind plus both array-flavour branches; same calls and control flow, GC/2.7 colours the source/destination bases and the loop index in different callee-saved registers |
| `ig/igMeta_80053254.cpp` | `fn_80053254` | 144 | 73.2 | same preamble and slot rebind as the matched `fn_80053050`; GC/2.7 colours the base and the temporary differently around the tail call |
| `ig/igMeta_800532E4.cpp` | `fn_800532E4` | 228 | 91.9 | same slot print, stride division and element walk; register choice and the u32 divide setup differ |
| `ig/igMeta_800533C8.cpp` | `fn_800533C8` | 184 | 91.9 | same meta guard, element loop and two calls per element; register choice differs |
| `ig/igMeta_80053480.cpp` | `fn_80053480` | 232 | 79.7 | same two meta vtable calls, allocation and igResult stores; GC/2.7 rematerialises the meta base and colours the result and pointer differently |
| `ig/igMeta_80053568.cpp` | `fn_80053568` | 300 | 85.9 | same list addRef, name compare, index store and release; the release is scheduled differently on both exits |
| `ig/igMeta_80053694.cpp` | `fn_80053694` | 344 | 77.6 | same three-branch dispatch and fn_8002B5E8 call sequence; register colouring differs |
| `ig/igMeta_80057900.cpp` | `fn_80057900` | 660 | 65.3 | meta field registration from the lbl_801FA228 tables; same calls and indices, GC/2.7 schedules the field pointer reloads and the table base differently |
| `ig/igMeta_80057C3C.cpp` | `fn_80057C3C` | 120 | 68.1 | entry lookup by identity in the list at +0x14; same walk and two calls, GC/2.7 strength-reduces the item index differently |
| `ig/igMeta_80057CB4.cpp` | `fn_80057CB4` | 156 | 70.9 | entry lookup by name with a create fallback; same strcmp walk, register colouring differs |
| `ig/igMeta_80058A78.cpp` | `fn_80058A78` | 240 | 85.3 | object init from a settings record plus vtable flush; same call sequence, GC/2.7 colours the saved values differently |
| `ig/igMeta_80058B68.cpp` | `fn_80058B68` | 116 | 86.0 | the shortened init with the context arguments swapped; same calls, register choice differs |
| `ig/igMeta_80058BDC.cpp` | `fn_80058BDC` | 208 | 85.9 | object reset and bookkeeping refresh; same four vtable slots and the holder increment, GC/2.7 schedules the vtable loads slightly differently |
| `ig/igMeta_80058CAC.cpp` | `fn_80058CAC` | 168 | 71.4 | one-time default value, size and creator of a meta object; same allocation/read/delete, GC/2.7 folds the meta base reloads |
| `ig/igMeta_80058D54.cpp` | `fn_80058D54` | 64 | 67.8 | returns the pool class meta through the hidden result slot; the header's igMetaObjectRef is one pointer and retail runs no refcount code, so the unit returns a plain pointer wrapper (same ABI), and GC/2.7 materialises the context base differently |
| `ig/igMeta_80058D94.cpp` | `fn_80058D94` | 492 | 80.6 | two field registrations (name intern, string release, field setup); same call sequence and table offsets, register colouring differs |
| `ig/igMeta_80052DFC.cpp` | `fn_80052DFC` | 136 | 70.0 | element-count growth for a serialized slot; same stride call, rounded-up divide and fn_80053480 call, GC/2.7 colours the meta and size differently |
| `ig/igMeta_80052F8C.cpp` | `fn_80052F8C` | 196 | 93.7 | release walk over the array of a serialized slot; same guard, count and per-element release, one register choice differs |
| `ig/igMeta_80054B30.cpp` | `fn_80054B30` | 220 | 98.1 | name intern, string-ref store/release and three field stores; same calls, register choice differs |
| `ig/igMeta_80054C0C.cpp` | `fn_80054C0C` | 144 | 84.3 | element buffer sizing from the owner's stride; same two paths and calls, GC/2.7 keeps the buffer in a register where retail reloads it |
| `ig/igMeta_8005A8D8.cpp` | `fn_8005A8D8` | 192 | 79.7 | addRef/release pair around the out-slot assignment; same sequence, GC/2.7 colours the object and the stored pointer differently |
| `ig/igMeta_8005A998.cpp` | `fn_8005A998` | 188 | 79.2 | the converted-object variant of fn_8005A8D8; same sequence and the same register-colouring difference |
| `ig/igMeta_80050970.cpp` | `fn_80050970` | 244 | 93.9 | clears the context object collection and releases non-current entries; same vtable slots, loop direction and calls, one register choice differs |
| `ig/igMeta_8001CE00.cpp` | `fn_8001CE00` | 1080 | 95.6 | engine context init: same call order, arguments, string offsets and field stores; 8 bytes longer, the `ctx->_18` registry block keeps a different register and branch layout (retail reuses r31 for the registry, GC/2.7 reloads it) |
| `rel/rel_1370f0.cpp` | `fn_1_1370F0` | 140 | 77.0 | body identical; GC/2.7 coalesces `base` and the object pointer into one register, retail keeps both (an extra `r29` copy and `_savegpr_29`) |
| `ig/igA_45f98.cpp` | `fn_80045F98` | 212 | 99.8 | one word in the `memset` argument setup: the scaled index and the data pointer swap registers (`add r3,r3,r6` vs `add r3,r6,r3`), same values |
| `ig/igA_46340.cpp` | `fn_80046340` | 132 | 93.9 | the `_restgpr_29` epilogue setup (`addi r11,r1,32`) is scheduled before the final store pair by retail and after it by GC/2.7; the rest is identical |
| `ig/igMeta_80053808.cpp` | `fn_80053808` | 356 | 93.2 | word compare of two referenced objects with the vtable fallback; same calls and element loop, GC/2.7 walks the two pointers and colours the word index into a different callee-saved register (retail keeps both pointers plus a separate index) |
| `ig/igMeta_80053808.cpp` | `fn_8005390C` | 232 | 96.4 | lookup that rebinds a serialized id and caches the class meta at +0x3C; same guards, singleton vtable call and stores, the id temporary stays in r0 where retail keeps it in r3 |
| `ig/igMeta_80053808.cpp` | `fn_800539F4` | 196 | 97.0 | byte compare of two referenced objects; same length calls and byte loop, GC/2.7 walks the second pointer in r29 where retail keeps it in r3 |
| `ig/igMeta_80053F08.cpp` | `fn_80053F08` | 548 | 66.4 | igMetaField meta initialiser: same call sequence, table offsets and field stores; GC/2.7 colours the meta, the list index and the table base into different callee-saved registers throughout |
| `ig/igA_541bc.cpp` | `fn_800541BC` | 228 | 92.5 | name lookup over two parallel arrays; same strcmp walk, string release and result stores, register choice differs |
| `ig/igA_541bc.cpp` | `fn_800542A0` | 136 | 79.7 | id lookup; same guard, element scan and out store, GC/2.7 keeps the out pointer in r3 (retail r31) and colours the index and data base differently |
| `ig/igA_541bc.cpp` | `fn_80054328` | 724 | 77.2 | map entry builder (intern, array sizing, per-element ref assignments); same call sequence and refcount blocks, register colouring and the pool reload order differ |
| `ig/igA_552e0.cpp` | `fn_800552E0` | 644 | 87.6 | gathers strings through stream vtable 0xD8, joins them with sprintf and interns the result; same slots, refcount blocks and loop, register colouring differs |
| `ig/igA_552e0.cpp` | `fn_80055564` | 172 | 85.8 | writes a run of items through vtable 0xD4 accumulating the returned sizes; same calls and offsets, register choice differs |
| `ig/igA_552e0.cpp` | `fn_80055650` | 64 | 62.2 | forwards to stream vtable 0xD8 at a byte offset; same one call, GC/2.7 swaps the this/argument registers (retail keeps self in r3 and saves an unused r31) |
| `ig/igA_569bc.cpp` | `fn_800569BC` | 172 | 89.2 | recursive descent to the child that holds a target offset; same size accounting and recursion, GC/2.7 schedules the running size differently |
| `ig/igA_569bc.cpp` | `fn_80056A68` | 128 | 91.5 | recursive subtree size (1 plus every child); same loop and recursion, register choice differs |
| `ig/igA_56b84.cpp` | `fn_80056B84` | 292 | 91.2 | field-list rebuild from the parent's list, then reset and child release; same loads, refcount release and list calls, register colouring differs |
| `ig/igA_56b84.cpp` | `fn_80056CA8` | 188 | 99.4 | class registration and child-tree walk; same calls in the same order, one register choice differs |
| `ig/igA_56d98.cpp` | `fn_80056DF4` | 172 | 87.3 | addRef of the child list and of every field pointing back at self; same guards and increments, register colouring differs |
| `ig/igA_56d98.cpp` | `fn_80056EA0` | 280 | 61.9 | registers a value and its parent chain in the context array; same searches, insertion and count reloads, GC/2.7 colours the indices differently |
| `ig/igA_56d98.cpp` | `fn_80056FB8` | 112 | 99.96 | counts fields whose ready byte is clear; same loop, one index register differs |
| `ig/igA_56d98.cpp` | `fn_80057028` | 232 | 76.4 | stores and repairs the object's index in the context list; same indexOf calls and reload, register choice differs |
| `ig/igA_56d98.cpp` | `fn_80057110` | 72 | 99.9 | result store guarded by the default value and the abstract flag; every path stores the failure global, one register differs |
| `ig/igA_565ac.cpp` | `fn_800565F4` | 128 | 91.1 | registers a field at an index, growing the list when needed; same size probe, grow call and store, register choice differs |
| `ig/igA_565ac.cpp` | `fn_80056688` | 52 | 83.8 | name lookup through fn_8004606C with the global table; same two loads and call, GC/2.7 materialises the table base differently |
| `ig/igA_565ac.cpp` | `fn_800566BC` | 124 | 96.6 | creator loop registering each returned field; same indirect calls and registration, one register differs |
| `ig/igA_565ac.cpp` | `fn_80056738` | 152 | 88.4 | named field table walk (names, slots, offsets); same indices, calls and order, register colouring differs |
| `ig/igA_565ac.cpp` | `fn_800567D0` | 396 | 68.6 | assigns the instance offset of every field (alignment, slot index, owner link, max size/end, ready flag); same operations in the same order, register allocation differs throughout |
| `ig/igA_5e698.cpp` | `fn_8005E698` | 696 | 90.0 | classifies one IGB name (cached prefix lengths, intern, type tag, list insert); same calls in the same order, register allocation differs |
| `ig/igA_5e950.cpp` | `fn_8005E950` | 560 | 71.8 | walks a named context section, builds the object and recurses per element; same call sequence and refcount blocks, GC/2.7 keeps the element and object references in different callee-saved registers |
| `rel/rel_760.cpp` | `fn_1_760` | 2300 | 99.3 | 571/575 words: the `fn_1_1254` argument setup swaps `mr r3,r30` with the context load, and the secondary-vtable call keeps the vtable in r5 instead of r12; same instructions and values, only registers and one schedule slot differ |
| `ig/igMeta_8006119C.cpp` | `fn_8006119C` | 528 | 96.3 | string builder with per-entry sprintf and intern tail: same instruction sequence, calls and offsets; retail's frame is 0x160 (a 0xE0 stack area nothing reads) against 0x70, and GC/2.7 colours every callee-saved register the other way (params r26-r31, loop r23-r25 in retail), unchanged by a return-by-value StringRef or an explicit refcount tail |
| `ig/igMeta_8005AA98.cpp` | `fn_8005AA98` | 788 | 77.5 | container get-or-create: same calls, refcount blocks, grow guard and match loop; retail keeps the list ref in a stack slot (inlined `igRef`) and colours the saved registers differently, and the 0xE0 frame area of the TU family is absent |
| `ig/igMeta_80055CDC.cpp` | `fn_80055CDC` | 448 | 90.0 | meta field-set registration: same call order, indices and flag stores; GC/2.7 colours the object/count registers differently and schedules the flag stores apart |
| `ig/igMeta_80055CDC.cpp` | `fn_80055E9C` | 92 | 78.8 | lazy singleton of a built map; same guard, builder arguments and store, GC/2.7 materialises the two global bases in a different order |
| `ig/igMeta_80055CDC.cpp` | `fn_80055EF8` | 184 | 70.6 | reference copy into an out slot; same addRef/release sequence, GC/2.7 keeps the temporary in a register where retail keeps it in a stack slot |
| `ig/igMeta_8005606C.cpp` | `fn_8005606C` | 320 | 90.4 | meta object constructor: same vtable store, field zeroing, empty-string intern/release and defaults; GC/2.7 colours the object/string registers differently |
| `ig/igMeta_8005606C.cpp` | `fn_800561D8` | 244 | 86.6 | instantiate-from-meta: same flag guard, hook recursion, abstract test, factory branches and registration; register allocation differs |
| `ig/igMeta_8005606C.cpp` | `fn_800562CC` | 196 | 83.3 | the same instantiate path without the global-settings branch; register allocation and the vtable call setup differ |
| `ig/igMeta_8005606C.cpp` | `fn_80056390` | 204 | 90.6 | instance setup from a meta object: same context registration, field copies and per-field loop; GC/2.7 orders the copies and colours the loop registers differently |
| `ig/igMeta_8005606C.cpp` | `fn_8005645C` | 132 | 91.6 | recursive instance-size sum; same flag guard, list walk and accumulation, one register choice differs |
| `ig/igMeta_80051FB8.cpp` | `fn_80051FB8` | 356 | 83.0 | applies a bit-flagged context entry to each distinct meta of an object list: same vtable slots, duplicate scan and guard; GC/2.7 colours the loop and mask registers differently and keeps a smaller frame |
| `ig/igA_4ff48.cpp` | `fn_8004FF48` | 2600 | 78.0 | context and pool initialiser: the same calls with the same arguments, but GC/2.7 keeps more values live across the pool setup and rematerialises the string base instead of holding it in one register, so nearly every word differs by register or schedule |
| `ig/igA_5211C.cpp` | `fn_8005211C` | 864 | 66.0 | memory pool statistics printer: same vtable slots, loop and branches, and each format argument is the retail one; GC/2.7 colours the string base, pool and result registers differently, so every difference is a register choice or a schedule move |
| `ig/igMeta_80069CA4.cpp` | `fn_80069CA4`, `fn_80069D88`, `fn_80069E6C` | 228 each | 98.8 | identical string-compare helpers: same `fn_8004612C` calls with the same arguments, same releases and the same compare/branch tree; retail keeps the first pointer live in r31 across the second call and materialises the string header in r4 (`subi r4,r31,8`), GC/2.7 spills it and folds both header accesses onto the pointer (165 vs 171 words, temp stack slots 8/0xC swapped) |
| `ig/igMeta_80069194.cpp` | `fn_80069194` | 140 | 57.0 | meta field registration (intern, register, set, describe): same calls and arguments traced from the asm, GC/2.7 rematerialises the table base per use where retail hoists it into r31 |
| `ig/igMeta_80070EDC.cpp` | `fn_80070EDC` | 140 | 57.0 | same field-registration shape with the table at lbl_801FD560 (offsets 0x28, 0x34/38/3C), same base-hoist difference |
| `ig/igMeta_800717D0.cpp` | `fn_800717D0` | 140 | 57.0 | same field-registration shape with the table at lbl_801FD798 (offsets 0x24, 0x30/34/38), same base-hoist difference |
| `ig/igMeta_80072174.cpp` | `fn_80072174` | 140 | 57.0 | same field-registration shape with the table at lbl_801FD9D0 (offsets 0x28, 0x34/38/3C), same base-hoist difference |
| `ig/igMeta_80072B24.cpp` | `fn_80072B24` | 140 | 57.0 | same field-registration shape with the table at lbl_801FDC10 (offsets 0x28, 0x34/38/3C), same base-hoist difference |
| `ig/igMeta_8006A66C.cpp` | `fn_8006A66C` | 300 | 90.5 | string-buffer insert/replace at a position: same branches, memcpy calls and lengths; GC/2.7 colours the saved registers one lower and keeps a 0x30 frame against retail's 0x20 |
| `ig/igMeta_8006A798.cpp` | `fn_8006A798` | 76 | 96.6 | lowercase-in-place loop: same ctype test and store, GC/2.7 emits an `extsb` for the index where retail has one `clrlwi` (4 bytes) |
| `ig/igMeta_8006D4DC.cpp` | `fn_8006D4DC` | 276 | 95.4 | field registration with two lazy globals: retail holds the `lbl_8020C9F0` base in `r31` across the calls, GC/2.7 rematerialises it (`lis`/`addi`) at the first use, 8 bytes longer |
| `ig/igMeta_8006C988.cpp` | `fn_8006C988` | 92 | 90.8 | guard + vtable +0x58 call; GC/2.7 schedules the buffer reload differently |
| `ig/igMeta_8006C988.cpp` | `fn_8006C9E4` | 184 | 81.3 | buffer and hash reset; GC/2.7 reorders the reloads around the two resize calls |
| `ig/igMeta_8006C988.cpp` | `fn_8006CAC8` | 76 | 83.4 | empty-string count loop; GC/2.7 keeps the counter and pointer in other registers |
| `ig/igMeta_8006C988.cpp` | `fn_8006CB14` | 276 | 86.6 | index-to-offset resolve; register allocation and branch layout differ |
| `ig/igMeta_8006C988.cpp` | `fn_8006CC28` | 76 | 89.5 | bounds-checked string pointer; GC/2.7 orders the two guards differently |
| `ig/igMeta_8006C988.cpp` | `fn_8006CC74` | 200 | 79.7 | append with capacity growth; GC/2.7 colours the saved length and buffer differently |
| `ig/igMeta_8006C988.cpp` | `fn_8006CD8C` | 300 | 91.6 | hash-then-linear name lookup; register allocation differs, same calls and probes |
| `ig/igMeta_8006C988.cpp` | `fn_8006CEB8` | 100 | 71.8 | next-string offset scan; GC/2.7 turns the counted loop into bdnz with another layout |
| `ig/igMeta_8006C988.cpp` | `fn_8006CF1C` | 116 | 69.1 | string hash modulo bucket count; GC/2.7 colours the accumulator and pointer differently |
| `ig/igMeta_8006C988.cpp` | `fn_8006CF90` | 220 | 64.0 | hash insert with grow-at-half; GC/2.7 colours the probe index and slot pointer differently |
| `ig/igMeta_8006C988.cpp` | `fn_8006D06C` | 408 | 81.2 | hash rebuild; same calls, GC/2.7 schedules the loop and refcount release differently |
| `ig/igMeta_8006DC30.cpp` | `fn_8006DC30` | 100 | 87.0 | entry-buffer resize; GC/2.7 reorders the capacity reload |
| `ig/igMeta_8006DC30.cpp` | `fn_8006DDC0` | 392 | 87.9 | range lookup by hash slot; register allocation and the backward scan layout differ |
| `ig/igMeta_8006DC30.cpp` | `fn_8006DF48` | 192 | 88.7 | two vtable dispatches with an aggregate out slot; GC/2.7 colours the saved arguments differently |
| `ig/igMeta_8006DC30.cpp` | `fn_8006E008` | 132 | 70.0 | find-or-create forward; GC/2.7 schedules the two vtable loads apart |
| `ig/igMeta_8006DC30.cpp` | `fn_8006E08C` | 268 | 89.1 | append record and register; same calls, GC/2.7 materialises the buffer pointer differently |
| `ig/igMeta_8006DC30.cpp` | `fn_8006E1D4` | 220 | 64.0 | hash insert with grow-at-half; GC/2.7 colours probe index and slot pointer differently |
| `ig/igMeta_8006DC30.cpp` | `fn_8006E2B0` | 364 | 74.6 | hash rebuild and stride computation; same calls, loop and register allocation differ |
| `ig/igMeta_8006D5F8.cpp` | `fn_8006D61C` | 140 | 96.8 | intern through the lazy `lbl_802333A8` table: same calls, GC/7.2 tests the allocation result in place (`cmplwi`) where retail moves it to r0, and stores the null result early instead of sharing the tail store |
| `ig/igHeap_800731B0.cpp` | `fn_800731B0` | 116 | 81.0 | bin index by normalising shifts and counting; same arithmetic, GC/2.7 keeps the running value and the shift total in swapped registers (r4/r5) |
| `ig/igHeap_800731B0.cpp` | `fn_800732B4` | 716 | 85.3 | segment grow (sbrk, fencepost, old top release); same calls, branches and chunk fields, GC/2.7 colours the many locals differently |
| `ig/igHeap_800731B0.cpp` | `fn_80073580` | 196 | 99.8 | trim: the `(topsize - pad) + page` sum lands in r0 in retail and r3 in GC/2.7; two words, same result |
| `ig/igHeap_800731B0.cpp` | `fn_80073644` | 1152 | 23.4 | malloc: same fastbin/tree/bitmap/top algorithm and chunk fields; GC/2.7 does not merge the repeated split tails, so 338 instructions instead of 288 |
| `ig/igHeap_800731B0.cpp` | `free` | 360 | 51.4 | fastbin insert, backward/forward coalesce and top path in the same order; GC/2.7 keeps different registers and does not share the tails |
| `ig/igHeap_800731B0.cpp` | `fn_80073C2C` | 376 | 51.4 | consolidate all bins into the unsorted list; same loop and merges, register allocation differs |
| `ig/igHeap_800731B0.cpp` | `fn_80073DA4` | 612 | 84.0 | realloc: same in-place/next-merge/copy paths and calloc-style word copy; GC/2.7 schedules the header tests differently |
| `ig/igHeap_800731B0.cpp` | `fn_80074008` | 184 | 95.8 | calloc: same allocation plus unrolled clear of up to nine words; the size test order differs by two words |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80066EF0`, `fn_80066FC0` | 60 each | 38.7 | 64-bit difference of the two 32-bit pointers at 0x20/0x1C; retail materialises it with the subfc/subfe sign-extension dance, GC/2.7 folds the same value to a short sequence |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80066F2C` | 76 | 95.5 | 64-bit sum of `(header & 0x7FFFFFFF)` until the current pointer reaches 0xC; same loop, carry chain scheduled differently |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80066F78` | 72 | 99.4 | `u64 at 0x10 - vtable[0xAC]()`; one word differs in the return pair order |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80066FFC` | 140 | 83.4 | allocate `unk18` bytes aligned to `unk8`, push the block header; same fields and stores, GC/2.7 hoists the mask differently |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067088` | 104 | 89.8 | the same allocation with the size as an argument; register choice differs |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_800670F0` | 136 | 73.2 | the same allocation with a minimum alignment; GC/2.7 orders the `max` clamp and the zero-size test differently |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067178` | 164 | 93.5 | `n * elem` zeroed allocation; same clamp and memset, one extra word in the alignment mask |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_8006721C` | 184 | 88.9 | the same zeroed allocation with a minimum alignment; same calls |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_800672D4` | 196 | 81.1 | vtable allocate/capacity/size + copy and release of the source; same four calls, different register colours |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067398` | 200 | 81.1 | the aligned variant through vtable +0xB8; same calls |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067460` | 424 | 50.5 | bulk allocate of `count` blocks: same size sum, alignment loop and two fallback paths; GC/2.7 keeps the header cursor and block cursor in swapped registers |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067608` | 524 | 59.8 | bulk allocate with per-block alignment; same loops and three paths, register allocation differs throughout |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_80067814` | 148 | 93.3 | find the block containing an offset and return the remaining size; same walk |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_800678A8` | 64 | 36.9 | range test `unkC <= arg1 <= unkC + u64 at 0x10`; retail builds the 64-bit sum then compares 64-bit, GC/2.7 folds it to a 32-bit compare |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_800678E8` | 224 | 77.0 | release `count` blocks and coalesce the busy tail; same list walk and markers |
| `ig/igMemoryPool_80066EF0.cpp` | `fn_800679C8` | 232 | 87.9 | release one block, walking busy headers; same markers |
| `rel/rel_3618.cpp` | `fn_1_3618` | 564 | 97.3 | boot frame step: same calls, loops, vtable slots and arguments; the `0.0f`/`30.0f`/`2^52+2^31` constants live in this TU's `.rodata` at 0x8/0xC/0x10 (owned by the shared auto rodata unit), so mwcc pools its own copy for the double conversion, the boot list loads as `lwz r0; mr r31` instead of `lwz r31`, and the zero store uses `mr r30,r29` instead of `li r30,0` |
| `rel/rel_8f94.cpp` | `fn_1_8F94` | 136 | 62.7 | clears four parallel 0x80-word arrays at `lbl_1_bss_F18` + 8/0x608/0xC08/0x1208 for the selected 0x200-byte slot: same stores (the four zero registers even match), but the pointer setup is reassociated (`base+offset` first, then the constant adds) and GC/2.7 keeps the four bases in volatile r3/r9/r10/r11 instead of retail's saved r10/r11/r12/r31; four shapes tried, all worse |
| `rel/rel_9214.cpp` | `fn_1_9214` | 376 | 60.0 | work-queue range walk (fn_1_6EE4, slot callback, object/argument store, base-name scan, queue advance): same operations and offsets, but GC/2.7 colours the loader and the three parallel-table bases into different saved registers and folds `loader+count*4` into two `lwz` where retail materialises each base and uses `lwzx`, so the whole function shifts by register names |
| `ig/igA_800649C8.cpp` | `fn_800649C8` | 440 | 12.0 | resource manager setup: same factory/refcount/container calls in the same order; GC/2.7 schedules the refcount blocks and the container append differently |
| `ig/igA_800649C8.cpp` | `fn_80064B80` | 332 | 92.9 | lazy create, string intern and log flush; same calls and fields, register allocation differs |
| `ig/igA_800649C8.cpp` | `fn_80064CCC` | 264 | 7.8 | teardown through two vtable slots; same calls and fields, different schedule |
| `ig/igA_800649C8.cpp` | `fn_80064DD4` | 160 | 10.0 | destructor: same releases; mwcc inlines fn_80064CCC here while retail calls it (it lived in another TU), behaviour identical |
| `ig/igA_800649C8.cpp` | `fn_80064E74` | 648 | 83.4 | clone the meta object at +0x34 and register the instance; same calls and field stores, schedule differs |
| `ig/igA_800649C8.cpp` | `fn_800650FC` | 756 | 85.3 | the same clone with the extra locked vtable path; same branches and calls |
| `ig/igA_800649C8.cpp` | `fn_800653F0` | 288 | 26.4 | "%s/%s" name through vtable +0x68; same calls, different register use and buffer addressing |
| `ig/igA_80064240.cpp` | `fn_80064240` | 392 | 14.3 | registers three meta objects and their tables; same calls and arguments, register allocation differs |
| `ig/igA_80064240.cpp` | `fn_800645A8` | 280 | 24.3 | report printer: same level table, format calls and stack-trace note; switch lowering differs |
| `ig/igA_80064240.cpp` | `fn_80064748` | 384 | 44.8 | reads the report level from the config and maps five strings; same calls, one extra guard word |
| `ig/igA_80064240.cpp` | `fn_800648F4` | 176 | 38.9 | name lookup: same strcmp/registry branch and addRef; GC/2.7 keeps fewer temporaries |
| `ig/igA_8006B524.cpp` | `fn_8006B524` | 100 | 92.0 | table constructor; retail materialises the owner slot differently |
| `ig/igA_8006B524.cpp` | `fn_8006B5DC` | 168 | 92.9 | create/delete the global instance; one refcount block scheduled differently |
| `ig/igA_8006B524.cpp` | `fn_8006B684` | 172 | 74.4 | locked lookup wrapper; same calls, lock temporaries coloured differently |
| `ig/igA_8006B524.cpp` | `fn_8006B730` | 200 | 78.0 | locked insert wrapper; same calls and field stores |
| `ig/igA_8006B524.cpp` | `fn_8006B7F8` | 172 | 74.4 | locked erase wrapper; same calls |
| `ig/igA_8006B524.cpp` | `fn_8006B8A4` | 220 | 76.4 | unlink one node; same list surgery and call |
| `ig/igA_8006B524.cpp` | `fn_8006B980` | 188 | 70.2 | binary search; same loop, key compare and refcount bump, index registers differ |
| `ig/igA_8006B524.cpp` | `fn_8006BA3C` | 112 | 7.4 | erase one entry and shrink the step; same memmove and fields, retail keeps the element pointer live across the count store |
| `ig/igA_8006B524.cpp` | `fn_8006BAAC` | 188 | 89.4 | insert with growth; same memmoves and counters |
| `ig/igA_800680A0.cpp` | `fn_800680A0` | 616 | 3.9 | push through two locked sub-objects; same calls and fields, the page-scan loop and register colours differ |
| `ig/igA_800680A0.cpp` | `fn_80068308` | 76 | 68.4 | equals test through slot +0x6C; one word differs |
| `ig/igA_800680A0.cpp` | `fn_80068354` | 272 | 47.1 | pop with two locks; same calls, different schedule |
| `ig/igA_800680A0.cpp` | `fn_80068464` | 48 | 66.7 | forwards slot +0x6C; register choice |
| `ig/igA_800680A0.cpp` | `fn_80068494` | 224 | 30.9 | ring reallocation with two memmove paths; same calls and fields, different schedule |
| `ig/igA_800680A0.cpp` | `fn_80068574` | 260 | 46.2 | seek with a lock pair; same calls, the growth check is ordered differently |
| `ig/igA_8006F054.cpp` | `fn_8006F054` | 268 | 80.9 | copy a range into the 64 MB page table, allocating pages on demand; same calls and arguments, different loop registers |
| `ig/igA_8006F054.cpp` | `fn_8006F160` | 224 | 66.0 | range-present check; same loop and calls, page/offset registers differ |
| `ig/igA_8006F054.cpp` | `fn_8006F240` | 320 | 73.2 | first-fit search over the page table; same page walk and calls |
| `ig/igA_800658A4.cpp` | `fn_800658A4` | 736 | 10.7 | merge sub-objects by name; same calls and refcount sequence, different register allocation |
| `ig/igA_800658A4.cpp` | `fn_80065B84` | 552 | 21.6 | rebuild the default object graph; same vtable slots and lookups |
| `ig/igA_800658A4.cpp` | `fn_80065DAC` | 156 | 8.1 | resolve the name and finalise the object; same calls |
| `rel/rel_432c.cpp` | `fn_1_432C` | 224 | 87.1 | manager teardown: same 11-slot release loop (vtable +0x7C through a hidden return buffer, fn_1_4A48, clear), allocator loop and fn_1_1367F4; GC/2.7 schedules the vtable load and the two loop counters differently |
| `rel/rel_445c.cpp` | `fn_1_445C` | 144 | 81.6 | memory-system shutdown: same vtable +0xC call, rodata sum + 0xE78 deallocation and vtable +0x7C call; GC/2.7 rematerialises the lbl_1_bss_760 base after the calls instead of holding it in a saved register, so the prologue differs |
| `rel/rel_4768.cpp` | `fn_1_4768` | 244 | 71.6 | handle-pool mode switch: same 11-handle loop, 4 allocator objects and mode store; GC/2.7 reorders the loop counters and vtable loads (same calls and offsets) |
| `rel/rel_4768.cpp` | `fn_1_485C` | 492 | 68.3 | pool handle creation: same name format, heap-or-global allocation and five setup virtuals; the retail stack frame keeps the sprintf buffer and return buffers in different slots, so the whole function shifts |
| `rel/rel_4768.cpp` | `fn_1_4A48` | 272 | 76.1 | pool handle destruction: same flag test, four virtuals, refcount release and optional deallocation; register allocation and schedule differ |
| `rel/rel_4768.cpp` | `fn_1_4BD0` | 64 | 95.9 | one virtual on a pooled handle; one word differs in the null test schedule |
| `rel/rel_901c.cpp` | `fn_1_901C` | 292 | 53.2 | table-slot registration: same full check, mode test, pool lookup, fn_1_6DD8 call and three parallel stores; GC/2.7 colours the five arguments into different saved registers and computes the slot offsets separately |
| `rel/rel_901c.cpp` | `fn_1_9140` | 104 | 67.2 | two `strstr` tests on a path; same strings and short-circuit, GC/2.7 colours the base and result registers differently |
| `rel/rel_7cf80.cpp` | `fn_1_7CF90` | 80 | 75.0 | constructor: same owner store, flag clear, three float stores and fn_1_7D01C call; GC/2.7 materialises the rodata address in an extra register for the shared `lfs` |
| `rel/rel_7cf80.cpp` | `fn_1_7CF80`, `fn_1_7CF88` | 8 each | n/a | adjustor thunks (`this - 4` then tail call); GC/2.7 emits a full call frame instead of retail's `b`, so objdiff cannot align the two 2-instruction functions |
| `rel/rel_6c664.cpp` | `fn_1_6C664` | 16 | 85.0 | vtable install at +0; one word differs in how the table address is materialised |
| `rel/rel_14497c.cpp` | `fn_1_14497C` | 36 | 88.9 | four-argument constructor; same stores and offsets, one address setup scheduled differently |
| `rel/rel_f75c8.cpp` | `fn_1_F75C8` | 148 | 94.3 | refcounted member release, clear, dead second release and fn_1_8E10 call; same instructions, the retail reload of the cleared field is scheduled before the store |
| `ig/igA_8006F3B8.cpp` | `fn_8006F3B8` | 444 | 63.2 | debug dump of the page-tag table; same loops, format offsets and sink vtable call, register allocation differs |
| `ig/igA_8006F3B8.cpp` | `fn_8006F574` | 360 | 69.0 | dump of one address window; same page walk, bounds and formats, different schedule |
| `ig/igA_8006F790.cpp` | `fn_8006F790` | 24 | 100.0 | 2-bit tag read; matches, the unit stays equivalent for the other three |
| `ig/igA_8006F790.cpp` | `fn_8006F7A8` | 40 | 100.0 | 2-bit tag write; matches |
| `ig/igA_8006F790.cpp` | `fn_8006F7D0` | 96 | n/a | fill a run of tags; retail keeps the loop counter in the condition, no diff row was produced |
| `ig/igA_8006F790.cpp` | `fn_8006F830` | 144 | 22.2 | compare a run against a value; same loop and early exits, mwcc hoists the count test |
| `ig/igA_8006F790.cpp` | `fn_8006F8C0` | 96 | 21.0 | tag histogram; same table read and increment, different index registers |
| `ig/igA_8006FA80.cpp` | `fn_8006FA80` | 76 | 99.4 | refresh the cached handle from vtable +0x9C; same call and store |
| `ig/igA_8006FA80.cpp` | `fn_8006FACC` | 172 | 94.7 | locked push of a refcounted object; same lock pair, growth test and store |
| `ig/igA_8006FA80.cpp` | `fn_8006FB78` | 180 | 91.8 | locked remove; same linear search, erase call and unlock |
| `ig/igA_8006FA80.cpp` | `fn_8006FC2C` | 56 | 77.9 | lock enter with a hidden result; same vtable call |
| `ig/igA_8006FA80.cpp` | `fn_8006FC64` | 152 | 72.1 | create the singleton, stamp it, publish and release one reference; same calls |
| `ig/igA_8006FA80.cpp` | `fn_8006FCFC` | 188 | 78.5 | release the singleton and its cached object; same refcount masks and calls |
| `ig/igA_800692B0.cpp` | `fn_800692B0` | 56 | 100.0 | lifecycle hook: reset the arena then notify; byte-identical source shape |
| `ig/igA_800692B0.cpp` | `fn_800692E8` | 68 | 87.9 | notify then clear vtable slot +0x80; same calls |
| `ig/igA_800692B0.cpp` | `fn_8006932C` | 176 | 94.6 | intern a string and swap it into *out; same lazy table, lookup and release |
| `ig/igA_800692B0.cpp` | `fn_800693DC` | 200 | 92.0 | intern *str into an array slot; same table ensure, swap and release |
| `ig/igA_800692B0.cpp` | `fn_800694A4` | 128 | 88.9 | refcounted slot assignment; same bump, release and store |
| `ig/igA_800692B0.cpp` | `fn_80069524` | 36 | 100.0 | refcounting copy; byte-identical source shape |
| `ig/igA_800699AC.cpp` | `fn_800699AC` | 204 | 90.0 | intern the string at self+0x20 into a slot; same table ensure, swap and release |
| `ig/igA_800699AC.cpp` | `fn_80069B68` | 216 | 88.1 | build two strings then compare them; same three calls, the null cases are computed exactly as retail |
| `ig/igA_80069550.cpp` | `fn_80069550` | 168 | 92.6 | intern a key into self+0x20; same lazy table, swap and release |
| `ig/igA_80069550.cpp` | `fn_800695F8` | 144 | 85.5 | aligned size of the interned string; same guard, build and release |
| `ig/igA_80069550.cpp` | `fn_80069688` | 604 | 52.8 | intern a counted string, copying it when no NUL is inside the count; same scan, endian hook and return size |
| `ig/igA_80069550.cpp` | `fn_800698E4` | 192 | 68.4 | serialise a string as [aligned size][text]; same null case, endian hook and padding |
| `ig/igA_8006A9A4.cpp` | `fn_8006A9A4` | 88 | 63.4 | pick one of four format strings and append it; same selection tree |
| `ig/igA_8006A9A4.cpp` | `fn_8006A9FC` | 140 | 100.0 | varargs entry: standard va_start save area, then fn_8006AA88; byte-identical |
| `ig/igA_8006A9A4.cpp` | `fn_8006AA88` | 140 | 85.6 | vsprintf into 2 KB then append (clamped to 0x7FF); same clamp and calls |
| `ig/igA_8006A9A4.cpp` | `fn_8006AB14` | 164 | 84.4 | trim trailing path separators and append the prefix; same backward scan |
| `ig/igA_8006A9A4.cpp` | `fn_8006ABB8` | 208 | 73.8 | format a substring through a temp buffer and append it; same range checks and temp release |
| `ig/igA_8006A9A4.cpp` | `fn_8006AC88` | 480 | 78.7 | intern a path list then re-split the path on the separator; same loops, table and release |
| `ig/igA_8006EB30.cpp` | `fn_8006EB30` | 244 | 80.8 | signed seek with a retry at 0 when the position call fails; same vtable slots and arguments |
| `ig/igA_8006EB30.cpp` | `fn_8006EC24` | 464 | 74.8 | resolve a position and adjust it through the stream slots +0x30/+0x54/+0x58/+0x74/+0x50; same branches and arguments |
| `ig/igA_8006EB30.cpp` | `fn_8006EDF4` | 228 | 62.4 | read a range into a result through +0x50/+0x74/+0x78; same position test and result global |
| `ig/igA_8006EB30.cpp` | `fn_8006EED8` | 60 | 77.3 | read one byte through +0x74, mapping 0 to -1 |
| `ig/igA_8006EB30.cpp` | `fn_8006EF14` | 32 | 87.5 | return a global pointer unless it is -1 |
| `ig/igA_80065E98.cpp` | `fn_80065E98` | 156 | 87.8 | allocate and build a 0x48-byte object, take the default-value slot, destroy the temporary; same fields and calls |
| `ig/igA_80065E98.cpp` | `fn_80065F34` | 616 | 88.3 | destructor releasing eleven fields in reverse order then deleting on a positive flag; same order and release kinds (object refcount vs string header) |
| `ig/igA_80065520.cpp` | `fn_80065520` | 456 | 78.1 | remove one registry entry by name when its +0x30 count reaches 0; same lookup, container erase and releases |
| `ig/igA_80065520.cpp` | `fn_800656E8` | 224 | 83.2 | clear the registry container and the current entry; same loops and releases |
| `ig/igA_80065520.cpp` | `fn_800657C8` | 200 | 90.6 | drop every entry the predicate accepts, from the end; same erase and releases |
| `ig/igA_80068A9C.cpp` | `fn_80068A9C` | 504 | 92.9 | register one engine class and twelve properties, creating default objects lazily; same entries, fields and factory store |
| `ig/igA_4b2e0.cpp` | `fn_8004B2E0` | 76 | 99.5 | same 19 instructions; retail loads the vtable into r12 before the +0xE4 load, GC/2.7 uses r5 as the intermediate (the call target is r12 in both) |
| `ig/igA_8004E358.cpp` | `fn_8004E358` | 316 | 89.0 | same size, structure and calls; the first loop swaps the index and entry registers (retail i=r27, entry=r28; GC/2.7 the reverse), the second loop matches |
| `ig/igA_8004E358.cpp` | `fn_8004E494` | 176 | 90.3 | virtual call at vtable +0x68: retail loads the vtable into r12, GC/2.7 into r4 (same two dependent loads); the rest is identical |
| `rel/rel_1792ec.cpp` | `fn_1_1792EC` | 96 | 99.6 | same 25 instructions; retail loads the owner vtable into r12 before the +0x2C slot, GC/2.7 uses r5 as the intermediate |
| `rel/rel_179780.cpp` | `fn_1_179780` | 304 | 73.5 | tagged-value read: the tag/offset extraction is confirmed (union of a 32-bit word with `tag:8; offset:24`), but GC/2.7 keeps it in one register while retail spills the tag byte and rebuilds the word with `rlwimi`, 0x40 bytes shorter overall |
| `rel/rel_179cdc.cpp` | `fn_1_179CDC` | 440 | 67.1 | same table lookup, tag switch and string compare as `fn_1_179780`; same spill/rebuild difference, 0x18 bytes shorter |
| `ig/igA_4b198.cpp` | `fn_8004B198` | 60 | 92.0 | forwards two arguments to virtual slot +0xBC of the singleton at lbl_802334E4; retail loads the singleton into r3 and the vtable into r12, GC/2.7 keeps them in two temporaries and copies to r3 (one extra `mr`) |
| `ig/igA_80066334.cpp` | `fn_80066334` | 796 | 68.6 | register one engine class and sixteen properties, creating default objects lazily; same entries, fields and calls, register allocation and address re-materialisation differ |
| `ig/igA_8006684C.cpp` | `fn_8006684C` | 152 | 63.1 | format a 16-bit value into a 0x400 buffer and hash it through the lazily created string table; same calls and arguments, retail also tests the always-true buffer address |
| `ig/igA_80066AD0.cpp` | `fn_80066AD0` | 188 | 85.1 | factory: allocate 0x34, construct, read the context slot at +0x390, release the +0x0C string and delete; the vtable stores of the dying object are elided |
| `ig/igA_80067B28.cpp` | `fn_80067B28` | 68 | 74.3 | forward (a, b, c, used, 0, limit - used, d) to the draw helper; same arguments, register allocation differs |
| `ig/igA_80067BE4.cpp` | `fn_80067BE4` | 200 | 91.8 | pool factory: allocate, install vtable, read context +0x390, release the +0x28 object, free; retail tests the member address before the release |
| `ig/igA_80068680.cpp` | `fn_80068680` | 304 | 44.7 | stream seek: store past-limit positions directly, else flush both cursors and move; same virtual slots (0x78/0x64/0x70) and arguments, register allocation and stack-slot reuse differ |
| `ig/igA_800687C8.cpp` | `fn_800687C8` | 376 | 61.7 | factory: allocate 0x2C, construct, read context +0x390, release the +0x14/+0x10/+0x0C/+0x08 objects, delete; retail's repeated vtable stores are implicit here |
| `ig/igA_80068F08.cpp` | `fn_80068F08` | 228 | 68.3 | factory: allocate 0x40, run fn_8006A00C, read context +0x390, release the +0x0C string, delete; the dead vtable stores are elided |
| `ig/igA_80086A64.cpp` | `fn_80086A64` | 156 | 73.2 | register one engine class and its field tables; same calls and arguments, GC/2.7 rematerialises the data-table base instead of holding it in r30 and colours the field index/meta differently |
| `ig/igA_8008E698.cpp` | `fn_8008E698` | 216 | 99.8 | lazily create the +0x0C object and forward four arguments to vtable slot 0x54; one word differs (the vtable load uses an extra register) |
| `ig/igA_8008E698.cpp` | `fn_8008E770` | 328 | 93.3 | reset the +0x30 object for one context id, size it from the +0x20 source and loop the per-item callback; same calls and arguments, register allocation differs |
| `ig/igA_8008E698.cpp` | `fn_8008E8B8` | 320 | 77.9 | feed the +0x0C/+0x10/+0x14/+0x18/+0x1C/+0x30 members to the 0x800B3xxx draw helpers, with the mode-dependent 0x60 vtable call; same branches and arguments, register colours differ |
| `ig/igA_8008E698.cpp` | `fn_8008E9F8` | 272 | 85.7 | set mode/count/stride, create the +0x30 object for modes 2/4/5 and resize it through vtable 0x50 when the count grows; same calls and arguments |
| `ig/igA_800927B8.cpp` | `fn_80092BEC` | 284 | 70.7 | ten virtual calls alternating on two objects through one stack buffer (slots 0x19C..0x74); same calls, slots and arguments, GC/2.7 loads the vtable into r5 before the slot where retail reuses r12 (the other six functions of the unit match) |
| `ig/igA_8008BDE0.cpp` | `fn_8008BDE0` | 280 | 76.1 | start a render pass: query slot 0x88, open 0x80, read 0x7C/0x78/0x74, look the object up through the second object's 0x418, then 0x94/0x8C or close 0x84; same calls and arguments, register allocation differs |
| `ig/igA_8008BDE0.cpp` | `fn_8008BEF8` | 216 | 78.4 | finish a render pass: save the 0x88 state, clear 0x8C, flush through 0x90 and its 0x420, close 0x84, reset 0x94; same calls and arguments, register allocation differs |
| `ig/igA_800941E8.cpp` | `fn_800941E8` | 120 | 50.2 | register one engine class with one field creator and its name/slot/offset table; same calls and arguments, GC/2.7 rematerialises the table base instead of holding it and colours the index/meta differently |
| `ig/igA_800941E8.cpp` | `fn_80094260` | 232 | 83.4 | timed submit: latch the clock pair when unset, convert the unsigned nanosecond delta to seconds and call vtable 0x64, closing 0x68 on failure; same calls and arguments, register allocation differs |
| `ig/igA_800941E8.cpp` | `fn_800943C8` | 80 | 89.2 | compare the 0x88 vtable return against +0x28; same call and comparison, one register differs |
| `ig/igA_80067E44.cpp` | `fn_80067E44` | 212 | 93.9 | register one engine class with nine field creators and one field whose +0x38 slot takes the lazily created default; same calls and arguments, register allocation differs |
| `ig/igA_80067E44.cpp` | `fn_80067F18` | 172 | 98.8 | fill five stack outputs through vtable slots 0x50/0x5C/0x64 of the +0x0C/+0x10/+0x14 objects (the slot is called with the buffer as receiver and the object as argument); same calls and arguments, one word differs |
| `ig/igA_80067E44.cpp` | `fn_80067FC4` | 92 | 90.7 | if vtable slot 0x58 reports a nonzero byte, run slot 0x54, then fn_800600C0; same calls, register choice differs |
| `ig/igA_4b2e0.cpp` | `fn_8004B2E0` | 76 | 99.5 | same 19 instructions; retail loads the vtable into r12 before the +0xE4 load, GC/2.7 uses r5 as the intermediate (the call target is r12 in both) |
| `ig/igA_8004E358.cpp` | `fn_8004E358` | 316 | 89.0 | same size, structure and calls; the first loop swaps the index and entry registers (retail i=r27, entry=r28; GC/2.7 the reverse), the second loop matches |
| `ig/igA_8004E358.cpp` | `fn_8004E494` | 176 | 90.3 | virtual call at vtable +0x68: retail loads the vtable into r12, GC/2.7 into r4 (same two dependent loads); the rest is identical |
| `rel/rel_1792ec.cpp` | `fn_1_1792EC` | 96 | 99.6 | same 25 instructions; retail loads the owner vtable into r12 before the +0x2C slot, GC/2.7 uses r5 as the intermediate |
| `rel/rel_179780.cpp` | `fn_1_179780` | 304 | 73.5 | tagged-value read: the tag/offset extraction is confirmed (union of a 32-bit word with `tag:8; offset:24`), but GC/2.7 keeps it in one register while retail spills the tag byte and rebuilds the word with `rlwimi`, 0x40 bytes shorter overall |
| `rel/rel_179cdc.cpp` | `fn_1_179CDC` | 440 | 67.1 | same table lookup, tag switch and string compare as `fn_1_179780`; same spill/rebuild difference, 0x18 bytes shorter |
| `ig/igA_4b198.cpp` | `fn_8004B198` | 60 | 92.0 | forwards two arguments to virtual slot +0xBC of the singleton at lbl_802334E4; retail loads the singleton into r3 and the vtable into r12, GC/2.7 keeps them in two temporaries and copies to r3 (one extra `mr`) |
| `ig/igMeta_8006C338.cpp` | `fn_8006C338` | 180 | 66.1 | class registration: same calls and arguments (fn_80056B18 count, fn_800566BC 3 names, field +0x26 cleared, fn_80071A18 0x4000/0x400, fn_80056738 3 names); GC/2.7 rematerialises the string base and colours the temporaries differently |
| `ig/igMeta_8006C338.cpp` | `fn_8006C3EC` | 212 | 83.4 | array destroy: intern the empty string, release each slot, store, clear the count, fn_80058A5C; the pool ensure inlined at a different point |
| `ig/igMeta_8006C338.cpp` | `fn_8006C4C0` | 280 | 99.5 | array resize: shrink releases and stores the new count, growth clamps to capacity or calls fn_800282F4(self, n, 4) then memsets the tail; register allocation differs |
| `ig/igA_8008F014.cpp` | `fn_8008F014` | 548 | 36.2 | buffer walk (src vtable 0x60/0x64, same args) that normalizes each vector; retail expands the fast inverse square root, the equivalent uses a local bit-hack + Newton square root (the DOL has no sqrtf symbol to link), so the float sequence differs though the thresholds (0.0, epsilon, 1.0) and result are the same |
| `ig/igA_8008F014.cpp` | `fn_8008F238` | 368 | 84.4 | flag-driven copy of the buffer plus the three normalizer passes selected by bits 0x2/0x400000/0x800000; same calls and arguments, schedule differs |
| `ig/igA_8008F014.cpp` | `fn_8008F3A8` | 256 | 86.8 | lazily create the +0x30 render object and store the element through vtable 0x50 (grow) and 0x5C; same calls, register choice differs |
| `ig/igA_8008F014.cpp` | `fn_8008F4A8` | 220 | 88.4 | element byte size from the kind: stride-minus-offset, summed vtable 0x60 sizes, or n/2n/3n; same shape, register allocation differs |
| `ig/igA_8008F014.cpp` | `fn_8008F584` | 436 | 85.7 | min/max box over the buffer vectors, initialized from the two rodata bounds; same loads and stores, schedule differs |
| `ig/igA_8008F014.cpp` | `fn_8008F738` | 448 | 80.9 | flush the 0x28/0x2C arrays through vtable 0x8C/0x80 after setting the flag bits, release and clear both; same calls, register allocation differs |
| `ig/igA_8008F014.cpp` | `fn_8008F8F8` | 244 | 81.8 | copy the 0x8C array into the source after the 0x800000 flag check, return success/failure igResult; same arguments, schedule differs |
| `ig/igA_8008F014.cpp` | `fn_8008F9EC` | 244 | 81.8 | copy the 0x80 array into the source after the 0x400000 flag check, return success/failure igResult; same arguments, schedule differs |
| `ig/igA_8008EB08.cpp` | `fn_8008EB08` | 1292 | 78.5 | triangle-index search: kind 3 walks 3 halfword indices per element (from the +0x10 list or consecutive triples), kind 4 walks the +0x30 strip, fn_800A2648 evaluates each triangle and the best (index, subindex) wins; same calls and arguments, the 8-argument frame and the rotating i0/i1/i2 registers are scheduled differently |
| `ig/igA_80090E70.cpp` | `fn_80090E70` | 412 | 96.9 | geometry attribute registration: same 5 meta fields, lazily created pool values stored at +0x38, byte flags and fn_8009100C at +0x34; the pool-base materialisation is scheduled differently |
| `ig/igA_80090E70.cpp` | `fn_80091220` | 148 | 99.5 | unbind: optional vtable 0x128 call, handle reset to -1, release and clear the +0x8C object; one word scheduled differently |
| `ig/igA_80094E30.cpp` | `fn_80094E30` | 240 | 74.9 | attribute registration: one meta field given a 4x4 identity default (16 floats from two rodata constants) and three names; the 20-float local and the field base are materialised in a different order |
| `ig/igA_80094E30.cpp` | `fn_80094F20` | 360 | 99.8 | bind the renderer's array views (+0x28..+0x3C) and the derived +0x14 handle, adopt the +0x40 object; one word differs |
| `ig/igA_80094E30.cpp` | `fn_80095088` | 264 | 87.0 | read the renderer handle (twice), the 0x30..0x3C descriptors and the 0x28 pair through vtable 0xBC..0xD8/0xC8; same calls and arguments, register allocation differs |
| `ig/igA_8008DABC.cpp` | `fn_8008DB2C` | 224 | 93.6 | read the renderer's 0x3C8 handle, 0x3C0 float, 0x3D0 vec4 and 0x3D8/0x3E0 floats into the attribute; same calls and arguments, the two trailing floats are coloured in the other order |
| `ig/igA_800901EC.cpp` | `fn_800901EC` | 556 | 95.4 | nine-field attribute registration: six fields touched (pool values at +0x38 for n/n+1/n+5/n+7/n+8, name and fn_800C84E8 at n+2), three names grouped, meta+0x3C = fn_8008FE88; same calls, schedule differs |
| `ig/igA_800901EC.cpp` | `fn_80090418` | 56 | 85.4 | forward the +0x0C handle through fn_800B3B88 on a stack copy; one word differs |
| `ig/igA_800901EC.cpp` | `fn_80090450` | 68 | 83.4 | read the word returned by vtable 0x108 into +0x0C; register choice differs |
| `ig/igA_8008B200.cpp` | `fn_8008B2C8` | 396 | 95.6 | per-pass submit switch: same cases, calls and arguments (r4 keeps the resolved handle in cases 2/4, the stack slot is self+0x28); retail colours self/arg/handle r29/r30/r31, GC/2.7 rotates them r31/r29/r30 |
| `ig/igA_8008B7B0.cpp` | `fn_8008B988` | 140 | 93.1 | renderer bind pair: same vtable slots (0x388/0x390 read, 0x78/0x74 write) and arguments; retail loads the vptr into r12, GC/2.7 into r4/r5 |
| `ig/igA_80091714.cpp` | `fn_80091714` | 952 | 99.8 | sixteen-field registration: same calls, arguments, vector stores and 0x90 stack frame; three float loads address lbl_801E6Fxx as 0(base) where retail folds the symbol offset into the displacement |
| `ig/igA_80096E7C.cpp` | `fn_80096E7C` | 264 | 93.4 | attribute registration: same meta calls and arguments, same vec4 + 4x4 identity stores at the same stack slots; register allocation and schedule differ |
| `ig/igA_80096E7C.cpp` | `fn_80096F84` | 108 | 90.4 | path basename scan: same loop, separator tests and returned pointer; GC/2.7 keeps a plain counter (`addic.; bne`) where retail uses `mtctr`/`bdnz` |
| `ig/igA_80096E7C.cpp` | `fn_80096FF0` | 300 | 79.3 | name/field formatter: same 9 sprintf arguments, vtable 0xB4 length+1 allocation, strcpy and release; the image handle stays in a register instead of retail's stack slot, so the prologue and allocation differ |
| `ig/igA_80096E7C.cpp` | `fn_8009711C` | 376 | 89.5 | field parser: same sscanf target slots, basename lookup, strcmp and eight field comparisons; register allocation and the comparison block layout differ |
| `ig/igA_8008D1F0.cpp` | `fn_8008D27C` | 108 | 99.6 | container walk calling vtable 0x54 with the element and the argument; retail loads the vptr into r12, GC/2.7 into r5 |
| `ig/igA_8008D1F0.cpp` | `fn_8008D2E8` | 108 | 99.6 | same walk through vtable 0x68; same vptr register difference |
| `rel/rel_178af4.cpp` | `fn_1_178AF4` | 728 | 76.5 | text-table parser: same line/column counts, tokenise, classify, pack type<<24|offset into cells, refill the row to the width and rebuild through fn_1_17942C when the last used column is narrower; GC/2.7 keeps the loop counters in different registers and lays the two fill loops out differently |
| `rel/rel_f71ac.cpp` | `fn_1_F71AC` | 1052 | 69.8 | registration callback: two 0x10-byte nodes, each filters the next object out of self+0x10's list and the next element of its +0x14 list by class, holds it with a refcount; the first payload +8 is filed in lbl_1_bss_F20, the second node goes to lbl_1_bss_1520, its +0 word patched from F20, +4 gets the file name and lbl_1_bss_2120 gets the destructor before the count advances; same calls and arguments, register allocation differs |
| `rel/rel_89d38.cpp` | `fn_1_89D38` | 20 | 18.8 | element getter of the array at +0xC with a -0x54 byte offset; retail keeps base+index and loads at -0x54(r3), GC/2.7 folds the offset into the index register (`addi r0,r4,-84; lwzx`), same load |
| `rel/rel_2d79c.cpp` | `fn_1_2D79C` | 52 | 76.9 | same forwarded call (a, b+0x18, c, (u8)d); retail keeps the first argument in a saved r31 around the call (dead after it), GC/2.7 drops it (frame 0x28 instead of 0x34) |
| `rel/rel_20e74.cpp` | `fn_1_20E74` | 60 | 99.3 | vtable slot 0x10 dispatch on the object at lbl_1_bss_7178 with the +4 word as receiver; same call and arguments, GC/2.7 uses r5 for the intermediate vtable load where retail reuses r12 |
| `rel/rel_1a0970.cpp` | `fn_1_1A0970` | 64 | 99.4 | vtable slot 0xC call with a two-word stack block {arg, self}; same call and arguments, GC/2.7 uses r5 for the vtable chain where retail reuses r12 |
| `rel/rel_45734.cpp` | `fn_1_45734` | 92 | 43.9 | same readiness tests (word +0x67C set, byte +0x6A0 clear, object +0x698 absent or its +0x1C/+0x20/+0x24 zero); GC/2.7 branches to shared return blocks instead of conditional returns because it does not hoist the zero result (0x80 vs 0x5C) |
| `ig/igA_80086B3C.cpp` | `fn_80086B3C` | 84 | 99.05 | forwarder: retail loads the argument vtable base twice through r12 (virtual-call codegen), GC/2.7 loads it into r5 and moves it to r12; one word differs |
| `ig/igA_80086E74.cpp` | `fn_80086E7C` | 80 | 99.5 | id reset: same calls; one word of register choice around the meta field id store |
| `ig/igA_80086EDC.cpp` | `fn_80086EDC` | 72 | 85.28 | base id reset: same calls; register choice/schedule around the meta load (4 words) |
| `ig/igA_80086EDC.cpp` | `fn_80086F24` | 140 | 95.0 | mirror-id assignment: retail hoists the registry pointer reload and keeps the counter in a register across the call; GC/2.7 rematerialises the base |
| `ig/igA_80086FB4.cpp` | `fn_80086FB4` | 408 | 65.47 | key lookup returning a ref: retail copies the key through three igRef temporaries; the source keeps the same reference-counted lifetimes with one copy; calls and arguments identical |
| `ig/igA_8008C504.cpp` | `fn_8008C504` | 84 | 99.05 | forwarder through vtable +0x3A0: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_8008CBE8.cpp` | `fn_8008CBE8` | 84 | 99.05 | forwarder through vtable +0x3A8: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_8008DF44.cpp` | `fn_8008DF44` | 84 | 99.05 | forwarder through vtable +0x3B8: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_80092484.cpp` | `fn_80092484` | 84 | 99.05 | forwarder through vtable +0x120: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_80096854.cpp` | `fn_80096854` | 84 | 99.05 | forwarder through vtable +0x270: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_800878E8.cpp` | `fn_800878E8` | 320 | 88.36 | four lazy global registrations: retail copies the .rodata default table into the four stack slots first and then overwrites all of them; those dead loads/stores are dropped here, the rest of the sequence is identical |
| `ig/igA_80087A38.cpp` | `fn_80087A38` | 136 | 96.32 | binary search: three words differ in the tail (retail materialises `lo+1` only on the not-found path and returns via `bgelr`); the search loop is identical |
| `ig/igA_80087A38.cpp` | `fn_80087AC0` | 80 | 48.5 | static initializer of the cached global: retail runs an `igRef` constructor test on a null pointer before registering; the source writes the null global and calls `__register_global_object` directly (the registration arguments match) |
| `ig/igA_80088EC4.cpp` | `fn_80088EC4` | 68 | 98.82 | two-flag lazy-init guard: one word differs in the second flag test (`lbzu` vs reload) |
| `ig/igA_80088EC4.cpp` | `fn_80088F08` | 92 | 99.57 | teardown: one word differs in register choice around the type-check call |
| `ig/igA_80088F74.cpp` | `fn_80088F74` | 100 | 99.6 | field copy and cached-object vtable forward: one word differs in the cached pointer reload |
| `ig/igA_80088F74.cpp` | `fn_80088FD8` | 192 | 91.35 | paired vtable forwards and lazy creation: same calls and arguments; retail keeps the argument object in a callee-saved register across both calls, GC/2.7 reloads it |
| `ig/igA_800890A8.cpp` | `fn_80089110` | 44 | 97.73 | angle to byte: same float multiply and `fctiwz`, one word differs in the stack store of the converted value |
| `ig/igA_80089838.cpp` | `fn_80089838` | 188 | 61.91 | three-field registration: same calls, arguments and stores; every callee-saved register is rotated (retail meta/base/n/field = r29/r30/r28/r31, GC/2.7 r30/r31/r29/r28) |
| `ig/igA_80089F14.cpp` | `fn_80089F14` | 84 | 99.05 | forwarder through vtable +0x254: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_8008A248.cpp` | `fn_8008A2B8` | 124 | 98.87 | three vtable reads stored back; one word differs in register choice for the double return |
| `ig/igA_8008A5CC.cpp` | `fn_8008A5CC` | 276 | 99.84 | six-field registration: one word differs in the vector default store order |
| `ig/igA_8008A70C.cpp` | `fn_8008A70C` | 84 | 99.05 | forwarder through vtable +0x370: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_8008AACC.cpp` | `fn_8008AAF8` | 64 | 99.38 | vtable read stored to +0x1C: one word differs in the reload of the stored pointer |
| `ig/igA_8008AB80.cpp` | `fn_8008AB80` | 64 | 86.38 | vector copy into +0x0C then refresh call: same loads/stores/call, retail interleaves each load with its store, GC/2.7 groups them |
| `ig/igA_8008AE10.cpp` | `fn_8008AF34` | 108 | 89.93 | vtable byte reader: same call and four stores; retail passes the four stack byte slots in reverse address order, GC/2.7 assigns different slots |
| `ig/igA_8008BCD0.cpp` | `fn_8008BD6C` | 100 | 91.4 | type-checked teardown: same calls; register choice differs around the vtable target kept across the check |
| `ig/igA_8008C1BC.cpp` | `fn_8008C1BC` | 72 | 98.89 | forward through global vtable: one word differs in the global reload |
| `ig/igA_8008C1BC.cpp` | `fn_8008C204` | 120 | 82.3 | lazy global creation: same calls and arguments; retail keeps the argument in a callee-saved register and reuses the global address register, GC/2.7 rematerialises both |
| `ig/igA_8008C7AC.cpp` | `fn_8008C848` | 84 | 99.05 | forwarder through vtable +0x398: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_8008D940.cpp` | `fn_8008D940` | 152 | 96.47 | one-field registration with three immediate words; same calls and constants, register choice differs in the immediate materialisation |
| `ig/igA_8008D9E8.cpp` | `fn_8008D9E8` | 80 | 48.5 | static initializer of a global ref: retail runs an `igRef` constructor test on a null pointer before registering; the source writes the null global and calls `__register_global_object` directly (registration arguments match) |
| `ig/igA_8008E1C0.cpp` | `fn_8008E238` | 160 | 91.75 | reference lookup copied into +0: same calls and refcount sequence (addRef on the stored copy, release of the temporary); register allocation differs |
| `ig/igA_8008E598.cpp` | `fn_8008E598` | 72 | 99.44 | ten-register vtable call with two by-pointer results: one word differs in the local slot setup |
| `ig/igA_8008E598.cpp` | `fn_8008E5E0` | 96 | 99.17 | two conditional vtable calls: one word differs in the member reload |
| `rel/rel_105c.cpp` | `fn_1_105C` | 504 | 93.4 | boot step: same 17 calls in order, the 64-bit tick counter multiply and the mode tests; GC/2.7 folds the two boot-global loads into `lwzu` and schedules the multiply differently |
| `rel/rel_1c912c.cpp` | `fn_1_1C912C` | 708 | 71.4 | four inlined destructor chains of the same kind-tagged object (three vtable stores at +8, switch on +0xC dispatching to the same three functions, delete): retail repeats each base destructor's null test, GC/2.7 drops them and rematerialises the slot base per block |
| `rel/rel_86ec.cpp` | `fn_1_86EC` | 1228 | 90.3 | boot action dispatcher: same 21 calls in the same order, same vtable slots (0xA0 gate, 0x90 lookup, 0x28 notify) and mode tests; register allocation and scheduling differ in the mode-2 loop |
| `rel/rel_2394.cpp` | `fn_1_2394` | 904 | 73.2 | boot registration: same calls in order (mode 2, one callback pair, ten named tables through the manager allocator, four singleton builders); GC/7.2's argument setup around the repeated `fn_1_136A10`/`fn_1_6DD8` pairs is scheduled differently |
| `rel/rel_208f0.cpp` | `fn_1_208F0` | 16 | 68.8 | array element store at +0x728: same address and value; retail scales the index into r0 then stores at displacement 0x728, GC/2.7 folds the offset into the index (`addi`) and uses `stwx` |
| `ig/igA_8008C150.cpp` | `fn_8008C150` | 92 | 99.57 | virtual slot call then a flag probe: one word differs in the register holding the call result |
| `ig/igA_8008D6DC.cpp` | `fn_8008D6DC` | 48 | 99.17 | forwarder through vtable +0x74 with a byte argument: one word differs in the vtable base register |
| `ig/igA_800930EC.cpp` | `fn_800930EC` | 64 | 99.38 | forwarder through vtable +0x184: same r12-vs-r5 vtable base choice as `fn_80086B3C` |
| `ig/igA_80093F88.cpp` | `fn_80093F88` | 64 | 99.38 | forwarder through vtable +0x1B8, byte result: same r12-vs-r5 vtable base choice |
| `ig/igA_80094800.cpp` | `fn_80094800` | 64 | 99.38 | forwarder through vtable +0x23C: same r12-vs-r5 vtable base choice |
| `ig/igA_80093860.cpp` | `fn_80093860` | 80 | 48.5 | static initializer of a global object: retail runs an `igRef` constructor test on a null pointer before registering; the source writes the null global and calls `__register_global_object` directly (registration arguments match) |
| `ig/igA_80090AEC.cpp` | `fn_80090AEC` | 208 | 97.67 | holder teardown: same list walk with vtable +0x64 per element, the +0x2F4 call and the reference release; GC/2.7 colours the loop index and offset registers differently |
| `ig/igA_80090BD0.cpp` | `fn_80090BD0` | 264 | 93.94 | factory of a 0x20-byte object: same allocation, vtable chain, default-slot read, two reference releases and delete; GC/2.7 schedules the inlined releases differently |
| `ig/igA_800912F4.cpp` | `fn_8009130C`, `fn_80091338`, `fn_80091364` | 40 each | 80.27 | vector setters: same four float stores and dirty flag; GC/7.2 schedules the loads and stores in a different order |
| `ig/igA_800912F4.cpp` | `fn_80091390`, `fn_800913B4`, `fn_800913F8` | 32 each | 77.11 | three-float setters: same stores and flag, scheduling differs |
| `ig/igA_80091438.cpp` | `fn_800914A8` | 336 | 96.23 | factory of a 0x94-byte object: same allocation, vtable chain, default-slot read, reference release and delete; GC/2.7 schedules the inlined release differently |
| `ig/igA_80091D14.cpp` | `fn_80091D14` | 80 | 76.82 | sub-object dispatch: same null test, +0x10 check, +0x54 vtable call and fn_800E1A14 arguments (arg, sub+0x10, byte +0x14); register allocation differs |
| `ig/igA_80091D14.cpp` | `fn_80091D84` | 68 | 90.56 | chained virtual call: same +0x130 call on the argument with sub+0x10, same +0x74 call on self; one register choice differs |
| `ig/igA_80091D14.cpp` | `fn_80091DF0` | 36 | 99.29 | forwarder through +0x68: one word differs in the vtable base register |
| `ig/igA_80092F68.cpp` | `fn_80092F68` | 344 | 46.34 | six-field registration: same calls and arguments (four default vectors through fn_800AEF1C), retail unrolls the four vector setups where the source loops |
| `ig/igA_80093B84.cpp` | `fn_80093B84` | 252 | 47.92 | matrix-field registration: same calls (identity matrix through fn_800A9634) and handler install; register allocation and the stack matrix setup differ |
| `ig/igA_80094434.cpp` | `fn_80094434` | 32 | 99.29 | forwarder through +0x8C: one word differs in the vtable base register |
| `ig/igA_80094434.cpp` | `fn_8009446C` | 236 | 96.19 | factory of a 0x30-byte object: same allocation, vtable chain, default-slot read, reference release and delete; GC/2.7 colours the object registers differently |
| `ig/igA_800946D8.cpp` | `fn_800946D8` | 304 | 93.4 | seven-field registration with a shared lazy global and two byte clears; same calls, arguments and offsets, register choice differs |
| `ig/igA_80094A60.cpp` | `fn_80094B34` | 88 | 85.07 | temporary result forwarded to two virtual slots: same calls (+0x330 with mode 0, +0x74), register allocation and temporary size differ |
| `ig/igA_800951D0.cpp` | `fn_800951D0` | 148 | 99.46 | state reset: same +0xB0 call, release and clears; one word differs in the object register |
| `ig/igA_800952B8.cpp` | `fn_800952B8` | 264 | 93.94 | factory of a 0x44-byte object: same allocation, vtable chain, default-slot read, two reference releases and delete; GC/2.7 schedules the releases differently |
| `ig/igA_80093764.cpp` | `fn_800937BC` | 112 | 85.07 | temporary result forwarded to two virtual slots: same calls (+0x330 with mode 1, +0x74), register allocation and temporary size differ |
| `ig/igA_8009595C.cpp` | `fn_8009595C` | 128 | 99.38 | state reset: same +0x2F4 call, release and clears; one word differs in the object register |
| `ig/igA_8009646C.cpp` | `fn_8009647C` | 28 | 70.0 | three-word getter: same three loads and stores, GC/2.7 orders the pointer stores differently |
| `ig/igA_800976F4.cpp` | `fn_800976F4` | 136 | 99.41 | state reset: same +0x1FC call, release and clears; one word differs in the object register |
| `rel/rel_178dcc.cpp` | `fn_1_178DCC` | 208 | 98.0 | line scanner: same loop, token call and longest-count update; GC/2.7 keeps the cursor in r29 (retail r31) and tests the line start before the loop bound |
| `rel/rel_178dcc.cpp` | `fn_1_178E9C` | 52 | 73.5 | newline count over the buffer: same countdown loop and byte test; GC/2.7 hoists the loop count into a different register |
| `rel/rel_178dcc.cpp` | `fn_1_178ED0` | 260 | 63.9 | token scanner: same quote/comma/comment state and cap check; register allocation around the copy pointer and state byte differs throughout |
| `rel/rel_178dcc.cpp` | `fn_1_1790F4` | 392 | 95.7 | token converter: same switch, conversion calls and copy sizes; two words scheduled differently in the s32 case |
| `rel/rel_17934c.cpp` | `fn_1_17934C` | 224 | 95.2 | table allocator: same vtable slots, allocation size and cursor setup; GC/2.7 keeps rows/columns/rowBytes in r28/r30/r0 where retail uses r27/r28/r30 |
| `rel/rel_102530.cpp` | `fn_1_102530` | 332 | 90.8 | destructor: same call order, refcount releases and ring walk; GC/2.7 reloads the members into r29 instead of r3 and inverts the entry null test |
| `rel/rel_20470.cpp` | `fn_1_20470` | 392 | 91.0 | constructor: same sub-object builds, ring allocation/link and 0x284-byte allocation; the link loop keeps its counter in a different register |
| `ig/igA_8008FAF0.cpp` | `fn_8008FAF0` | 36 | 86.24 (unit) | ref-holding getter: same load/addRef of +0x30; register choice differs |
| `ig/igA_8008FAF0.cpp` | `fn_8008FB14` | 48 | 86.24 (unit) | vtable forward through +0x60 of the object at +0x30; same call, schedule differs |
| `ig/igA_8008FAF0.cpp` | `fn_8008FB44` | 504 | 86.24 (unit) | 0x34-byte object factory: same allocation, vtable chain, six reference releases and delete; GC/2.7 schedules the inlined releases differently |
| `ig/igA_800906F4.cpp` | `fn_800906F4` | 140 | 86.46 (unit) | six-field registration: same calls and arguments; register allocation differs |
| `ig/igA_800906F4.cpp` | `fn_80090780` | 440 | 86.46 (unit) | list update: same id lookup, skip test, per-item +0x54 calls, +0x74 dispatch and state stores; register allocation and loop rotation differ |
| `ig/igA_800909A8.cpp` | `fn_800909A8` | 204 | 96.38 (unit) | id-driven list update: same state tests, helper calls and per-item +0x54 calls; one branch layout differs |
| `ig/igA_80091E78.cpp` | `fn_80091E78` | 264 | 92.42 (unit) | 0x18-byte object factory: same allocation, vtable chain, two reference releases and delete; register choice differs |

Fuzzy scores above are the objdiff unit score (per-function scores are not exposed by the batch tooling); a function listed here is not byte-identical to retail.
| `ig/igA_80095558.cpp` | `fn_80095558` | 724 | 92.9 (unit) | fourteen-field meta registration: same fn_80056674/fn_800566BC/fn_80056738 calls with traced arguments and the same per-field stores; register allocation differs |
| `ig/igA_80095558.cpp` | `fn_8009582C` | 92 | 92.9 (unit) | lazy mode getter: same base+offsets into lbl_802028C8 and fn_80054328(...,3); scheduling differs |
| `ig/igA_80095558.cpp` | `fn_80095888` | 92 | 92.9 (unit) | lazy mode getter: same base+offsets into lbl_80202980 and fn_80054328(...,2); scheduling differs |
| `ig/igA_80095558.cpp` | `fn_800958E4` | 52 | 92.9 (unit) | id forwarder: same +0xC load, sign test and fn_800B3740(arg, id); register choice differs |
| `ig/igA_80095A5C.cpp` | `fn_80095A5C` | 212 | 94.34 (unit) | 0x14-byte object factory: same allocation, vtable chain, one reference release and delete; register choice differs |
| `ig/igA_80095CC8.cpp` | `fn_80095CC8` | 252 | 94.66 (unit) | two-field registration with a shared value; same calls and stores, register allocation differs |
| `ig/igA_80095CC8.cpp` | `fn_80095DCC` | 236 | 94.66 (unit) | node-state update: same +0x54/+0x64 vtable calls, +0x24/+0x10 tests and fn_800B1A98(arg, +0x14, 0); loop layout differs |
| `ig/igA_80095CC8.cpp` | `fn_80095EB8` | 204 | 94.66 (unit) | lazy-holder dispatch: same fn_8005A8B4/fn_80095278 pair, addRef/release pair and +0x5C call; register choice differs |
| `ig/igA_8009600C.cpp` | `fn_8009600C` | 212 | 94.34 (unit) | 0x10-byte object factory: same allocation, vtable chain, one reference release and delete; register choice differs |
| `ig/igA_80096278.cpp` | `fn_80096278` | 192 | 93.33 (unit) | registration with a lazily initialised shared value: same calls, stores and table offsets; register allocation differs |
| `ig/igA_80096340.cpp` | `fn_800963B8` | 140 | 86.69 (unit) | two-slot forward pair: same +0x278/+0x74 and +0x280/+0x7C calls; register allocation differs |
| `ig/igA_800966F8.cpp` | `fn_800966F8` | 304 | 75.2 (unit) | seven-field registration with three callback installs; same calls, table offsets and callback targets, register allocation differs |
| `ig/igA_8006D254.cpp` | `fn_8006D254` | 240 | 91.67 (unit) | 0x18-byte object factory: same allocation, vtable, two releases and delete; register choice differs |
| `ig/igA_8006D710.cpp` | `fn_8006D710` | 196 | 89.5 (unit) | 0x38-byte object factory with a string handle: same fn_80055B50 call, vtable chain, header count decrement and fn_8006BD54 destroy; schedule differs |
| `ig/igA_80097AA4.cpp` | `fn_80097AA4` | 368 | 90.17 (unit) | 0x48-byte object factory: same allocation, vtable chain, four releases and delete; register choice differs |
| `ig/igA_80097DAC.cpp` | `fn_80097DAC` | 764 | 91.88 (unit) | fifteen-field registration with four callbacks and three shared values; same calls, offsets and stores, register allocation differs |
| `ig/igA_8006E9A4.cpp` | `fn_8006E9A4` | 120 | 95.8 (unit) | registered-slot clear loop: same 0x40 iteration, +0x80 vtable call per live slot and zero store; loop rotation differs |
| `ig/igA_8006EA90.cpp` | `fn_8006EA90` | 124 | 81.77 (unit) | string duplicate through the +0x10 allocator with the default string: same strlen+1, allocation and strcpy; register choice differs |
| `rel/rel_138f60.cpp` | `fn_1_138F60` | 1988 | 52.7 | REL formatter core (printf parser writing through fn_1_13A2BC and dispatching to fn_1_139844/fn_1_139E64/fn_1_139724): the same state machine, helper calls and arguments; GC/2.7 lays the 8 parser states and the 0x53-entry conversion switch out as compare chains where retail uses jump tables, so the block order differs throughout |
| `rel/rel_20610.cpp` | `fn_1_20610` | 340 | 65.5 | destructor: same calls, list moves and virtual slot 0x2C; retail tests `&this->list738` with `addic.` (never zero) where the source has no such test, and GC/2.7 reloads the list nodes into different registers |
| `rel/rel_255cc.cpp` | `fn_1_255CC` | 448 | 94.2 | constructor: same five allocator calls through slot 0x1C, same sub-object constructors and the same four configure/three link calls; GC/2.7 colours the temporary and the allocator argument differently |
| `rel/rel_22d28.cpp` | `fn_1_22D28` | 268 | 67.1 | constructor: same vtable stores, sub-object builds, two initialisers and four-slot loop (id -1, SIProbe flag, float); GC/2.7 hoists the loop constants and colours the loop register differently |
| `rel/rel_38770.cpp` | `fn_1_38770` | 468 | 75.4 | destructor: same global teardown, list moves and virtual slot 0x2C calls; GC/2.7 colours the list owner and node registers differently and lays the two null tests out differently |
| `rel/rel_1030e0.cpp` | `fn_1_1030E0` | 96 | 100.0 | .text is byte-identical in objdiff but the linked REL hash differs when this object replaces the split one, so the unit stays Equivalent until the section/symbol difference is found |
| `rel/rel_22000.cpp` | `fn_1_22000` | 60 | 100.0 | .text is byte-identical in objdiff but the linked REL hash differs when this object replaces the split one, so the unit stays Equivalent until the section/symbol difference is found |
| `rel/rel_250e8.cpp` | `fn_1_250E8` | 84 | 100.0 | .text is byte-identical in objdiff but the linked REL hash differs when this object replaces the split one, so the unit stays Equivalent until the section/symbol difference is found |
| `rel/rel_139724.cpp` | `fn_1_139724` | 288 | 30.3 | string conversion reconstructed from the asm (width/precision padding loops); same calls, GC/2.7 colours and schedules the pad/count/pointer registers differently |
| `rel/rel_139724.cpp` | `fn_1_139844` | 544 | 37.7 | integer conversion (digits via unsigned division into a 20-byte buffer, sign/zero/space padding); same algorithm, different register allocation and constant pooling |
| `rel/rel_139724.cpp` | `fn_1_139A64` | 1024 | 52.2 | three-level decimal normalisation with recursion; same loops, comparisons and stores, GC/2.7 pools the 0x4330 bias constant and colours the float registers differently |
| `rel/rel_139724.cpp` | `fn_1_139E64` | 1112 | 49.3 | float conversion (integer digits, fraction digits, width/precision padding, no exponent); same calls and 0x137 digit cap, different float-register allocation |
| `rel/rel_38434.cpp` | `fn_1_38434` | 644 | 80.7 | boot-manager constructor: same allocator slot calls, lazy singletons and free-list ring; the object fields are modelled by offset, GC/2.7 allocates registers differently |
| `rel/rel_138cf0.cpp` | `fn_1_138CF0` | 104 | 67.2 | lazy virtual fetch through slot 0x98 with an 8-byte result buffer and an out word; the sret call shape and register choice differ |
| `rel/rel_1449e8.cpp` | `fn_1_1449E8` | 108 | 84.4 | allocator slot 0x1C for 0x13C bytes then `fn_1_144AA8(object, self, a, b)`; same calls, register allocation differs |
| `rel/rel_17a87c.cpp` | `fn_1_17A87C` | 104 | 71.0 | callback install: same context load, old-handler save, slot store and bss fields; GC/7.2 rematerialises the bss and context bases instead of keeping them |
| `ig/igA_800872DC.cpp` | `fn_800872DC` | 1280 | 75.88 | sorted-container lookup: same two binary searches, key vtable slot +0x4C, refcounted create-or-find and list append with the same calls in the same order; the helpers stay out of line (retail inlines them) so register allocation and instruction count differ |
| `ig/igA_80097298.cpp` | `fn_800972CC` | 684 | 61.7 | mode dispatch: same fn_800E78EC argument sets per mode branch (0/2/3), per-element fn_800E8A64 loop, +0x50 slot swap and the four trailing mode calls; register allocation and branch layout differ |
| `ig/igA_80097298.cpp` | `fn_80097578` | 276 | 94.0 | element setter: same refcount swap, lazy fn_8005BAB8 grow and bounds-checked store; one register differs |
| `ig/igA_80097298.cpp` | `fn_8009768C` | 40 | 72.5 | element getter: same +0x30 / list[index-1] load; GC/2.7 schedules the index scale differently |
| `ig/igA_8006D96C.cpp` | `fn_8006D96C` | 264 | 71.73 (unit) | meta-field registration: same fn_80056B18/fn_800566BC/fn_80056688 calls, index scan and fn_800565F4/fn_80056674/fn_80056738 tail with the previous return kept in r3 for fn_8005A4DC/fn_80072D28/fn_80045A94; register allocation differs |
| `ig/igA_8006DB14.cpp` | `fn_8006DB14` | 100 | 68.4 | cursor arithmetic: same two stores, unsigned div/mod count update; GC/2.7 keeps the quotient in a different register |
| `ig/igA_8006DB14.cpp` | `fn_8006DB78` | 164 | 94.68 | buffer setup: same fn_800281F0 grow check, +0x74 vtable call and three fn_8006C978/fn_8006C980/fn_8006C988 pairs; one register differs |
| `ig/igA_8006EF64.cpp` | `fn_8006EF64` | 232 | 96.47 | timing snapshot: same +0x30 vtable clock call, -1 fallback, 0x40-slot memset loop and six output stores; one word differs |
| `ig/igA_800710F8.cpp` | `fn_800710F8` | 52 | 99.23 | byte forwarder to vtable slot 0x80 through a stack copy; one word differs in the stack address setup |
| `ig/igA_80071934.cpp` | `fn_80071934` | 152 | 83.7 (unit) | unsigned-value text intern: same sprintf into a 0x404-byte buffer, lazy lbl_802333A8 pool init and fn_800468DC; register allocation and stack frame differ |
| `ig/igA_800722D8.cpp` | `fn_800722D8` | 160 | 74.6 (unit) | 64-bit text intern: same sprintf with the two words in r5/r6, pool init and fn_800468DC; register allocation differs |
| `ig/igA_80072C88.cpp` | `fn_80072C88` | 152 | 83.7 (unit) | 16-bit text intern: same lhz/sprintf path, pool init and fn_800468DC; register allocation and stack frame differ |
| `ig/igA_8009E4F8.cpp` | `fn_8009E4F8` | 92 | 78.83 | singleton getter: same lazy fn_80054328 initialisation of lbl_80239838 from three string offsets and return; register allocation differs |
| `ig/igA_8009E4F8.cpp` | `fn_8009E67C` | 96 | 91.46 | callback gate: same default-true when the +0x20 callback is null, then the +0x5C vtable call; one register differs |
| `ig/igA_8006E46C.cpp` | `fn_8006E46C` | 344 | 89.53 (unit) | factory of a 0x2C-byte object with four references: same allocation, vtable stores, four releases and the default-value load; register allocation differs |
| `ig/igA_8006E75C.cpp` | `fn_8006E75C` | 496 | 89.92 (unit) | class registration with nine fields and four lazily created value descriptors: same calls, table offsets and arguments; register allocation differs |
| `ig/igA_8006FF54.cpp` | `fn_8006FF54` | 336 | 78.81 (unit) | class registration with two fields and a callback install: same calls, offsets and the fn_8003EE40/fn_800700C4 pair; register allocation differs |
| `ig/igA_800706F0.cpp` | `fn_800706F0` | 308 | 76.8 (unit) | class registration with four callback fields and one default-value field: same calls, callback targets and table offsets; register allocation differs |
| `ig/igA_80070FF8.cpp` | `fn_80070FF8` | 96 | 99.83 | unsigned-byte parse through sscanf `%u%n`: one word differs |
| `ig/igA_80070FF8.cpp` | `fn_80071058` | 152 | 63.0 | format a byte and intern it: same sprintf `%u`, pool init and fn_800468DC call; the 0x410 stack frame and register allocation differ |
| `ig/igA_80071194.cpp` | `fn_80071194` | 196 | 89.5 (unit) | factory of a 0x34-byte object with one string reference: same allocation, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80071BB8.cpp` | `fn_80071BB8` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80072568.cpp` | `fn_80072568` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80072F0C.cpp` | `fn_80072F0C` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `rel/rel_2578c.cpp` | `fn_1_2578C` | 220 | 91.5 | destructor: same four element releases, the two sub-object finish+slot-0x2C calls and the free; GC/2.7 colours the loop and object registers differently |
| `rel/rel_2578c.cpp` | `fn_1_25868` | 104 | 97.5 | same slot-0x14 call on self+0xC and the same global-flag branch between fn_1_26078 and fn_1_25CF4; one register differs |
| `rel/rel_382f8.cpp` | `fn_1_382F8` | 112 | 84.8 | array teardown from the end through vtable slot 8 with -1; same loop and count clear, GC/2.7 keeps the base and end in different registers |
| `rel/rel_38700.cpp` | `fn_1_38700` | 112 | 77.8 | global boot-object destroy: same finish call, slot-0x2C call and global clear; GC/2.7 reloads the bss base instead of keeping it |
| `rel/rel_ad1b8.cpp` | `fn_1_AD1B8` | 116 | 95.7 | five-slot setter: same bounds, copy call and flag byte; the index scaling is scheduled differently |
| `rel/rel_1c4d7c.cpp` | `fn_1_1C4D7C` | 156 | 88.2 | element release loop: same fetch call, refcount decrement and low-23-bit free test; GC/2.7 colours the loop index and item differently |
| `rel/rel_2780ec.cpp` | `fn_1_2780EC` | 128 | 69.2 | 0x18-byte array teardown calling fn_1_2759A4(element, 0) from the end; same loop and count clear, the element pointer arithmetic is scheduled differently |
| `rel/rel_b8f44.cpp` | `fn_1_B8F44` | 116 | 96.6 | constructor: same base-constructor call with all five arguments and same field stores; ours has one extra `li r6, 0x0` |
| `rel/rel_b8f44.cpp` | `fn_1_B8FB8` | 580 | 45.3 | same calls and arguments (two matrix queries, scaled position vector, event handles by id); GC/2.7 materialises the scale expression and the float constants in a different order and keeps a different callee-saved set |
| `rel/rel_b8f44.cpp` | `fn_1_B91FC` | 180 | 99.3 | same release sequence and vtable +0x2C dispatch; the release is a real virtual call |
| `rel/rel_b9ef8.cpp` | `fn_1_B9EF8` | 80 | 80.0 | same two range tests and vtable +0x34 call; retail branches around the call with `bgt`+`b` where GC/2.7 emits `ble`, and the vtable base is r4 instead of r12 |
| `rel/rel_ba1f0.cpp` | `fn_1_BA1F0` | 8 | n/a | adjustor thunk: retail tail-calls (`addi r3,r3,-0x30; b`), GC/2.7 emits a full call frame |
| `rel/rel_bb54c.cpp` | `fn_1_BB54C` | 8 | n/a | adjustor thunk, same shape as `fn_1_BA1F0` |
| `rel/rel_bc06c.cpp` | `fn_1_BC06C` | 80 | 80.0 | same range-test shape as `fn_1_B9EF8` |
| `rel/rel_bc180.cpp` | `fn_1_BC180` | 8 | n/a | adjustor thunk, same shape as `fn_1_BA1F0` |
| `rel/rel_bd764.cpp` | `fn_1_BD764` | 8 | n/a | adjustor thunk, same shape as `fn_1_BA1F0` (`fn_1_BD76C` matches) |
| `rel/rel_be794.cpp` | `fn_1_BE794` | 80 | 80.0 | same range-test shape as `fn_1_B9EF8` |
| `rel/rel_beb3c.cpp` | `fn_1_BEB3C` | 8 | n/a | adjustor thunk, same shape as `fn_1_BA1F0` |
| `rel/rel_cf18c.cpp` | `fn_1_CF18C` | 56 | 71.4 | constructor with three inlined base-vtable stores: same 14 instructions, only the materialisation order of the CD54/11DF0 addresses and `li r6,0` differs |
| `rel/rel_d10f0.cpp` | `fn_1_D10F0` | 8 | n/a | adjustor thunk, same shape as `fn_1_BA1F0` |
| `rel/rel_d10f0.cpp` | `fn_1_D10F8` | 56 | 71.4 | same constructor shape as `fn_1_CF18C` (11E88 vtable) |
| `rel/rel_df638.cpp` | `fn_1_DF638` | 60 | 87.5 | flag store and query call: same call and normalized byte result; GC/2.7 materialises the 0x80000000 constant twice (store constant in r5, argument in r4) where retail reuses r4, one word longer |
| `rel/rel_e1b6c.cpp` | `fn_1_E1B6C` | 60 | 80.0 | constructor with three inlined base-vtable stores: same 15 instructions; retail hoists `li r6,15` before the second address build, GC/2.7 after it |
| `rel/rel_e1e4c.cpp` | `fn_1_E1E4C` | 60 | 80.0 | same shape as `fn_1_E1B6C` (byte 14, 12788) |
| `rel/rel_e2564.cpp` | `fn_1_E2564` | 60 | 80.0 | same shape as `fn_1_E1B6C` (byte 17, 127A0) |
| `rel/rel_bd830.cpp` | `fn_1_BD830` | 128 | 78.8 | bit-array advance and read; same cursor/capacity test, shift and byte load; GC/2.7 keeps the mask and byte in other registers, one word longer |
| `rel/rel_bd830.cpp` | `fn_1_BD8B0` | 24 | 83.3 | nonzero test of the word at +0x104 stored as a byte; GC/2.7 emits the same `neg`/`andc`/`srwi` idiom with one register choice differing |
| `rel/rel_c1604.cpp` | `fn_1_C1604` | 216 | 81.5 | mask test, index switch (9: flush and reset the +0x80 pair, 0: arm a 1000-unit timer) and the two bit clears; GC/2.7 colours the switch temporaries differently and drops four dead words |
| `rel/rel_c4fa0.cpp` | `fn_1_C4FA0` | 300 | 68.3 | type switch creating one of five named resources through fn_1_68E30, then configure and tail call; GC/2.7 rematerialises the name-table base per case and keeps 82 instructions against 75 |
| `rel/rel_c43a4.cpp` | `fn_1_C43A4` | 124 | 96.8 | base constructor, two vtable/field stores, saved argument and handle release; one word differs: GC/2.7 loads the rodata float with an updating `lfsu` where retail uses plain `lfs` |
| `rel/rel_c43a4.cpp` | `fn_1_C4420` | 136 | 97.1 | same shape with the two floats copied from lbl_1_bss_1ED2C; the same `lfsu`-for-`lfs` word |
| `rel/rel_c51c4.cpp` | `fn_1_C51C4` | 104 | 96.2 | constructor: same base call (float lbl_1_rodata_15400, 47) and stores; retail schedules the rodata `lfs` before the frame stores, GC/2.7 after them |
| `rel/rel_c5c80.cpp` | `fn_1_C5C80` | 104 | 96.3 | same base call, vtable/field stores and resource creation; GC/2.7 sets r6=0 for the dead fourth `fn_1_68E30` argument where retail leaves the address register in r6 |
| `rel/rel_d4468.cpp` | `fn_1_D4468` | 104 | 84.6 | same two handle tests, clear stores and vtable +0x34 call with 0; GC/2.7 swaps the `cmplw` operands and keeps the vtable base in r5 instead of r12 |
| `rel/rel_c699c.cpp` | `fn_1_C699C` | 108 | 88.9 | same vtable slot 0x1C allocation (272) and conditional init call; GC/2.7 colours the saved self/result registers differently around the vtable load |
| `rel/rel_ca3cc.cpp` | `fn_1_CA3CC` | 108 | 88.9 | same shape as `fn_1_C699C` (256 bytes, `fn_1_CA500`) |
| `rel/rel_c86c8.cpp` | `fn_1_C86C8` | 120 | 96.7 | id change test, cache store, resolve and forward; one word differs: `cmpw` in retail vs `cmplw` (equality only, same result) |
| `rel/rel_d2cf8.cpp` | `fn_1_D2CF8`, `fn_1_D2D00` | 8 each | n/a | adjustor thunks (`fn_1_D29E4`, `fn_1_D29B4`), same shape as `fn_1_BA1F0` |
| `rel/rel_d4558.cpp` | `fn_1_D4558`, `fn_1_D4560` | 8 each | n/a | adjustor thunks (`fn_1_D4468`, `fn_1_D4438`), same shape as `fn_1_BA1F0` |
| `rel/rel_dc5d8.cpp` | `fn_1_DC5D8`, `fn_1_DC5E0` | 8 each | n/a | adjustor thunks (`fn_1_DC44C`, `fn_1_DC41C`), same shape as `fn_1_BA1F0` |
| `rel/rel_dea14.cpp` | `fn_1_DEA14`, `fn_1_DEA1C` | 8 each | n/a | adjustor thunks (`fn_1_DE950`, `fn_1_DE944`), same shape as `fn_1_BA1F0` |
| `rel/rel_cabf8.cpp` | `fn_1_CABF8` | 124 | 74.2 | constructor: same base call (45), vtable stores and resource creation; GC/2.7 folds the redundant self copy and colours the vtable temporaries differently |
| `ig/igA_8006E46C.cpp` | `fn_8006E46C` | 344 | 89.53 (unit) | factory of a 0x2C-byte object with four references: same allocation, vtable stores, four releases and the default-value load; register allocation differs |
| `ig/igA_8006E75C.cpp` | `fn_8006E75C` | 496 | 89.92 (unit) | class registration with nine fields and four lazily created value descriptors: same calls, table offsets and arguments; register allocation differs |
| `ig/igA_8006FF54.cpp` | `fn_8006FF54` | 336 | 78.81 (unit) | class registration with two fields and a callback install: same calls, offsets and the fn_8003EE40/fn_800700C4 pair; register allocation differs |
| `ig/igA_800706F0.cpp` | `fn_800706F0` | 308 | 76.8 (unit) | class registration with four callback fields and one default-value field: same calls, callback targets and table offsets; register allocation differs |
| `ig/igA_80070FF8.cpp` | `fn_80070FF8` | 96 | 99.83 | unsigned-byte parse through sscanf `%u%n`: one word differs |
| `ig/igA_80070FF8.cpp` | `fn_80071058` | 152 | 63.0 | format a byte and intern it: same sprintf `%u`, pool init and fn_800468DC call; the 0x410 stack frame and register allocation differ |
| `ig/igA_80071194.cpp` | `fn_80071194` | 196 | 89.5 (unit) | factory of a 0x34-byte object with one string reference: same allocation, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80071BB8.cpp` | `fn_80071BB8` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80072568.cpp` | `fn_80072568` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `ig/igA_80072F0C.cpp` | `fn_80072F0C` | 188 | 89.1 (unit) | factory of a 0x34-byte object with one string reference: same allocation, constructor call, vtable stores, string release and default-value load; register allocation differs |
| `rel/rel_ae8c4.cpp` | `fn_1_AE8D4` | 72 | 10.5 (unit) | unlink-from-list: same head check, `next` walk and unlink stores; mwcc rotates the loop and allocates the walk register differently (0x44 vs 0x48 bytes) |
| `rel/rel_23c6c.cpp` | `fn_1_23C6C`, `fn_1_23C98` | 44, 92 | 67.6 (unit) | 0x20-byte pool clear/number loops: same base, stride, offsets and call; mwcc folds the +4/+8 field offset into a `stwx` address instead of `add` + `stw` with displacement |
| `rel/rel_26a000.cpp` | `fn_1_26A064` | 104 | 71.2 (unit) | symmetric bit clear: same unsigned range checks, row indices and masks; mwcc emits `andc` where retail emits `nor` + `and` for the first row |
| `rel/rel_26a000.cpp` | `fn_1_26A0CC` | 88 | 71.2 (unit) | bit test: same unsigned range checks, row index and mask; mwcc emits the byte-boolean idiom (`addic`/`subfe`/`clrlwi`) where retail emits `neg`/`or`/`srwi` |
| `ig/igA_80098118.cpp` | `fn_80098118`, `fn_80098150`, `fn_80098194` | 232 | 75.9 | three forwarding methods of one object: same virtual slots (0x68/0x54), the same id reads (-1 when the sub-object is absent, reloaded after the virtual call) and the same `fn_800E8744(out, id, self+0x10)` argument order; GC/2.7 loads the vtable into r4 instead of reusing r12 and hoists the argument moves |
| `ig/igA_800982C4.cpp` | `fn_800982C4` | 212 | 56.6 | 0x14-byte object factory: same `__nw__(0x14, 0)`, `__ct__8igObjectFv`, three vtable stores, default-slot read, refcount release at 0xC and `__dl__`; GC/2.7 drops the null test of the field address the retail destructor call emits and colours the value register differently |
| `ig/igA_80098538.cpp` | `fn_80098538` | 220 | 21.1 | meta-field registration: same `fn_80056B18`/`fn_800566BC(meta, table+0x1C, 2)`/two `fn_80056674` calls/`fn_800575B0` lazy init/`fn_80056738(meta, table+0x38, +0x40, +0x48, index)`; the low score is register colouring only (retail table/meta/index/field in r30/r29/r28/r31, GC/2.7 in r31/r30/r28/r29) plus one rematerialised base |
| `ig/igA_8009869C.cpp` | `fn_8009869C`, `fn_800986A8`, `fn_800986E4`, `fn_8009870C` | 208 | 96.2 | four accessors of the 0x14 word and the 0xC/0x10 pair (virtual slot 0x24C exchanges the pair); two words differ: GC/2.7 loads the vtable into r7 where retail reuses r12 |
| `ig/igA_800989DC.cpp` | `fn_800989DC`, `fn_80098A90` | 440 | 7.0 | meta registration (same `fn_80056B18`/`fn_800566BC(meta, table+0x1C, 3)`/`fn_80031D30(f, table+0x6C)`/callback stores/`fn_80056738` group) plus a three-state machine calling virtual slots 0x88/0x54 and `fn_800972CC(self, arg)`; the same call multiset, the low score is one extra saved register (GC/2.7 saves r29 where retail saves r28) cascading through every operand |
| `ig/igA_80098BB4.cpp` | `fn_80098BB4` | 160 | 14.6 | release of six references at 0x48..0x5C then clear, and `fn_80097578(self, 0, 0)`; same calls, one word longer (register colouring of the loop) |
| `ig/igA_80098C64.cpp` | `fn_80098C64` | 460 | 8.7 | 0x68-byte factory with four reference fields, container `fn_80007024(o+0x48, fn_8008B5A4, fn_80098E30, 4, 6)` / `fn_80006FAC(o+0x48, fn_8008B5A4, 4, 6)` and the release chain; same call multiset, 0x24 bytes shorter because GC/2.7 folds the nested destructor checks into one test |
| `ig/igA_80098FE4.cpp` | `fn_80098FE4`, `fn_800990D4` | 332 | 17.6 | meta registration (shared value at 0x38, constant 6 at 0x40, field setup at 0x6C) and the singleton getter `fn_80054328(table+0x38, +0x20, +0x2C, 3)`; same call multiset, register colouring only |
| `ig/igA_800991A0.cpp` | `fn_800991A0`, `fn_800991BC`, `fn_80099204` | 192 | 95.8 | callback install, four field stores after `fn_80058A58`, and the release path (`vf 0x4C`, `fn_8005645C(result, 1)`, clear, `fn_80058A5C`); two words differ in the vtable register |
| `ig/igA_80099270.cpp` | `fn_80099270` | 132 | 78.8 | stores the argument object's slot 0x244 result (called with the 0x10 word) at 0xC and lazily fills the lbl_80239700 global from slot 0x5C with lbl_802038F8; same calls, seven words differ in register choice and schedule |
| `ig/igA_80099328.cpp` | `fn_80099328`, `fn_80099354`, `fn_80099364` | 356 | 19.1 | two word setters (0x14/0x18 and 0x1C plus the 0x20 flag) and a dispatcher issuing virtual 0x6C/0x74 (twice, ids 0 and 1 with the 0x14/0x18 words)/0x70 calls on lbl_80239700, or `fn_800E9020(arg, 0x10, 0xC)` when it is empty; same call multiset (one saved register differs), sizes 0x14C vs 0x164 because GC/2.7 folds the always-zero switch |
| `ig/igA_800996FC.cpp` | `fn_800996FC` | 308 | 10.8 | meta registration of seven fields with the same `fn_80056B18`/`fn_800566BC(meta, table+0x18, 7)`/seven `fn_80056674` calls/`fn_800710F8(k, 2)`/`fn_80056738(meta, table+0x78, +0x94, +0xB0, index)`; same call multiset, one extra saved register and a rematerialised table base |
| `ig/igA_80099EB8.cpp` | `fn_80099EB8` | 300 | 95.6 | 0x18-byte igNamedObject factory: `__nw__(0x18, 0)`, base ctor, three vtable stores, string and object fields cleared, default-slot read, string release through the 8-byte header and `__dl__`; same calls, GC/2.7 keeps the saved base in another register |
| `ig/igA_800B2478.cpp` | `fn_800B2478` | 192 | 84.2 | light setters: stores the four shorts/floats then calls `fn_801930DC(self, (float)(u32)a, ...)` with the four xoris conversions; same calls and stores, GC/2.7 keeps the conversions in other registers and orders the double spills differently |
| `ig/igA_800B2478.cpp` | `fn_800B2538` | 36 | 75.0 | four `lha`/`stw` copies out of 0x418; retail interleaves each load with the previous store, GC/2.7 emits load/store pairs through r0 |
| `ig/igA_800B2478.cpp` | `fn_800B255C` | 52 | 76.9 | the same four short copies plus the two floats at 0x420/0x424; same loads/stores, same pairing difference as `fn_800B2538` |
| `ig/igA_800B2478.cpp` | `fn_800B25B0` | 352 | 92.4 | applies the GX state for the flags in the argument when the cached values are stale: same call multiset (`fn_8018F5DC`, `GXSetColorUpdate`, `GXSetAlphaUpdate`, `GXSetZMode(1,7,..)`, `fn_8018FDA8`, `fn_8018F5DC(f428,f42A)`) and the same 0x410/0x3F4/0x40C bookkeeping; GC/2.7 lays the mask tests out with different branches and registers |
| `ig/igA_800B2478.cpp` | `fn_800B2710` | 264 | 65.3 | stores the four floats at 0x3F8, packs them through `lbl_80207198` and four `__cvt_fp2unsigned` calls into 0x3F0, then publishes the bytes with `lbl_8020719C * 0x408`; same calls, GC/2.7 schedules the conversions and the byte build differently |
| `ig/igA_800B2478.cpp` | `fn_800B2818` | 144 | 89.2 | `fn_800AE3C0(self+0x3F8, 1, value)`, stores value at 0x3F0 and publishes it with the 0x408 alpha; same calls, GC/2.7 keeps the value in another register |
| `ig/igA_800B2478.cpp` | `fn_800B28D0` | 36 | 75.9 | copies the four floats at 0x3F8 to the argument; retail interleaves loads and stores, GC/2.7 pairs each load with its store |
| `ig/igA_800B2478.cpp` | `fn_800B28F4` | 104 | 85.0 | stores the alpha at 0x408 and publishes the packed color at 0x3F0; same calls, GC/2.7 rebuilds the byte array from the reloaded word with another register |
| `ig/igA_800AD72C.cpp` | `fn_800AD72C` | 64 | 15.4 | cross product of the two vectors into the output; same three products/differences, GC/2.7 orders the loads and the fused multiply-subtracts differently |
| `ig/igA_800AD72C.cpp` | `fn_800AD76C` | 64 | 37.3 | the same cross product stored in place (retail reads all six components before the stores, so in-place is safe); different schedule |
| `ig/igA_800AD72C.cpp` | `fn_800AD7AC` | 148 | 53.0 | 3-bit octant index of the vector against lbl_801E7160 (bit 2/1 for x/y below it, bit 0 for z below it); same comparisons and tree, GC/2.7 emits the last test as mfcr/srwi and lays the rest out differently |
| `ig/igA_800AD72C.cpp` | `fn_800AD840` | 64 | 33.4 | lerp a + t*(b-a) per component; retail uses fmadds, GC/2.7 does not fuse the same expressions |
| `ig/igA_800AD72C.cpp` | `fn_800AD880` | 100 | 57.9 | row vector times a 3x3 matrix (columns at 0, 4, 8); same nine products and six adds, different registers and fusion |
| `ig/igA_800AD72C.cpp` | `fn_800AD8E4` | 272 | 49.4 | row vector times a 4x4 matrix with translation, then the perspective divide by w only when w != lbl_801E7164; the divide by w (clamped to lbl_801E7168 after |w|) is kept, GC/2.7 schedules the 16 loads and the madds differently |
| `ig/igA_800AD72C.cpp` | `fn_800AD9F4` | 180 | n/a | de Casteljau cubic Bezier: six lerps over the four control points; same calls and stack temporaries, objdiff cannot pair it (base 0x128 vs retail 0xB4) |
| `ig/igA_800AD72C.cpp` | `fn_800ADAA8` | 108 | 63.9 | fills the five 3-float vectors at lbl_80239AF0+0x20 from lbl_801E7160/64 (t,t,t / e,e,e / e,t,t / t,e,t / t,t,e); same stores, GC/2.7 materialises the addresses one by one |
| `ig/igA_800AD72C.cpp` | `fn_800ADB14` | 116 | 99.7 | strided copy: stride = (u16 at 0x14 >> 2) & 0x3FFF, lazily creates the global at lbl_80232FE4 and calls its virtual 0xC4 with (global, dst, count*stride); one word differs (the lazy-init compare) |
| `ig/igA_800AD72C.cpp` | `fn_800ADBB8` | 160 | 72.8 | sprintf of three floats into a 0x400 buffer, lazy string-table init at lbl_802333A8 (fn_80046988(16) then fn_8004679C) and the intern result through the out pointer; same calls, GC/2.7 lays out the buffer and the varargs marker differently |
| `ig/igA_800B0F38.cpp` | `fn_800B0F38` | 92 | 99.6 | virtual slot 0x4C on self, then `fn_800B0B7C()` handler called with (self, arg); one word differs (a saved register) |
| `ig/igA_800B0F38.cpp` | `fn_800B0F94` | 124 | 86.8 | slot 0x4C on the argument then on self, `fn_800B0AD4(selfResult, argResult)` handler called with (self, other); same calls, GC/2.7 keeps both results in other registers |
| `ig/igA_800B0F38.cpp` | `fn_800B1010` | 92 | 99.6 | slot 0x4C on self, then `fn_800B0B5C()` handler called with (self, arg); one saved register differs |
| `ig/igA_800B0F38.cpp` | `fn_800B106C` | 124 | 86.8 | the pair form with `fn_800B0B18`; same calls as `fn_800B0F94`, different register allocation |
| `ig/igA_800B0F38.cpp` | `fn_800B10E8` | 92 | 99.6 | slot 0x4C on self, then `fn_800B0B9C()` handler called with (self, arg); one saved register differs |
| `ig/igA_800B0F38.cpp` | `fn_800B1144` | 128 | 93.6 | slot 0x4C on self then `fn_800B0B9C()` once, looped over `count` 12-byte elements of the argument array; same loop, GC/2.7 keeps the counter and pointer in other registers |
| `ig/igA_800B0F38.cpp` | `fn_800B11C4` | 92 | 99.6 | slot 0x4C on self, then `fn_800B0BBC()` handler called with (self, arg); one saved register differs |
| `ig/igA_800B0F38.cpp` | `fn_800B1220` | 92 | 99.6 | slot 0x4C on self, then `fn_800B0BDC()` handler called with (self, arg); one saved register differs |
| `ig/igA_8009BA80.cpp` | `fn_8009BA80` | 80 | 48.5 | static initializer of a global object: clears lbl_80239794 and calls `__register_global_object(&lbl_80239794, fn_8008DA38, &lbl_80239788)`; retail's inlined registration keeps a dead conditional store (`stw r0,4(r4)` with r4=0) that the C shape cannot express (same as the fn_8008D9E8 sibling) |
| `ig/igA_8009CC28.cpp` | `fn_8009CC28` | 84 | 94.5 | calls virtual slot 0x340 of the argument (raw vptr index 0xD0) then slot 0x74 of self with the result; same calls, GC/2.7 schedules the second vptr load differently |
| `ig/igA_8009EEB0.cpp` | `fn_8009EEB0` | 68 | 98.8 | guarded two-flag update: signed test of lbl_80239891 resets lbl_80239890, unsigned test sets it; retail keeps `lbzu` (load with update) for the second test where GC/2.7 reloads |
| `ig/igA_800AA7B0.cpp` | `fn_800AA7B0` | 44 | 42.3 | scales the vector at +8..+0x10 by the scalar at +0x14 into out; same three `fmuls`, GC/2.7 orders the loads differently |
| `ig/igA_800ACE84.cpp` | `fn_800ACEB0` | 28 | 70.6 | copies the three floats at +8..+0x10 to the out vector; retail interleaves load/store pairs, GC/2.7 groups the loads (`fn_800ACE84` and `fn_800ACE94` of the unit match) |
| `ig/igA_8009A310.cpp` | `fn_8009A310` | 132 | 68.0 | builds a 0x40-byte stack descriptor with `fn_800A66FC`, passes (field at +0x4C)+2 and the descriptor to virtual slot 0x330 of the argument, forwards the descriptor to slot 0x74 of self, stores `fn_800E9950(arg, field)` at +0x52; same calls and arguments, GC/2.7 orders the vptr loads and the stack setup differently |
| `ig/igA_8009EB9C.cpp` | `fn_8009EB9C` | 120 | 50.2 | registers the global engine object lbl_80239840 with `fn_800566BC(object, table+0x1C, 16)` and `fn_80056738(object, +0x214, +0x254, +0x294, fn_80056B18())`; same calls and arguments, GC/2.7 materialises the table base per use |
| `ig/igA_8009F074.cpp` | `fn_8009F074` | 28 | 70.7 | indexed float pair: `(index & 0xFFFF) * 4` is added to self, then the floats at +0x10/+0x18 are returned; retail keeps the masked index in r0, GC/2.7 differs by one instruction (the reset loop `fn_8009F090` of the unit matches) |
| `ig/igA_800A0BF4.cpp` | `fn_800A0BF4` | 116 | 94.6 | calls virtual slot 0x50 of every element of the array owned by the container at +8, passing self; same loop and calls, one register differs |
| `ig/igA_800A2320.cpp` | `fn_800A2320` | 116 | 70.5 | factory: `igObject::operator new(0x20, 0)`, base constructor, two vtable stores, reads the field at `*(lbl_802329D0 + 0x390)`, deletes the wrapper and returns the field; same operations, GC/2.7 keeps the object in another register across the vtable stores |
| `ig/igA_8009A248.cpp` | `fn_8009A248` | 88 | 70.6 | sends the index at +0x4C and the byte at +0x52 to `fn_800E9928(object, index, byte)`, then the data at +0xC to `fn_800E3978(object, index+2, data)`; same calls and arguments, GC/2.7 keeps the index in another register |
| `ig/igA_8009A810.cpp` | `fn_8009A810` | 88 | 94.5 | virtual slot 0x338 of the argument called with the pointer at +0x10 of self, result forwarded to slot 0x74 of self; same calls, one register differs |
| `ig/igA_8009AC34.cpp` | `fn_8009AC34` | 88 | 94.5 | the same forwarding shape as `fn_8009A810` with slot 0x1C8; same calls, one register differs |
| `ig/igA_800A9378.cpp` | `fn_800A9378` | 140 | 57.0 | registers lbl_80239A70: `fn_800566BC(object, table+0x24, 1)`, `fn_80045A94(fn_80056674(object, fn_80056B18()), 1)`, `fn_80056738(object, +0x30, +0x34, +0x38, value)`; same calls and arguments, GC/2.7 materialises the table base per use |
| `ig/igA_800AECB0.cpp` | `fn_800AECB0` | 140 | 57.0 | the same registration shape as `fn_800A9378` for lbl_80239BD8 with table offsets 0x20/0x2C/0x30/0x34; same calls and arguments, different table-base materialisation |
| `ig/igA_8009AF28.cpp` | `fn_8009AF28` | 144 | 57.4 | registers lbl_80239760: `fn_800566BC(object, table+0x14, 2)`, `fn_80056674(object, value+1)` whose +0x30 is set to fn_8009AB94, `fn_80056738(object, +0x30, +0x38, +0x40, value)`; same calls and arguments, GC/2.7 materialises the table base per use (`fn_8009AFB8` of the unit matches) |
| `ig/igA_8009B2D0.cpp` | `fn_8009B2D0` | 228 | 93.3 | registers lbl_80239770, lazily resolves lbl_80239688 through `fn_800575B0(*(lbl_802329D0+0x34))`, stores it at +0x38 and fn_8009AFF8 at +0x30 of the second item; same calls and stores, register allocation differs |
| `ig/igA_8009B2D0.cpp` | `fn_8009B3B4`, `fn_8009B3C8` | 20 | 58.6 | copies the word pair +0x10/+0x14 to +0x58/+0x5C and back; same four loads/stores, GC/2.7 orders them differently |
| `ig/igA_8009CEA4.cpp` | `fn_8009CEA4` | 120 | 50.2 | registers lbl_802397E0: `fn_800566BC(object, table+0x18, 1)` then `fn_80056738(object, +0x28, +0x2C, +0x30, fn_80056B18())`; same calls and arguments, GC/2.7 materialises the table base per use (`fn_8009CF1C`/`fn_8009CF54` of the unit are near-matches) |
| `ig/igA_8009D380.cpp` | `fn_8009D380` | 212 | 64.6 | factory: `new(0x28)` igObject, base constructor, three vtable stores, reads the field at `*(lbl_802329D0+0x390)`, releases the reference at +0x1C, deletes the wrapper and returns the field; same operations, GC/2.7 keeps the object in another register across the stores |
| `ig/igA_8009D5EC.cpp` | `fn_8009D5EC` | 284 | 95.4 | registers lbl_802397F0, sets two sub-objects to 639/447 through `fn_80045A94`, configures a third (+0x26..+0x2C, lbl_8023ACD8 at +0x38) and calls `fn_8003A1D4(item, lbl_801E6F90)`; same calls, register allocation differs |
| `ig/igA_8009E120.cpp` | `fn_8009E120` | 228 | 94.3 | registers lbl_80239820, lazily resolves lbl_80239888, stores it at +0x38 and 1 at +0x34, then installs fn_8009E204 at +0x3C of the global; same calls and stores, register allocation differs |
| `ig/igA_800A1328.cpp` | `fn_800A1328` | 580 | 90.1 | registration sequence wiring lbl_80239928 to the callback tables of lbl_80239A88/lbl_80239AB0 through fn_800B0BFC/0CBC/0C5C/0D1C..0EFC, with `fn_800AA850`/`fn_800ACF80` run only when the target's +0x24 bit 2 is clear; same calls and arguments, GC/2.7 orders the global loads differently |
| `ig/igA_800A1328.cpp` | `fn_800A156C` | 124 | 95.2 | expands the six floats at +8..+0x1C into a 24-float matrix; same loads and stores in the same order, two words differ |
| `ig/igA_800A1328.cpp` | `fn_800A15E8` | 256 | 17.5 | 3-bit selector copying one of the eight corner triples (bit 2/1/0 picks self[2]/[3]/[4] or self[5]/[6]/[7]); retail is a jump-table switch over the eight cases, GC/2.7 does not build the table from the ternary form |
| `ig/igA_800A19B0.cpp` | `fn_800A19B0` | 148 | 88.5 | squared distance from the point to the box at self+8 clamped by other[5]^2, returns whether it is within the bound; same comparisons and fmadds accumulation, register allocation differs |
| `ig/igA_800A19B0.cpp` | `fn_800A1A44` | 136 | 68.6 | AABB overlap test on the three axes (other[2..4] against self[5..7] and back); same six compares, GC/2.7 folds them into different branch shapes |
| `ig/igA_800A19B0.cpp` | `fn_800A1ACC` | 108 | 75.6 | returns 0 when the box is empty (self[2] > self[5]), else selects the corner with the inverted index bits of other+0x18 through fn_800A15E8 and returns whether fn_800AA5C8(other, corner) == 2; same calls, different schedule |
| `ig/igA_8009DA98.cpp` | `fn_8009DA98` | 200 | 65.0 | factory: `new(0xC)` igObject, base constructor, two vtable stores, reads the field at `*(lbl_802329D0+0x390)`, releases the reference at +8, deletes the wrapper and returns the field; same operations as the fn_8009D380 shape, register allocation differs |
| `ig/igA_8009DCF8.cpp` | `fn_8009DCF8` | 212 | 92.7 | registers lbl_80239818, lazily resolves lbl_8023B010 through `fn_800575B0(*(lbl_802329D0+0x34))` and sets three flags at +0x26..+0x28; same calls and stores, register allocation differs |
| `ig/igA_8009DE00.cpp` | `fn_8009DE00` | 172 | 76.9 | releases every element of the container at +8, zeroes the array and resets the count; same loop and release sequence, GC/7 keeps the counters in other registers |
| `ig/igA_8009DEBC.cpp` | `fn_8009DEBC` | 60 | 71.7 | linear search of a 32-entry word array, returns the index or -1; same loop, GC/2.7 uses another induction form |
| `ig/igA_8009DEBC.cpp` | `fn_8009DEF8` | 120 | 89.6 | calls virtual slot 0x50 of every element of the container at +8 with the argument; same loop and call, one register differs |
| `ig/igA_8009E3D8.cpp` | `fn_8009E3D8` | 212 | 90.0 | registers lbl_80239828, lazily creates lbl_80233394 with `fn_80045CE0()`, sets three flags at +0x35/+0x40/+0x41 and installs fn_8009E4AC at +0x3C; same calls and stores, register allocation differs |
| `rel/rel_b9f50.cpp` | `fn_1_B9F50` | 76 | n/a | release clear; split from a four-function unit scored 20.0 as a whole |
| `rel/rel_ba018.cpp` | `fn_1_BA018`, `fn_1_BA064` | 340 | n/a | vtable +0x30 dispatch and the two-bit stream writer; split from the same unit |
| `rel/rel_ba318.cpp` | `fn_1_BA318`, `fn_1_BA3A0`, `fn_1_BA540` | 776 | 97.1, 80.5, 85.1 | tracked-projectile ctor/update/dtor: same calls, arguments, offsets and sound-event ids; register allocation differs |
| `rel/rel_c8558.cpp` | `fn_1_C8558` | 336 | 6.0 | 3-bit stream writer: same buffer/cursor offsets, fit check and LSB-first bit extraction, the compiler keeps the loop tighter than retail's unrolled byte writes (0xE4 vs 0x150) |
| `rel/rel_c9960.cpp` | `fn_1_C9960` | 336 | 6.0 | the same 3-bit writer at another address (identical retail code), same difference |
| `rel/rel_c2bc0.cpp` | `fn_1_C2BC0`, `fn_1_C2CAC` | 408 | 9.8 | transform submit: same global +0x50 lookup, position delta and two stream submits; fn_1_C2CAC keeps only the four live output stores (its 4x4 matrix is dead in retail) |
| `rel/rel_c2d88.cpp` | `fn_1_C2D88` | 352 | 1.1 | orientation ctor: same vtable, u16, float constant and cos/sin quaternion build from bss_68C50; intermediate base-vtable stores are dead and dropped |
| `rel/rel_c2f58.cpp` | `fn_1_C2F58`, `fn_1_C30B8` | 420 | 0.0 | orientation update/copy: same calls, offsets and stream lengths; the matrix buffer is 8 floats because fn_1_62AC0 fills m[3] and m[7], and the dead matrix stores around it are not reproduced |
| `rel/rel_c6ad0.cpp` | `fn_1_C6AD0`, `fn_1_C6B30` | 328 | 100.0, 74.4 | effect ctor/update: same forwarded base args (0x2B, manager float), vtable stores, +0x74 mode select and virtual +0x20 call; the first function matches its first half, the update schedules differently |
| `rel/rel_c78c4.cpp` | `fn_1_C78C4`, `fn_1_C7984` | 316 | 76.3, 100.0 | effect ctor/dtor: same base call (0x30), manager fields, virtual call and refcount +-1; register allocation differs throughout |
| `rel/rel_ca2a4.cpp` | `fn_1_CA2A4` | 248 | 96.0 | trail switch on +0x50: same cached compare, colour copy from fn_1_E82DC or the constant, +0xF8 flag, fn_1_184708 and fn_1_6C160(3 or 0); address registers differ |
| `rel/rel_ca9dc.cpp` | `fn_1_CA9DC` | 308 | 5.2 | spin setup: same base call, angle scaling by manager +0x40 and the two constants, cos/sin quaternion around the 154D4/154D8 axis and fn_1_5AF9C call; retail's 4th components are uninitialized stack, written as 0 |
| `rel/rel_2642c4.cpp` | `fn_1_2642C4` | 60 | 75.0 | clear of a 12-byte-element container: same count `(end-begin+11)/12` and count reset; the empty destructor loop is dropped by mwcc from plain C |
| `rel/rel_27329c.cpp` | `fn_1_27329C` | 60 | 74.9 | same container clear with 0x60-byte elements; identical count arithmetic and reset, the empty loop is not reproduced |
| `rel/rel_84000.cpp` | `fn_1_84000` | 64 | 96.3 | same signed /32 index, %32 bit and zero-test; GC/2.7 ends the test with rlwinm instead of retail's srwi |
| `rel/rel_115b9c.cpp` | `fn_1_115B9C` | 84 | 99.5 | same virtual create(0xB98), null check and hand-off to fn_1_115BF0; mwcc loads the vtable into r5 where retail uses r12 |
| `rel/rel_1b8dcc.cpp` | `fn_1_1B8DCC` | 84 | 99.5 | same boot-manager fetch (+0x54) and virtual slot 0x2C call; mwcc loads the vtable into r5 where retail uses r12 |
| `rel/rel_6c4c.cpp` | `fn_1_6C4C` | 132 | 96.9 | boot-object destructor: same +0x5DCC release through the vtable, notify calls and conditional delete; register allocation of the vtable call differs |
| `rel/rel_7228.cpp` | `fn_1_7228` | 140 | 93.0 | same 0xFA-slot scan with the type-2 state transition and 0x60 stride; loop register allocation differs |
| `rel/rel_f540.cpp` | `fn_1_F540` | 136 | 99.4 | same two vtable releases and field clears; mwcc loads the vtables through different registers |
| `rel/rel_1213c.cpp` | `fn_1_1213C` | 136 | 37.6 | same virtual query, reuse check, sound-state reset and stream call; the virtual call setup and the resulting register allocation differ throughout |
| `rel/rel_12870.cpp` | `fn_1_12870` | 136 | 99.1 | same three-times loop with the query, stop(3) and reset virtual calls; vtable load registers differ |
| `rel/rel_20764.cpp` | `fn_1_20764` | 128 | 97.8 | same four 0x170-byte sub-object inits with the redundant i<4 guard; loop register allocation differs |
| `rel/rel_22078.cpp` | `fn_1_22078` | 140 | 83.7 | same 0x28-entry clear, two counters and 0x1B-entry float fill from four constants; loop induction and register order differ |
| `rel/rel_27e48.cpp` | `fn_1_27E48` | 140 | 94.0 | same manager fetch, 0x20-byte create via slot 0x1C, optional fill and hand-off; vtable call registers differ |
| `rel/rel_4c518.cpp` | `fn_1_4C518` | 140 | 64.4 | same engine/state comparison and 3/7 dispatch with the 7-vs-3 special case; branch order and register allocation differ |
| `rel/rel_6c6bc.cpp` | `fn_1_6C6BC` | 152 | 99.6 | same signed compare, slot-0x14 switch and restore/commit of the 0x1C..0x1E state; three words differ around the call |
| `rel/rel_aaac0.cpp` | `fn_1_AAAC0` | 124 | 98.5 | same strcmp scan of 0xCC-byte records returning the index or -1; register allocation differs |
| `rel/rel_ae560.cpp` | `fn_1_AE560` | 140 | 99.4 | same 0x1D-entry name scan, 0x12 fallback and -1 default; only the tail branch layout differs |
| `rel/rel_aedb0.cpp` | `fn_1_AEDB0` | 152 | 78.3 | same mode guard, frame stamp and 3/1/0 state select; branch layout and register allocation differ |
| `rel/rel_13aec4.cpp` | `fn_1_13AEC4` | 124 | 97.6 | same list unlink of the first matching key and release via slot 0x2C; register allocation differs |
| `rel/rel_13b5b4.cpp` | `fn_1_13B5B4` | 124 | 62.7 | same name scan over the +8 table returning the +0x20 pointer; loop register allocation and scheduling differ |
| `rel/rel_168a38.cpp` | `fn_1_168A38` | 100 | 97.0 | same move-to-tail of the current node, value store and counter bump; mwcc orders the reloads differently |
| `rel/rel_16cd58.cpp` | `fn_1_16CD58` | 116 | 98.3 | same virtual destroy loop over the +0x30 array and count reset; register allocation differs |
| `rel/rel_231290.cpp` | `fn_1_231290` | 96 | 92.5 | same key scan of 0x10-byte records with the -1 fallback and +0xC result; mwcc materialises the offset differently |
| `rel/rel_23147c.cpp` | `fn_1_23147C` | 148 | 88.2 | same key scan then the per-record table index by another argument; register allocation differs |
| `rel/rel_2348c8.cpp` | `fn_1_2348C8` | 112 | 92.9 | same ceil of the double constant driving +0x14 and the fractional part +0x18; constant load order differs |
| `rel/rel_2419f0.cpp` | `fn_1_2419F0` | 128 | 82.6 | same two virtual queries, formatted buffer and length store; call setup and buffer handling differ |
| `rel/rel_26a124.cpp` | `fn_1_26A124` | 124 | 78.8 | same +0x14/+0x50 ordering swap and 64-bit key hand-off to fn_1_275BE4; the key assembly differs |
| `rel/rel_bb300.cpp` | `fn_1_BB300` | 128 | 99.7 | range test then a dot product against the axes at +0x80: same compare tree, fmadds chain and vtable +0x34 call; GC/2.7 loads the vtable through r4 where retail writes r12 directly (2 words) |
| `rel/rel_d4ea0.cpp` | `fn_1_D4EA0` | 128 | 79.4 | constructor handing a zeroed 3-float block to fn_1_CFD30(self, a, b, c, tmp, 0x1C, 0): `__attribute__((aligned(16)))` reproduces retail's dynamic stack frame; retail schedules the lfs before the saved-register stores and keeps the interface base in r4 (4 words) |
| `rel/rel_dfb30.cpp` | `fn_1_DFB30` | 140 | 67.9 | same CFD30 constructor with 0x1F/0 and the fifth argument stored at +0xD0; same calls and stores, GC/2.7 orders the float setup and register saves differently (size 0x88 vs 0x8C) |
| `rel/rel_d2030.cpp` | `fn_1_D2030` | 172 | 76.7 | same CFD30 constructor with 0x22/2 plus the +0xD4/+0xD8/+0xDC and +0x84/+0x88 fields (0x1F4, 0x2BF20); same calls, GC/2.7 schedules the float block and constants differently (7 words) |
| `rel/rel_d3118.cpp` | `fn_1_D3118` | 136 | 80.6 | same CFD30 constructor with 0x1B/0, the +0xD0 byte and +0x24 flag; same calls and stores, 4 words differ in the float setup schedule |
| `rel/rel_c8b6c.cpp` | `fn_1_C8B6C` | 172 | 87.7 | base constructor 0x31, pool allocation at +0x14, inner 0xF8 byte and three 0xEC floats from lbl_1_rodata_15498, then 3: same calls and arguments; GC/2.7 materialises the rodata address in r4 instead of `lfs sym@l` (one extra word, 0xA8 vs 0xAC) |
| `rel/rel_c9588.cpp` | `fn_1_C9588` | 172 | 87.7 | same shape with 0x32, lbl_1_data_11A38 and lbl_1_rodata_154A0; the same `lfs @l` folding difference (0xA8 vs 0xAC) |
| `rel/rel_ca198.cpp` | `fn_1_CA198` | 172 | 87.7 | same shape with 0x2C, lbl_1_data_11AB8 and lbl_1_rodata_154A8; the same `lfs @l` folding difference (0xA8 vs 0xAC) |
| `rel/rel_c82ec.cpp` | `fn_1_C82EC` | 172 | 90.7 | compares +0x40 against the +0x54 singleton limit, refreshes the inner object and scales it by the ratio, then the base update fn_1_C325C; same calls, arguments and stores, register allocation and schedule differ |
| `rel/rel_c5d48.cpp` | `fn_1_C5D48` | 176 | 87.8 | lazy id lookup: same +0x40 read, fn_1_E82DC(pool, id, -1), inner 0xEC floats and 6C160 call; GC/2.7 reloads and colours the inner pointer differently |
| `rel/rel_dbdf0.cpp` | `fn_1_DBDF0` | 180 | 77.8 | CFD30 constructor with 0x1D/1, +0xD0 argument and +0x88 = argument ? 0x2BF20 : 0x7FFFFFFF; same calls and stores, schedule differs |
| `rel/rel_c7714.cpp` | `fn_1_C7714` | 184 | 91.3 | guarded update: +0x44 byte, +0x40 below the +0x14 singleton limit, inner refresh and 6C5CC ratio; same calls, one extra word in the frame |
| `rel/rel_c93c0.cpp` | `fn_1_C93C0` | 128 | 95.8 | bit-stream read into the +0x40 byte; same cursor test, shift, mask and subic/subfe predicate, register allocation differs (fn_1_C9440 matches) |
| `rel/rel_d2dc4.cpp` | `fn_1_D2E04` | 128 | 95.8 | bit-stream read into the +0x90 byte; same cursor test, shift, mask and subic/subfe predicate, register allocation differs (fn_1_D2DC4 matches) |
| `rel/rel_d3644.cpp` | `fn_1_D3644` | 128 | 95.8 | bit-stream read into the +0x90 byte; same cursor test, shift, mask and subic/subfe predicate, register allocation differs (fn_1_D36C4 matches) |
| `rel/rel_d3990.cpp` | `fn_1_D3990` | 196 | 77.5 | CFD30 constructor with 0x29/6 plus +0xD0/+0xD1, three 0xE0 floats and 0x5DC/0x2BF20; same calls and stores, GC/2.7 emits the rodata float three times where retail loads it once (0xD0 vs 0xC4) |
| `rel/rel_c68a0.cpp` | `fn_1_C68A0` | 204 | 78.1 | lazy inner object by the +0x40 kind (descriptors at data_11858 + 0/8/0x10) then the base update; same switch and calls, register allocation differs |
| `rel/rel_c8c78.cpp` | `fn_1_C8C78` | 248 | 96.0 | id-change update: zero path refreshes with lbl_1_rodata_15498 and 6C160(3), nonzero path looks up fn_1_E82DC and copies its floats with 6C160(0); same calls and stores, address registers differ |
| `rel/rel_bd5e8.cpp` | `fn_1_BD5E8` | 172 | 75.1 | bit write gated by the (-x)&~x >> 31 predicate, kept exactly as retail computes it; same cursor test and set/clear stores, scheduling differs (fn_1_BD694 99.5) |
| `rel/rel_dc44c.cpp` | `fn_1_DC44C` | 80 | 99.2 | vtable +0x34 call with 0 and the +0xD0 clear when the id matches; one register differs |
| `rel/rel_dc44c.cpp` | `fn_1_DC49C` | 124 | 99.8 | four-step destructor chain at +4 and fn_80006E00 for a positive short argument; one word differs |
| `rel/rel_dc44c.cpp` | `fn_1_DC518` | 60 | 98.3 | forwards +0x1C to vtable +0x30 of the second object and returns 1; one word differs |
| `rel/rel_dfdd8.cpp` | `fn_1_DFDD8` | 272 | 64.4 | spawn path: virtual +0x30 check, +0x34 reset, +0x7C guard, vtable +0x1C allocation, vtable chain stores, fn_1_1698D0, counter bump and fn_1_27E48; same calls and arguments, the saved-register set differs (0x114 vs 0x110) |
| `rel/rel_bec00.cpp` | `fn_1_BEC00` | 200 | 96.0 | two bit-stream reads into +0x70/+0x71; same cursor test, shift and predicate, the local helper is a call rather than inlined (0x118 vs 0x110) |
| `rel/rel_bec00.cpp` | `fn_1_BECC8` | 72 | 88.6 | copies +0xB4/+0xB5 into +0x70/+0x71 after fn_1_B734C; one register differs |
| `rel/rel_c9694.cpp` | `fn_1_C9694` | 284 | 70.5 | id-change update: +0x50 store, fn_1_1031B8 with the 154A0/154A4 floats, then the 0xF8/0xEC refresh with 6C160(3 or 0); same calls and arguments, GC/2.7 colours the inner pointer differently |
| `rel/rel_df67c.cpp` | `fn_1_DF67C` | 180 | 74.6 | walks the +0xD4 slots and calls fn_1_A3778 with {1, source+0x78, self}, then vtable +0x34 with +0xE4; same calls and arguments, loop register allocation differs (fn_1_DF730 99.6) |
| `rel/rel_df97c.cpp` | `fn_1_DF97C` | 300 | 81.6 | lazy allocation by kind from data_124D0 +4/+0x18/+0x2C, else the 0x114 float paths and fn_1_CFA64; same switch and calls, 0x140 vs 0x12C |
| `rel/rel_bb3a0.cpp` | `fn_1_BB3A0` | 296 | 52.1 | writes the 0xA halfword through fn_1_AA38 and two bits (the +0xB8 byte and the (-x)&~x >> 31 predicate of +0xBC); same sequence, GC/2.7 schedules the two bit writes tighter (0x10C vs 0x128) |
| `rel/rel_680cc.cpp` | `fn_1_680CC` | 1280 | 88.2 | singleton manager constructor: same allocator stores, container setup and sixteen lazy creates (allocation through allocator vtable +0x1C, then the slot's constructor); GC/2.7 orders the repeated blocks and colours the temporaries differently |
| `rel/rel_680cc.cpp` | `fn_1_685CC` | 1512 | 78.8 | singleton manager destructor: same sixteen teardowns in order (vtable +0x8 with -1, then the +4 object's vtable +0x2C with the singleton), container destroy and conditional delete; GC/7.2 colours the slot/object registers differently and merges the repeated tails (N1-BOOT) |
| `rel/rel_2696a8.cpp` | `fn_1_2696A8` | 508 | 67.2 | container insert: same three-way lookup on the flag byte through arg+0x18 (0x80 selects the +0x38/+0x3C array, else +0x2C/+0x30 then +0x20/+0x24), same vtable +0x20 call with the owner float, counter bump, grow-by-one on the selected container, fn_1_2A6C20 validation and {owner, 0} key insert through fn_1_231E50; GC/2.7 colours the search, container and key registers differently (N1-BOOT) |
| `ig/igA_800A2254.cpp` | `fn_800A2298` | 72 | 85.8 | computes scale*a+scale*b per component; retail interleaves the three products before the three fmadds and stores x,y,z in order, GC/2.7 finishes each chain before the next; same 16 instructions |
| `ig/igA_800A96C8.cpp` | `fn_800A96C8` | 196 | 89.6 | sibling of `fn_800A90F0` with one vtable level less; same string release addressing difference |
| `ig/igA_8009FBB4.cpp` | `fn_8009FBB4` | 228 | 91.1 | factory + destructor chain with a refcounted member at +8; same calls, the release's header base is folded differently |
| `ig/igA_8009FE34.cpp` | `fn_8009FE34` | 212 | 96.2 | factory + destructor chain with a refcounted member at +0x28; one register differs in the release |
| `ig/igA_800A07A0.cpp` | `fn_800A07A8` | 264 | 96.9 | factory + destructor chain with a string at +0x24 and a refcounted member at +0x18; same sequence, register allocation differs |
| `ig/igA_8009AB04.cpp` | `fn_8009AB04` | 144 | 57.4 | registers a global object with the tables at lbl_80203DC0 and installs fn_8009A770 at +0x30; retail keeps the table base in r31 across the call (saving r29-r31 through _savegpr_29), GC/2.7 sinks the table address after the call and saves two registers inline |
| `ig/igA_800AD448.cpp` | `fn_800AD448` | 196 | 89.6 | factory + destructor chain (0x34-byte object, string at +12); same calls, GC/2.7 addresses the string header through `p` instead of `p-8` |
| `ig/igA_800ADCF4.cpp` | `fn_800ADCF4` | 196 | 89.6 | sibling of `fn_800AD448` with the lbl_80207D0C vtable; same difference |
| `ig/igA_800AEFB0.cpp` | `fn_800AEFB0` | 196 | 89.6 | sibling of `fn_800AD448` with the lbl_80207F74 vtable; same difference |
| `ig/igA_800AF57C.cpp` | `fn_800AF57C` | 196 | 89.6 | sibling of `fn_800AD448` with the lbl_802080C0 vtable; same difference |
| `ig/igA_800AA9E8.cpp` | `fn_800AA9E8` | 144 | 57.4 | registers a global object with the tables at lbl_802078B8 and installs fn_800A669C at +0x34; same calls, GC/2.7 keeps the table base in a different register and saves three registers inline instead of _savegpr_29 |
| `ig/igA_800AD118.cpp` | `fn_800AD118` | 184 | 49.3 | registers a global object with lbl_80207B10, sets a default vector via fn_800ADC60 and a float via fn_8003A1D4; same calls and arguments, register allocation and the vector store schedule differ |
| `ig/igA_8009F874.cpp` | `fn_8009F8A8` | 72 | 88.7 | clears or sets the 16-bit id at +0x24 through fn_80174B30 when the mode argument is 0, passing whether the float differs from lbl_801E6F98; same calls and arguments, register choice differs (the other two accessors of the unit match) |
| `rel/rel_25e74.cpp` | `fn_1_25E74` | 156 | 99.7 | same vtable +0x1C allocation and node stores; GC/2.7 sets the argument register two words differently |
| `rel/rel_25e74.cpp` | `fn_1_25F10` | 96 | 99.6 | same vtable +0xC call and positive-argument delete; one register differs |
| `rel/rel_8aaf8.cpp` | `fn_1_8AAF8` | 16 | 85.0 | same `cntlzw`/`srwi` zero test; GC/2.7 emits the compare form instead of the shifted mask |
| `rel/rel_8aaf8.cpp` | `fn_1_8AB18` | 20 | 75.0 | same scaled index into the +0x10 array; GC/2.7 folds the add into the load addressing |
| `rel/rel_1032d0.cpp` | `fn_1_1032D0` | 56 | 76.7 | same table[hi] dispatch with the low halfword argument; the unpack and load order differ |
| `rel/rel_1032d0.cpp` | `fn_1_103308` | 64 | 85.2 | same guarded dispatch with the sign test; unpack and schedule differ |
| `rel/rel_1389d4.cpp` | `fn_1_1389D4` | 92 | 99.6 | same field stores and two fill loops; one loop induction word differs |
| `rel/rel_1389d4.cpp` | `fn_1_138A30` | 28 | 98.6 | same two pointer stores; GC/2.7 materialises the second address before the first store |
| `rel/rel_2385c8.cpp` | `fn_1_2385C8` | 16 | 85.0 | same zero test on +8; GC/2.7 emits the compare form instead of the shifted mask |
| `rel/rel_2385c8.cpp` | `fn_1_2385D8` | 136 | 95.6 | same vtable +0xC/+0x14 calls, error bit and clears; one saved register differs |
| `rel/rel_138d64.cpp` | `fn_1_138D64` | 56 | 77.9 | same vtable +0x70 call with the stack result buffer; GC/2.7 keeps the vtable in an extra register |
| `rel/rel_138d64.cpp` | `fn_1_138D9C` | 120 | 78.3 | same vtable +0x50/+0x58 chain and 64-bit 1000000 product; register allocation differs |
| `rel/rel_ecd8.cpp` | `fn_1_ECD8` | 16 | 81.2 | same 0x1770-iteration delay loop; GC/2.7 emits `addic.`/`bne` where retail uses `mtctr`/`bdnz` |
| `rel/rel_138ad4.cpp` | `fn_1_138AD4` | 28 | 98.6 | same two vtable stores; GC/2.7 materialises the second address before the first store |
| `rel/rel_138b84.cpp` | `fn_1_138B84` | 28 | 98.6 | same two vtable stores; GC/2.7 materialises the second address before the first store |
| `rel/rel_1d4668.cpp` | `fn_1_1D4668` | 48 | 52.5 | same arena arithmetic (align up, advance used, return old top); GC/2.7 emits `andc` for the mask where retail materialises `~align` with `nor`/`and`, and colours the pointers differently |
| `rel/rel_7da04.cpp` | `fn_1_7DA04` | 52 | 66.3 | same ten-word clear, +0x6C copy and +0x74 byte clear; GC/2.7 emits the loop with a different induction and one extra word |
| `rel/rel_84288.cpp` | `fn_1_84288` | 52 | 89.2 | same 1..6 bounds check and 7-wide byte lookup; GC/2.7 orders the index arithmetic differently |
| `rel/rel_8468c.cpp` | `fn_1_8468C` | 64 | 83.8 | same guarded fn_1_84000 call and zero-byte test; the index arithmetic and compare form differ |
| `rel/rel_76ae8.cpp` | `fn_1_76AE8` | 72 | 74.7 | same four-way descriptor choice from +0x54/+0x58 with the +4 default; GC/2.7 branches in a different order and reloads the global |
| `rel/rel_116884.cpp` | `fn_1_116884` | 72 | 99.4 | same detach(-1) then vtable +0x2C call on the owned object; one register differs |
| `rel/rel_b9f50.cpp` | `fn_1_B9F50` | 76 | n/a | release clear; split from a four-function unit scored 20.0 as a whole |
| `rel/rel_ba018.cpp` | `fn_1_BA018`, `fn_1_BA064` | 340 | n/a | vtable +0x30 dispatch and the two-bit stream writer; split from the same unit |
| `rel/rel_c8558.cpp` | `fn_1_C8558` | 336 | 6.0 | 3-bit stream writer: same buffer/cursor offsets, fit check and LSB-first bit extraction, the compiler keeps the loop tighter than retail's unrolled byte writes (0xE4 vs 0x150) |
| `rel/rel_c9960.cpp` | `fn_1_C9960` | 336 | 6.0 | the same 3-bit writer at another address (identical retail code), same difference |
| `rel/rel_c2bc0.cpp` | `fn_1_C2BC0`, `fn_1_C2CAC` | 408 | 9.8 | transform submit: same global +0x50 lookup, position delta and two stream submits; fn_1_C2CAC keeps only the four live output stores (its 4x4 matrix is dead in retail) |
| `rel/rel_c2d88.cpp` | `fn_1_C2D88` | 352 | 1.1 | orientation ctor: same vtable, u16, float constant and cos/sin quaternion build from bss_68C50; intermediate base-vtable stores are dead and dropped |
| `rel/rel_c2f58.cpp` | `fn_1_C2F58`, `fn_1_C30B8` | 420 | 0.0 | orientation update/copy: same calls, offsets and stream lengths; the matrix buffer is 8 floats because fn_1_62AC0 fills m[3] and m[7], and the dead matrix stores around it are not reproduced |
| `rel/rel_c6ad0.cpp` | `fn_1_C6AD0`, `fn_1_C6B30` | 328 | 100.0, 74.4 | effect ctor/update: same forwarded base args (0x2B, manager float), vtable stores, +0x74 mode select and virtual +0x20 call; the first function matches its first half, the update schedules differently |
| `rel/rel_c78c4.cpp` | `fn_1_C78C4`, `fn_1_C7984` | 316 | 76.3, 100.0 | effect ctor/dtor: same base call (0x30), manager fields, virtual call and refcount +-1; register allocation differs throughout |
| `rel/rel_ca9dc.cpp` | `fn_1_CA9DC` | 308 | 5.2 | spin setup: same base call, angle scaling by manager +0x40 and the two constants, cos/sin quaternion around the 154D4/154D8 axis and fn_1_5AF9C call; retail's 4th components are uninitialized stack, written as 0 |
| `ig/igA_8009F10C.cpp` | `fn_8009F10C` | 100 | 88.9 | forwards the vtable call at 0x8C with a 12-byte scratch row indexed by the 16-bit id; same call and arguments, register choice and scratch scheduling differ |
| `ig/igA_8009F10C.cpp` | `fn_8009F170` | 1336 | 75.6 | update packet: same vtable calls (0x84/0x74/0x78/0x7C/0x80/0x88) with the same arguments, field offsets and divisors (74/170/15); mwcc schedules the bit loop and the four byte blocks differently (0x534 vs 0x538 bytes) |
| `ig/igA_8009F10C.cpp` | `fn_8009F6A8` | 92 | 29.1 | same bit permutation of the 16-bit packet (verified bit by bit against the twelve rlwinm/clrlslwi ops); mwcc merges the OR chain into fewer rotates (0x34 vs 0x5C bytes) |
| `ig/igA_8009F10C.cpp` | `fn_8009F704` | 368 | 91.3 | field index to normalized float: same switch cases (10/11/14/15), same divisors and virtual 0x64 fallback returning 1.0f/0.0f; one branch order differs |
| `ig/igA_800A99AC.cpp` | `fn_800A99AC` | 616 | 69.9 | broad-phase registration: same 20 registration calls with the same callbacks, globals and contexts; mwcc keeps the two loaded globals in different registers |
| `ig/igA_800A99AC.cpp` | `fn_800A9C14` | 360 | 64.8 | plane from point+direction: same fn_800AD880/fn_800AD8E4/fn_800AD7AC calls and arguments, same normalization; the Newton steps are written as a helper so the schedule differs |
| `ig/igA_800A99AC.cpp` | `fn_800A9D7C` | 296 | 73.0 | plane from normal: same stores, normalization and fn_800AD7AC(&n, arg1, nz, arg1->x, nx, arg1->z) arguments; register allocation differs |
| `ig/igA_800A99AC.cpp` | `fn_800A9EA4` | 76 | 51.6 | point projection: identical arithmetic t = -(n.p - d), out = t*n + p; retail keeps the products in different registers |
| `ig/igA_800A99AC.cpp` | `fn_800A9EF0` | 112 | 76.4 | same early z0 > z1 reject, fn_800A15E8(arg1, ~idx & 7, &v) call and fn_800AA5C8 == 2 result; scheduling differs |
| `ig/igA_800A99AC.cpp` | `fn_800A9F60` | 92 | 99.9 | same reject (z1 < 0) and (n.p - d) <= z1 test; one word scheduled differently |
| `ig/igA_800A99AC.cpp` | `fn_800A9FBC` | 112 | 99.9 | same sum-of-normals squared test against the epsilon and 0 <= d + z1 fallback; one word differs |
| `ig/igA_800A99AC.cpp` | `fn_800AA02C` | 124 | 98.4 | same dot/f5 = n.p - d early accept and w*(n.(x2,x1,y2)) + f5 <= 0 tail; two words differ |
| `ig/igA_800A99AC.cpp` | `fn_800AA0A8` | 244 | 73.6 | same fabs(dot -/+ 1.0f) < eps branches, c > d compare and scaled-point fn_800AA5C8 call; the sign clear is a union helper |
| `ig/igA_800A99AC.cpp` | `fn_800AA19C` | 764 | 72.5 | switch on idx 0..7 with the same 16 fn_800AA5C8 calls and the same stack vectors per case (read from the retail jump table); register allocation differs |
| `ig/igA_800A99AC.cpp` | `fn_800AA498` | 116 | 99.9 | same z1 < 0 reject, t <= -z1 -> 2 and t <= z1 result; one word differs |
| `ig/igA_800A99AC.cpp` | `fn_800AA50C` | 188 | 62.9 | same two fn_800AA5C8 calls (arg1+8 and the summed vector) and 2/1/0 result table; register allocation differs |
| `ig/igA_800ADFD8.cpp` | `fn_800ADFD8` | 76 | 30.4 | cross product of two 4-vectors with w = 1; same three determinant expressions, mwcc schedules the loads and products differently |
| `ig/igA_800ADFD8.cpp` | `fn_800AE024` | 76 | 64.7 | in-place cross product; the old components are kept in locals (retail also reads them before storing), w = 1; register allocation differs |
| `ig/igA_800ADFD8.cpp` | `fn_800AE070` | 848 | 81.7 | clamp to the min/max 4-vectors then pack 255*v+0.5 in the six format orders (0..4, 6); same cases, mwcc orders the clamp and conversion blocks differently |
| `ig/igA_800ADFD8.cpp` | `fn_800AE3C0` | 848 | 93.3 | unpack a packed colour into the 4-vector in the six format orders; same channel shifts and /255.0f, only the store schedule differs |
| `ig/igA_800ADFD8.cpp` | `fn_800AE710` | 100 | 27.1 | lerp a + (b - a) * t on all four components; retail keeps the operands in different registers and pairs the stores |
| `ig/igA_800ADFD8.cpp` | `fn_800AE774` | 164 | 53.2 | row-vector x 4x4 transform (no translation); same eight products per output component, mwcc reassociates the adds |
| `ig/igA_800ADFD8.cpp` | `fn_800AE818` | 160 | 39.7 | same transform with the translation column added; same matrix offsets, different register allocation |
| `ig/igA_800ADFD8.cpp` | `fn_800AE8B8` | 148 | 68.4 | static initializer of the colour basis table (zero, one, four unit vectors at +0x20..0x80) from the 1.0f/0.0f rodata pair; same stores, different order |
| `ig/igA_800B1708.cpp` | `fn_800B1708` | 204 | 92.3 | texture-cache constructor: same fn_8004B124(0x10, fn_800DF1D8) allocation, two vtable 0xBC allocations (4 x 0x2C and 4 x 2) and index init; store order differs |
| `ig/igA_800B1708.cpp` | `fn_800B17D4` | 340 | 81.1 | rebuilds the free index list from count-1 down, grows it through vtable 0xC4 when full, then releases both blocks and clears 0x3E8/0x3EC; same calls, loop form differs |
| `ig/igA_800B1708.cpp` | `fn_800B1928` | 368 | 87.5 | pushes one entry into the pool (fn_8004B2C0 grow, 0xB0 memset, index refill) and copies the 8 argument fields to the 0x2C record; same stores, schedule differs |
| `ig/igA_800B1708.cpp` | `fn_800B1A98` | 156 | 75.6 | entry switch: same two 0x2C records, the f1C == 2 test and the vtable 0x2D4 call with 0x418..0x424 (4 x s16 + 2 floats); register choice differs |
| `ig/igA_800B1708.cpp` | `fn_800B1B34` | 40 | 74.9 | reads fields 0 and 4 of the 0x2C record into the two out pointers; retail keeps the base in r7, mwcc reloads it |
| `ig/igA_800B1708.cpp` | `fn_800B1B5C` | 216 | 88.5 | texture download: same fn_800E7FD8, fn_8018F54C(a,b,c,d), fn_8018F618(tex->f20, f24, f04, flag), fn_8018FF04(tex->f34, 0), GX sync calls; flag from c/2 == f20 and d/2 == f24 |
| `ig/igA_800B1708.cpp` | `fn_800B1C34` | 252 | 91.6 | same download path plus the 0x14-record table search on tex->f00 and fn_8018F618(..., tbl.f10, 0); only the loop shape differs |
| `ig/igA_800B1708.cpp` | `fn_800B1D30` | 648 | 76.3 | swizzled copy: same bpp switch (4/8/16/32), source offset bpp*(bh*(bw*(col+row*w)))>>1, per-format inner loops and destination strides; register allocation differs |
| `ig/igA_800B1708.cpp` | `fn_800B1FB8` | 280 | 90.0 | flush path: same table search on f2C (0x12 default), fn_8018F618, vtable 0x70, DCStoreRangeNoSync(f34, f30), PPCSync, GX calls; one compare order differs |
| `ig/igA_800B1708.cpp` | `fn_800B20D0` | 904 | 83.2 | texture convert: same kind/sub switch (0, 1..23, 24), table search, GXGetTexBufferSize, two vtable 0xB8 allocations, fn_800B1D30, fn_800CC1CC(buf, f04, w, h), fn_800C93D8(obj, type, h), vtable 0x64/0x68/0x6C/0x70/0x74 and the refcount release; register allocation differs |
| `ig/igA_8009B63C.cpp` | `fn_8009B63C` | 144 | 50.1 | table setup: same fn_80056B18/fn_800566BC/fn_80056674/fn_80048270/fn_80056738 calls with the lbl_80204178 fields; the two argument-less calls reuse the previous return registers in retail, mwcc passes zeros |
| `ig/igA_8009B63C.cpp` | `fn_8009B764` | 196 | 93.4 | copies the four floats from the per-index table entry to the node, with the same vtable 0x88 / fn_8008BDE0 fallback; one word differs |
| `ig/igA_8009B63C.cpp` | `fn_8009B828` | 196 | 93.4 | same fallback and table lookup storing the node's four floats into the entry; one word differs |
| `ig/igA_8009B63C.cpp` | `fn_8009B8EC` | 220 | 79.6 | lazy table init: same refcount release, fn_800BAB74(size), then 0x80 rounds of fn_8004E1C0 + fn_800BA7F4 + fn_8005B9F8 + release; register allocation differs |
| `ig/igA_8009B63C.cpp` | `fn_8009B9C8` | 92 | 95.7 | table teardown: same refcount release guarded by the null check, then the global is cleared; one compare differs |
| `ig/igA_8009D1B4.cpp` | `fn_8009D1B4` | 156 | 74.6 | table setup: same fn_80056B18/fn_800566BC/fn_80056674/fn_80031D30/fn_80056738 calls, the vtable store at +0x34 and lbl_80204868 field offsets; register allocation differs |
| `ig/igA_8009D1B4.cpp` | `fn_8009D290` | 132 | 83.7 | reads the seven values from the virtual 0x2DC call into the object (four ints at 0xC..0x18, two floats at 0x20/0x24); same call and arguments, stack slot order differs |
| `rel/rel_be9d4.cpp` | `fn_1_BE9D4`, `fn_1_BEA4C` | 224 | 79.5 | projectile hit dispatch: same owner checks, sound call and virtual slots 0x30/0x40; fn_1_BEA4C's tail call to fn_1_E024C keeps fewer registers |
| `rel/rel_e0e70.cpp` | `fn_1_E0E70` | 276 | 73.8 | explosion setup: same stream calls, event registration and manager float select; register allocation around the position vector differs |
| `rel/rel_dd378.cpp` | `fn_1_DD378`, `fn_1_DD434` | 336 | 93.2 | crate ctors: same fn_1_CFD30 argument registers, vtable pair and field clears; fn_1_DD434 matches exactly, fn_1_DD378 differs in the aligned vector frame |
| `rel/rel_d2f48.cpp` | `fn_1_D2F48` | 328 | 76.3 | crate update: same stream creation, event and mode select; the 64-bit window test is plain 64-bit arithmetic while retail halves the +0xA8 pair with a rotate/addze rounding sequence |
| `rel/rel_c3828.cpp` | `fn_1_C3828` | 324 | 62.4 | effect emitter ctor: same base call, stream callbacks and four-times matrix copy; base-ctor argument registers are declared as observed |
| `rel/rel_d3788.cpp` | `fn_1_D3788`, `fn_1_D37D0` | 384 | 64.6 | crate pickup: same stream/event calls and mode select; retail leaves r8 undefined in the fn_1_1031B8 call, so it is not passed |
| `rel/rel_dbbdc.cpp` | `fn_1_DBBDC`, `fn_1_DBBE4`, `fn_1_DBC2C` | 396 | 76.8 | nitro crate: same dtor thunk, ctor and update; the 5.0f store and mode select are reproduced, register allocation differs |
| `rel/rel_be7ec.cpp` | `fn_1_BE7EC`, `fn_1_BE850` | 364 | 98.6 | two-bit stream writer: same buffer/count/index updates and flag bytes; fn_1_BE7EC matches, fn_1_BE850 differs in the bit index schedule |
| `rel/rel_c3974.cpp` | `fn_1_C3974` | 376 | 68.7 | second emitter ctor: same five-argument base call, callbacks, rodata seeds and matrix copies; the two dead vector copies retail writes to the stack are dropped |
| `rel/rel_2642c4.cpp` | `fn_1_2642C4` | 60 | 75.0 | clear of a 12-byte-element container: same count `(end-begin+11)/12` and count reset; the empty destructor loop is dropped by mwcc from plain C |
| `rel/rel_27329c.cpp` | `fn_1_27329C` | 60 | 74.9 | same container clear with 0x60-byte elements; identical count arithmetic and reset, the empty loop is not reproduced |
| `rel/rel_84000.cpp` | `fn_1_84000` | 64 | 96.3 | same signed /32 index, %32 bit and zero-test; GC/2.7 ends the test with rlwinm instead of retail's srwi |
| `rel/rel_115b9c.cpp` | `fn_1_115B9C` | 84 | 99.5 | same virtual create(0xB98), null check and hand-off to fn_1_115BF0; mwcc loads the vtable into r5 where retail uses r12 |
| `rel/rel_1b8dcc.cpp` | `fn_1_1B8DCC` | 84 | 99.5 | same boot-manager fetch (+0x54) and virtual slot 0x2C call; mwcc loads the vtable into r5 where retail uses r12 |
| `rel/rel_6c4c.cpp` | `fn_1_6C4C` | 132 | 96.9 | boot-object destructor: same +0x5DCC release through the vtable, notify calls and conditional delete; register allocation of the vtable call differs |
| `rel/rel_7228.cpp` | `fn_1_7228` | 140 | 93.0 | same 0xFA-slot scan with the type-2 state transition and 0x60 stride; loop register allocation differs |
| `rel/rel_f540.cpp` | `fn_1_F540` | 136 | 99.4 | same two vtable releases and field clears; mwcc loads the vtables through different registers |
| `rel/rel_1213c.cpp` | `fn_1_1213C` | 136 | 37.6 | same virtual query, reuse check, sound-state reset and stream call; the virtual call setup and the resulting register allocation differ throughout |
| `rel/rel_12870.cpp` | `fn_1_12870` | 136 | 99.1 | same three-times loop with the query, stop(3) and reset virtual calls; vtable load registers differ |
| `rel/rel_20764.cpp` | `fn_1_20764` | 128 | 97.8 | same four 0x170-byte sub-object inits with the redundant i<4 guard; loop register allocation differs |
| `rel/rel_22078.cpp` | `fn_1_22078` | 140 | 83.7 | same 0x28-entry clear, two counters and 0x1B-entry float fill from four constants; loop induction and register order differ |
| `rel/rel_27e48.cpp` | `fn_1_27E48` | 140 | 94.0 | same manager fetch, 0x20-byte create via slot 0x1C, optional fill and hand-off; vtable call registers differ |
| `rel/rel_4c518.cpp` | `fn_1_4C518` | 140 | 64.4 | same engine/state comparison and 3/7 dispatch with the 7-vs-3 special case; branch order and register allocation differ |
| `rel/rel_6c6bc.cpp` | `fn_1_6C6BC` | 152 | 99.6 | same signed compare, slot-0x14 switch and restore/commit of the 0x1C..0x1E state; three words differ around the call |
| `rel/rel_aaac0.cpp` | `fn_1_AAAC0` | 124 | 98.5 | same strcmp scan of 0xCC-byte records returning the index or -1; register allocation differs |
| `rel/rel_ae560.cpp` | `fn_1_AE560` | 140 | 99.4 | same 0x1D-entry name scan, 0x12 fallback and -1 default; only the tail branch layout differs |
| `rel/rel_aedb0.cpp` | `fn_1_AEDB0` | 152 | 78.3 | same mode guard, frame stamp and 3/1/0 state select; branch layout and register allocation differ |
| `rel/rel_13aec4.cpp` | `fn_1_13AEC4` | 124 | 97.6 | same list unlink of the first matching key and release via slot 0x2C; register allocation differs |
| `rel/rel_13b5b4.cpp` | `fn_1_13B5B4` | 124 | 62.7 | same name scan over the +8 table returning the +0x20 pointer; loop register allocation and scheduling differ |
| `rel/rel_168a38.cpp` | `fn_1_168A38` | 100 | 97.0 | same move-to-tail of the current node, value store and counter bump; mwcc orders the reloads differently |
| `rel/rel_16cd58.cpp` | `fn_1_16CD58` | 116 | 98.3 | same virtual destroy loop over the +0x30 array and count reset; register allocation differs |
| `rel/rel_231290.cpp` | `fn_1_231290` | 96 | 92.5 | same key scan of 0x10-byte records with the -1 fallback and +0xC result; mwcc materialises the offset differently |
| `rel/rel_23147c.cpp` | `fn_1_23147C` | 148 | 88.2 | same key scan then the per-record table index by another argument; register allocation differs |
| `rel/rel_2348c8.cpp` | `fn_1_2348C8` | 112 | 92.9 | same ceil of the double constant driving +0x14 and the fractional part +0x18; constant load order differs |
| `rel/rel_2419f0.cpp` | `fn_1_2419F0` | 128 | 82.6 | same two virtual queries, formatted buffer and length store; call setup and buffer handling differ |
| `rel/rel_26a124.cpp` | `fn_1_26A124` | 124 | 78.8 | same +0x14/+0x50 ordering swap and 64-bit key hand-off to fn_1_275BE4; the key assembly differs |
| `ig/igA_800A66FC.cpp` | `fn_800A66FC` | 84 | 13.3 | identity matrix: same 21 instructions and store order, mwcc colours the 1.0f/0.0f constants into f0/f1 swapped (retail f1=1.0f, f0=0.0f); both declaration orders tried |
| `ig/igA_800A66FC.cpp` | `fn_800A67F4` | 228 | 25.6 | 4x4 matrix multiply; retail uses paired singles (psq_l/ps_muls0/ps_madds1), the equivalent C is a scalar triple loop with the same a*b product |
| `ig/igA_800A66FC.cpp` | `fn_800A68D8` | 276 | 2.9 | m = b*m: retail keeps the 4x4 loop unrolled with the transpose written to the stack and copied back through fn_800A6E3C; equivalent loop computes the same product |
| `ig/igA_800A66FC.cpp` | `fn_800A69EC` | 1104 | 70.8 | 16-component epsilon compare; equivalent `&&` chain over fabs(b-a) < eps, retail unrolls with one stack temp per component and returns 1/0 |
| `ig/igA_800A66FC.cpp` | `fn_800A6E3C` | 68 | 22.4 | 16-float copy; retail moves two floats per psq_l/psq_st pair, equivalent scalar loop copies the same 16 floats |
| `ig/igA_800A66FC.cpp` | `fn_800A6E80` | 96 | 71.5 | identity with translation column; same 24 stores, retail schedules the two translation loads before the identity block |
| `ig/igA_800A66FC.cpp` | `fn_800A6EE0` | 28 | 70.6 | set translation column; retail interleaves the three loads and stores, mwcc pairs each load with its store |
| `ig/igA_800A66FC.cpp` | `fn_800A6EFC` | 28 | 70.6 | read translation column; same three loads/stores, interleaving differs |
| `ig/igA_800A66FC.cpp` | `fn_800A6F18` | 160 | 97.4 | translation column += m*(v,1); same four fmadd chains, two words scheduled differently |
| `ig/igA_800A66FC.cpp` | `fn_800A6FB8` | 208 | 26.9 | per-row scale by w*v; retail unrolls all four rows reloading w, mwcc keeps the loop |
| `ig/igA_800A66FC.cpp` | `fn_800A7088` | 80 | n/a | identity then diagonal scale; retail calls fn_800A66FC, mwcc inlines the identity (0xA4 vs 0x50), so objdiff cannot score the pair |
| `ig/igA_800A253C.cpp` | `fn_800A253C` | 204 | 57.2 | table setup: same fn_80056B18/fn_800566BC/fn_80056674/fn_800ADC60/fn_80056738 calls with the traced arguments and the lbl_80206550 offsets (+8, +0x20/+0x28/+0x30); retail keeps the table base in r31 and uses _savegpr_29, mwcc rematerialises the base and needs only r30/r31 |
| `rel/rel_d4cd8.cpp` | `fn_1_D4CD8`, `fn_1_D4D48` | 320 | 2.7 | stream ctor/update: same base call (a, b, 0x1C), stream creation/start and mode select; the 64-bit window guard is plain 64-bit arithmetic while retail halves the +0xA8 pair with a rotate/addze rounding sequence, so the schedule differs throughout |
| `rel/rel_df2bc.cpp` | `fn_1_DF2BC`, `fn_1_DF31C` | 304 | 2.7 | stream ctor/update, same shape as `rel_d4cd8.cpp`: same forwarded base call (a, b, 0x20), stream creation and mode select; the 64-bit window guard is plain 64-bit arithmetic while retail halves the +0xA8 pair with a rotate/addze sequence |
| `rel/rel_e0fb4.cpp` | `fn_1_E0FB4` | 100 | 2.7 | sound stream ctor: same forwarded fn_1_E079C(this, a, 0xC, 0), +4 vtable store and fn_1_68E30 stream at +0x34; the sweep reports all 25 words identical under relocation masking (the fuzzy metric still scores it low) |
| `rel/rel_c4be4.cpp` | `fn_1_C4BE4`, `fn_1_C4D3C` | 408 | 2.7 | bit-stream read helper: same 3-bit extract from stream+4 at +0xC into +0x40 with the byte-swap, and the +0x100 field copy; the byte-chunk loop is transcribed instruction for instruction, mwcc keeps it 0x14 bytes longer |
| `rel/rel_c88cc.cpp` | `fn_1_C88CC`, `fn_1_C8A24` | 408 | 2.7 | same 3-bit read helper as `rel_c4be4.cpp` after fn_1_C2F58, second function copies arg1->0x70 to +0x40 |
| `rel/rel_c9ef8.cpp` | `fn_1_C9EF8`, `fn_1_CA050` | 408 | 2.7 | same 3-bit read helper as `rel_c4be4.cpp` after fn_1_C2F58, second function copies arg1->0x70 to +0x40 |
| `rel/rel_e0030.cpp` | `fn_1_E0030`, `fn_1_E0188` | 408 | 2.7 | bit-stream read helper: same 2-bit extract from stream+4 at +0xC into +0x90 with the byte-swap after fn_1_D1530, second function copies arg1->0xD0 to +0x90 |
| `rel/rel_d1dd4.cpp` | `fn_1_D1DD4`, `fn_1_D1E1C` | 468 | 2.7 | sound stream ctor/update: same forwarded base call (a, b, 0x22), lazy fn_1_68E30 stream, fn_1_1031B8 event with the three self+8 floats and mode select (2/1/0, fn_1_6C43C); register allocation and the float argument setup differ |
| `rel/rel_c5988.cpp` | `fn_1_C5988`, `fn_1_C5B28` | 496 | 2.7 | 3-bit read helper plus a single-bit read into +0x44, and the +0x70/+0x74 field copy; the byte-chunk loops are transcribed instruction for instruction, mwcc keeps them longer |
| `rel/rel_dfc24.cpp` | `fn_1_DFC24`, `fn_1_DFC84` | 432 | 2.7 | stream update (virtual +0x30 test, virtual +0x34(0), base fn_1_CFF2C) and the 2-bit big-endian write of self+0xD0; the byte-chunk insert loop is transcribed instruction for instruction |
| `rel/rel_c7a20.cpp` | `fn_1_C7A20` | 500 | 2.7 | normalized byte write: same clamp of self+0x74 to [0, (*lbl_1_bss_3ECF0)+0x50], 255/upper scaling, unsigned conversion and 8-bit big-endian insert; mwcc shapes the bit loop differently |
| `rel/rel_e1090.cpp` | `fn_1_E1090`, `fn_1_E110C`, `fn_1_E1180` | 312 | n/a | stream transform submit (two vector submits and flush), 4-float copy and mode-2 send returning stream+0x1C; no fuzzy score measured, the unit is small and the calls/offsets are verified |
| `rel/rel_e1c14.cpp` | `fn_1_E1C14` | 428 | n/a | 32-bit stream read submitted as fn_1_25B08(fn_1_258D0(*lbl_1_bss_84C0), value); the byte-chunk read loop is transcribed instruction for instruction |
| `rel/rel_e260c.cpp` | `fn_1_E260C` | 452 | n/a | 5-bit stream read plus one flag bit dispatching to fn_1_A1BD8/fn_1_A1D34(*lbl_1_bss_237EC, value); the read loops are transcribed instruction for instruction |
| `ig/igA_8009E934.cpp` | `fn_8009E934` | 216 | 90.4 | factory: same 0x4C allocation, igObject constructor, the two vtable stores, the +0x390 slot read and the ref release at +8; mwcc schedules the destroy chain and keeps the result in a different register |
| `ig/igA_8009A654.cpp` | `fn_8009A654` | 284 | 52.8 | table setup: same fn_80056B18/fn_800566BC(4)/fn_80056674/fn_800A9634(identity)/fn_80066930(-1)/fn_80056738 calls with the traced arguments and lbl_80203C50 offsets (+0x14, +0x54/+0x64/+0x74); register allocation differs |
| `ig/igA_8009BCEC.cpp` | `fn_8009BCEC` | 144 | 57.4 | table setup: same fn_80056B18/fn_800566BC(2)/fn_80056674(+1)/callback store at +0x30/fn_80056738 calls with lbl_802042C0 offsets (+0x18, +0x30/+0x38/+0x40); register allocation differs |
| `ig/igA_8009BCEC.cpp` | `fn_8009BDBC` | 36 | 88.9 | stores the 16-bit value at +0x4C then forwards it; one word differs |
| `ig/igA_8009BCEC.cpp` | `fn_8009BDE0` | 60 | 93.0 | sign-extends the +0x4C halfword into the fn_80086E74 argument after fn_80086E7C; one word differs |
| `ig/igA_8009BCEC.cpp` | `fn_8009BE1C` | 116 | 78.4 | identity matrix then vtable 0x330(obj, halfword+0xA, m) and 0x74(self, m); register allocation differs |
| `ig/igA_8009C84C.cpp` | `fn_8009C84C` | 232 | 97.6 | factory: same 0x9C allocation, igObject constructor, three vtable stores, the ref at +0x18, two identity matrices at +0x1C/+0x5C and the +0x390 slot read; two words differ |
| `ig/igA_8009CACC.cpp` | `fn_8009CACC` | 304 | 93.1 | table setup: same seven fn_800566BC entries, lazy fn_800575B0 object, element flag stores (0x26/0x2C/0x34/0x38) and fn_80045A94(-1); register allocation differs |
| `ig/igA_8009D888.cpp` | `fn_8009D888` | 448 | 60.3 | ref-counted lookup: same fn_8005A8B4, fn_80055FB0, fn_8005A5AC class test, vtable 0x58/0x5C dispatch, addRef and two releases; mwcc copies and releases the igRef temporaries in a different order |
| `ig/igA_8009F9BC.cpp` | `fn_8009F9E0` | 184 | 90.1 | four-slot loop: same fn_8009FDF4(0) create, vtable 0x78(index)/0x84(arg) with a u16 index, fn_8005B9F8(self+8, obj) and release; retail keeps obj in a stack slot and fewer saved registers, so register allocation differs |
| `ig/igA_8009F9BC.cpp` | `fn_8009FA98` | 260 | 90.7 | pad read: same fn_80174784, PADClamp and per-controller vtable 0x8C(arg, &pad[index]) with index from 0x74 when the count is not 4; self->mgr reloaded per iteration, retail hoists the pad base, register allocation differs |
| `ig/igA_800A0064.cpp` | `fn_800A0064` | 340 | 94.6 | table setup: same ten fn_800566BC entries, element type stores, lazy fn_800575B0 object, fn_80072D28(0xFFFF), four fn_800710F8(0) calls and fn_80056738; register allocation differs |
| `ig/igA_800A0A58.cpp` | `fn_800A0A58` | 320 | 91.2 | table setup: same fn_800566BC(0xA), fn_80045A94(0x280/0x1C0/-1), lazy object, fn_8001F2FC(1), fn_80069550(0), fn_80056738 and the +0x40 callback store; register allocation differs |
| `ig/igA_800A1050.cpp` | `fn_800A1050` | 228 | 88.0 | table setup: same fn_800566BC(1), lazy object at element +0x38, flag store at +0x34, fn_80056738 and the +0x3C callback; register allocation differs |
| `ig/igA_800AA654.cpp` | `fn_800AA654` | 84 | 72.9 | interval test then fn_800A156C + fn_800B1144(out, m, 8); the float compare and stack slot order differ |
| `ig/igA_800AA654.cpp` | `fn_800AA6A8` | 104 | 54.2 | v = src+8..10 + src->14 * dst+8..10 then fn_800AA618(dst, v); three fmadds in a different order |
| `ig/igA_800AA654.cpp` | `fn_800AA710` | 116 | 53.5 | v = src+8..10 + src->20 * src->14/18/1C then fn_800AA618(src, v) and fn_800AA618(dst, v); three fmadds in a different order |
| `ig/igA_800A9494.cpp` | `fn_800A9494` | 116 | 99.7 | count forwarder: same (self->14 >> 2) & 0x3FFF, lazy fn_8003A334 and vtable 0xC4(global, a, b*count); one word differs |
| `ig/igA_800A9494.cpp` | `fn_800A9538` | 244 | 79.1 | sixteen-float sprintf into lbl_80207758 then manager interning via fn_80046988/fn_8004679C/fn_800468DC; variadic argument shuffling differs |
| `ig/igA_800ABCBC.cpp` | `fn_800ABCBC` | 212 | 34.7 | table setup: same fn_80056B18/fn_800566BC(3)/fn_80056674/fn_800ADC60 vectors {x,x,x} and {x,y,x}/fn_80056738 calls; register allocation and float constant reuse differ |
| `ig/igA_800AD200.cpp` | `fn_800AD200` | 44 | 43.6 | 2D lerp: same a + t*(b-a) fmadds for both components |
| `ig/igA_800AD200.cpp` | `fn_800AD22C` | 64 | 65.1 | float static initializer for lbl_80239ACC ({a,a,b,a,a,b}); store order differs |
| `ig/igA_800AD200.cpp` | `fn_800AD26C` | 116 | 99.7 | count forwarder, same as fn_800A9494; one word differs |
| `ig/igA_800AD200.cpp` | `fn_800AD310` | 156 | 79.4 | two-float sprintf into lbl_80207BF0 then manager interning; variadic argument shuffling differs |
| `ig/igA_800AEDCC.cpp` | `fn_800AEDCC` | 116 | 99.7 | count forwarder, same as fn_800A9494; one word differs |
| `ig/igA_800AEDCC.cpp` | `fn_800AEE70` | 164 | 75.6 | four-float sprintf into lbl_80207F68 then manager interning; variadic argument shuffling differs |
| `ig/igA_800B0BFC.cpp` | `fn_800B0BFC` | 96 | 68.8 | hash insert: same index (a*(a+2)-b or a+b*b), count checks and table store against lbl_80239D14 |
| `ig/igA_800B0BFC.cpp` | `fn_800B0C5C` | 96 | 68.8 | same hash insert against lbl_80239D18 |
| `ig/igA_800B0BFC.cpp` | `fn_800B0CBC` | 96 | 68.8 | same hash insert against lbl_80239D1C |
| `ig/igA_800AF294.cpp` | `fn_800AF294` | 256 | 36.2 | byte-order read through a six-way mode switch (jump table); same byte assembly per mode, mwcc builds the switch differently |
| `ig/igA_800AF294.cpp` | `fn_800AF394` | 224 | 78.1 | byte-order write through a six-way mode switch; same byte order per mode |
| `ig/igA_800AF294.cpp` | `fn_800AF4A4` | 168 | 76.1 | four-byte sprintf into lbl_802080B0 then manager interning via fn_80046988/fn_8004679C/fn_800468DC; register allocation differs |
| `ig/igA_800AF860.cpp` | `fn_800AF860` | 264 | 68.3 | weighted skinning: out = sum_j w_j * (pos * M_j + t_j) with the w > threshold skip; same three rows and stride, mwcc schedules the fmadd chains differently |
| `ig/igA_800AFC58.cpp` | `fn_800AFC58` | 176 | 68.8 | skinning accumulator: out = src_i + sum_j w_j * M_j[i]; same 0xC stride and stores |
| `ig/igA_800AFC58.cpp` | `fn_800AFD08` | 328 | 11.8 | unrolled-by-two skinning accumulator; retail uses paired singles (psq_l/ps_madds0) for the two-vertex block and a scalar tail, the equivalent C is scalar |
| `ig/igA_800B009C.cpp` | `fn_800B009C` | 188 | 38.9 | fills twelve global slots from the creator calls after each fn_8004E1C0; same calls and stores, mwcc schedules the pairs differently |
| `ig/igA_800B070C.cpp` | `fn_800B070C` | 524 | 15.8 | releases the twelve refs at lbl_80239C18+0xFC..0x128; retail unrolls each release with its own vtable load, the equivalent loops |
| `ig/igA_800B36B8.cpp` | `fn_800B36B8` | 112 | 74.2 | id selection: same range check, linear scan of the ids array and the +0x448/+0x44C stores; register allocation differs |
| `ig/igA_800B36B8.cpp` | `fn_800B3728` | 24 | 90.0 | clears the selected id and returns whether the flag byte is zero (retail cntlzw/srwi, mwcc compare); one word differs |
| `ig/igA_800B3928.cpp` | `fn_800B3940` | 136 | 40.3 | registers five jump-table entries through fn_8002CE2C with the +0x28/+0x34/+0x38 offsets; register allocation differs |
| `ig/igA_800B333C.cpp` | `fn_800B333C` | 144 | 79.3 | table destroy: same reverse vtable 0x2F4 loop, fn_8004B2E0 on the two arrays and fn_8004B32C on the table; register allocation differs |
| `rel/rel_ad170.cpp` | `fn_1_AD170` | 68 | 99.4 | same two releases (fn_801672C8 then vtable slot 0xA0); mwcc keeps the vtable in r4 where retail uses r12 |
| `rel/rel_27f04.cpp` | `fn_1_27F04` | 96 | 52.7 | same vtable/scale stores, three floats and the payload pointer; retail keeps the vector loads ahead of the stores, mwcc interleaves load/store and needs one more instruction |
| `rel/rel_20878.cpp` | `fn_1_20878` | 100 | 98.9 | same move-first-to-tail of the +0x740/+0x744 list with the count bump; four words of register choice differ |
| `rel/rel_219f4.cpp` | `fn_1_219F4` | 104 | 99.6 | same helper reset/extent cache and virtual slot 0x14 call; two words differ in the call setup |
| `rel/rel_a2378.cpp` | `fn_1_A2378` | 128 | 74.1 | same 0x58-stride name scan returning the record or null; the loop induction is 0x10 bytes longer in mwcc |
| `rel/rel_278024.cpp` | `fn_1_278024` | 140 | 54.4 | same back-to-front destroy of the 0x34-byte array and count reset; retail's inlined destructor guard checks (three `addic.` before the call) are not reproduced |
| `rel/rel_6c0d8.cpp` | `fn_1_6C0D8` | 136 | 82.9 | same manager lock, child bind and +0xDC/+0xE4 size sum; mwcc orders the field loads differently and is 4 bytes shorter |
| `rel/rel_94b0.cpp` | `fn_1_94B0` | 160 | 99.5 | same two virtual loops (slot 0xC then 0x10) over the +0x40 queue and count reset; four words of register choice differ |
| `rel/rel_38944.cpp` | `fn_1_38944` | 164 | 61.5 | same container iteration at +0x164 releasing each node through slot 0x14; mwcc's iterator compare is 0x10 bytes shorter |
| `rel/rel_13a638.cpp` | `fn_1_13A638` | 160 | 85.8 | same slot-0x1C allocation of 0x44 bytes, three sub-object initials, five-argument setup and tail store; mwcc is 4 bytes shorter |
| `rel/rel_179e94.cpp` | `fn_1_179E94` | 160 | 53.2 | same descriptor tag check, range test and table read returning whether the third byte is zero; retail's unaligned byte extraction is 0x30 bytes longer than mwcc's |
| `rel/rel_209b8.cpp` | `fn_1_209B8` | 176 | 62.4 | same helper release plus virtual teardown of the +0x738 list; loop shape and register allocation differ |
| `rel/rel_6ee4.cpp` | `fn_1_6EE4` | 176 | 74.4 | same 0x60-byte record state switch (case 3 returns +0x58 after setting +0x50 = 9, case 4 only sets it); mwcc lays the switch out 0x2C shorter |
| `rel/rel_11f00.cpp` | `fn_1_11F00` | 176 | 52.1 | same bitmap/parallel-value scan clearing the first matching bit; mwcc's bit-index arithmetic is 0x10 bytes shorter |
| `rel/rel_7d01c.cpp` | `fn_1_7D01C` | 184 | 98.4 | same float copies, two clear loops, name format and counter reset; three words of loop addressing differ |
| `rel/rel_2b63c.cpp` | `fn_1_2B63C` | 184 | 61.8 | same list seek with mask/type filters; mwcc hoists the end computation and is 0xC shorter |
| `rel/rel_8a878.cpp` | `fn_1_8A878` | 184 | 86.5 | same header copy from the current 12-byte record, 0x1A-entry clear and manager reset; mwcc is 0x18 shorter |
| `rel/rel_6be90.cpp` | `fn_1_6BE90` | 188 | 97.4 | same state switch teardown, bound-object release and handle clears; four words differ around the refcount check |
| `rel/rel_13b630.cpp` | `fn_1_13B630` | 188 | 77.6 | same six-entry cap, +8 key scan and +0x3C push; mwcc folds the loop differently (4 bytes shorter) |
| `rel/rel_13ad88.cpp` | `fn_1_13AD88` | 188 | 98.0 | same three plane distances and min/max slab tests; twelve words of FMA and compare scheduling differ |
| `rel/rel_236f64.cpp` | `fn_1_236F64` | 216 | 59.8 | same size-class free-list push (+0x18 pool, +0x27C counters) and large-block callback branch; mwcc is 0xC longer |
| `rel/rel_4dac.cpp` | `fn_1_4DAC` | 220 | 84.3 | same child release, global manager release and optional free; mwcc is 8 bytes shorter |
| `rel/rel_effc.cpp` | `fn_1_EFFC` | 192 | 98.5 | same pending flush, queue pop, dispatch and listener notify; four bytes of call setup differ |
| `rel/rel_e079c.cpp` | `fn_1_E079C` | 60 | 77.7 | base ctor: same three vtable stores and field clears; mwcc schedules the 35C8/125B0 address materialisation differently (retail hoists both `lis` before the second store, GC/2.7 stores each before loading the next), fn_1_E07D8 and fn_1_E0878 match |
| `rel/rel_ca77c.cpp` | `fn_1_CA7C4` | 120 | 89.7 | crate spawn guard: same float threshold, three counter checks and fn_1_57B2C(arg, 1) + flag store; retail loads the threshold before the prologue store and keeps `ble`+`b` for the last check where GC/2.7 inverts it, fn_1_CA77C matches |
| `rel/rel_e19c8.cpp` | `fn_1_E19C8` | 184 | 75.4 | emitter update: same base call, two stream submits, transform build and fn_1_1031B8 event with the +0x10 position and rodata floats; frame and register allocation differ |
| `rel/rel_e19c8.cpp` | `fn_1_E1A80` | 116 | 25.6 | copies the four input floats to the output with frsp rounding (the double negation of the fourth is a no-op); retail also writes a dead 4x4 matrix to its stack frame, mwcc drops it |
| `rel/rel_e19c8.cpp` | `fn_1_E1AF4` | 72 | 79.2 | stream mode (5, 0), update and +0x1C byte read; same calls, mwcc reloads the stream pointer differently |
| `rel/rel_bc308.cpp` | `fn_1_BC308` | 116 | 96.6 | hazard stream ctor: same base call (a, b, 0, 0x27), vtable, +0x3C stream and +0x40 = -1; one extra zero materialisation |
| `rel/rel_bc308.cpp` | `fn_1_BC37C` | 260 | 61.3 | stream update: same vector submits, mode and the two-event create/fn_1_1032D0 restart paths; register allocation differs throughout |
| `rel/rel_bc308.cpp` | `fn_1_BC480` | 188 | 99.5 | destroying destructor: same vtable restore, stream release, event stop condition and slot-0x2C virtual tail call; one register choice differs |
| `rel/rel_bc56c.cpp` | `fn_1_BC56C` | 140 | 68.9 | power-up stream ctor: same base call (a, b, 5, 0x28), vtable, fn_1_1061B0 member init and fn_1_68E30 stream; register allocation differs |
| `rel/rel_bc56c.cpp` | `fn_1_BC5F8` | 244 | 75.1 | stream update: same vector submits, mode from object+0x70, fn_1_106270 event and +0x5C == 2 event; schedule differs |
| `rel/rel_bc56c.cpp` | `fn_1_BC6EC` | 196 | 99.5 | destroying destructor: same vtable restore, stream release, +0x5C != 1 event, member reset and slot-0x2C tail virtual call; one register choice differs |
| `rel/rel_c28d8.cpp` | `fn_1_C28D8` | 288 | 69.6 | power-up ctor: same fn_1_169C94(self, a, c, &v, f1, f2), fn_1_AE7C0, double vtable pair, float copies from b and fn_1_DABF4(this) creation; schedule differs |
| `rel/rel_c28d8.cpp` | `fn_1_C29F8` | 272 | 65.5 | second ctor: same shape with the d argument to fn_1_169C94 and fn_1_DAE4C(this, c) creation; register allocation differs |
| `rel/rel_c28d8.cpp` | `fn_1_C2B08` | 176 | 77.7 | destroying destructor: same vtable restores, +0x3C release, fn_1_AE80C/fn_1_169CFC cleanup and delete; schedule differs |
| `rel/rel_e1608.cpp` | `fn_1_E1608` | 356 | 75.4 | emitter update: same base call, two position/transform submits, radius select from the engine global, stream creation and lbl_1_data_12700 event; schedule differs |
| `rel/rel_e1608.cpp` | `fn_1_E176C` | 116 | 25.6 | four-float rounding copy, same as fn_1_E1A80; retail's dead 4x4 stack writes are dropped by mwcc |
| `rel/rel_e1608.cpp` | `fn_1_E17E0` | 136 | 67.9 | stream mode (2, 0), +0x114 write, update and live/flag query; same calls, register allocation differs |
| `rel/rel_e1328.cpp` | `fn_1_E1328` | 332 | 77.6 | emitter update: same base call, position submit, radius select from the engine global, stream creation and event; schedule differs |
| `rel/rel_e1328.cpp` | `fn_1_E1474` | 136 | 67.9 | stream mode (2, 0), +0x114 write, update and live/flag query; same calls, register allocation differs |
| `rel/rel_bd94c.cpp` | `fn_1_BD9A0` | 388 | 72.3 | race event stream update: same event restart, three-name stream create by object bytes, one-shot event and vector submits; register allocation differs |
| `rel/rel_bd94c.cpp` | `fn_1_BDB24` | 264 | 99.6 | destroying destructor: same vtable restore, releases, flag-gated event and slot-0x2C tail call; one word differs |
| `ig/igA_800A70D8.cpp` | `fn_800A70F4` | 160 | 29.5 | 4x4 row scale: same per-row products; retail unrolls, the equivalent loop keeps the multiply order |
| `ig/igA_800A70D8.cpp` | `fn_800A7194` | 160 | 36.9 | 4x4 scale of all four rows: same products, loop instead of retail's unrolled 12/16 stores |
| `ig/igA_800A70D8.cpp` | `fn_800A730C` | 324 | 54.5 | axis-angle rotation: same sin/cos, 1-cos products and 9 stores (identity path stores the same 9 entries); retail interleaves the products |
| `ig/igA_800A70D8.cpp` | `fn_800A7450` | 448 | 90.5 | Euler rotation: same three sin/cos branches and the same 9 entries; branch-local temporaries scheduled differently |
| `ig/igA_800A70D8.cpp` | `fn_800A7610` | 60 | 0.0 | builds the matrix on the stack through fn_800A7234 then fn_800A68D8(arg0, &m); mwcc inlines fn_800A7234 where retail calls it |
| `ig/igA_800A70D8.cpp` | `fn_800A764C` | 64 | 0.0 | same as fn_800A7610 with fn_800A67F4(arg0, arg0, &m); mwcc inlines fn_800A7234 where retail calls it |
| `ig/igA_800A70D8.cpp` | `fn_800A76F8` | 372 | 74.2 | quaternion to 3x3: same length from frsqrte + three Newton steps and the same 9 entries; a few products contracted in another order |
| `ig/igA_800A70D8.cpp` | `fn_800A786C` | 176 | 39.6 | projection from six bounds: same 1/(max-min) scales and -2/(far-near); mwcc rewrites 2*a as a+a and schedules differently |
| `ig/igA_800A70D8.cpp` | `fn_800A791C` | 228 | 56.0 | projection with the near-plane scale: same products, division order, -1 entry and -2*near*far term; schedule differs |
| `ig/igA_800A70D8.cpp` | `fn_800A7A00` | 356 | 33.6 | off-axis perspective: the same tan/atan calls with arguments traced in the asm and the fn_800A791C call; mwcc orders the branch temporaries differently |
| `ig/igA_800A7B64.cpp` | `fn_800A7B64` | 952 | 6.5 | basis matrix from p-q and s: same normalize (frsqrte + three Newton steps), two fn_800AD72C crosses and the same stores plus translation row; the shared basis helper stays one out-of-line function instead of retail's inlined copies |
| `ig/igA_800A7B64.cpp` | `fn_800A7F1C` | 952 | 7.0 | same as fn_800A7B64 with -q as the first vector and the translation from arg1; helper not inlined |
| `ig/igA_800B0918.cpp` | `fn_800B0918` | 444 | 80.41 | ref-counted container copy: same count/resize, per-element `fn_80055FB0` and the addRef-before-release element assignment; register allocation differs (the unit's two hash lookups are 100.0) |
| `ig/igA_800B33D4.cpp` | `fn_800B33D4` | 296 | 83.55 | id-pool allocate: same entries growth, 4-id free-list refill and `fn_800DF1D8` pop; register allocation differs |
| `ig/igA_800B33D4.cpp` | `fn_800B34FC` | 444 | 89.18 | id-pool free: same membership scan, per-element vtable 0xE4 call with the ref releases, entry release and free-list push; register allocation differs |
| `ig/igA_800B0158.cpp` | `fn_800B0158` | 1388 | 76.04 | callback-table growth: same manager check, per-table resize and 8 single-slot plus 3 squared-range callback fills; register allocation and loop rotation differ |
| `ig/igA_800B3740.cpp` | `fn_800B3740` | 488 | 79.48 | pool-entry walk: same membership test, 0x1C-byte element copy, vtable 0xE0 call, +0x30 check, flag store, `fn_800B461C` submission and accumulator update; register allocation differs |
| `ig/igA_800A8D18.cpp` | `fn_800A8D18` | 132 | 68.12 | 3x3 rotate: same three dot products per vector; fmadd order and register allocation differ |
| `ig/igA_800A8D18.cpp` | `fn_800A8D9C` | 308 | 44.88 | point transform with w divide: same full-matrix products, 1.0 compare, epsilon clamp and reciprocal scale; fmadd chain order differs |
| `ig/igA_800A8D18.cpp` | `fn_800A8ED0` | 208 | 74.04 | frustum extraction: same near/far factors from m[10]/m[14], zero guards and left/right, bottom/top scales from m[0]; schedule differs |
| `rel/rel_20af8.cpp` | `fn_1_20AF8` | 108 | 84.6 | same four 0x170-stride virtual resets (slot 0x10 with arg 1) and pending-byte clear; the loop index and sub-object base are coloured in the other registers |
| `rel/rel_20cbc.cpp` | `fn_1_20CBC` | 60 | 99.2 | same word store, helper call and two byte stores; one word differs in the argument register |
| `rel/rel_20eb0.cpp` | `fn_1_20EB0` | 60 | 92.3 | same singleton load, +4 vtable base and slot 0x34 call; GC/2.7 materialises the vtable with an extra load |
| `rel/rel_4c3f8.cpp` | `fn_1_4C3F8` | 56 | 91.7 | same global object load and slot 0x5C call; register allocation differs |
| `rel/rel_4c6ec.cpp` | `fn_1_4C6EC` | 120 | 93.0 | same state test, early-out call and block arm; the block base is materialised differently |
| `rel/rel_4cab0.cpp` | `fn_1_4CAB0` | 96 | 95.2 | same vtable call (slot 0x1C on arg0+0x14) and five-argument tail call; GC/2.7 reloads the vtable base |
| `rel/rel_4cb10.cpp` | `fn_1_4CB10` | 120 | 67.5 | same block arm, static parameters, byte flag and word stores; GC/2.7 folds the bss base into the offsets where retail keeps it in a register |
| `rel/rel_4cb88.cpp` | `fn_1_4CB88` | 36 | 93.3 | same two stores from the loader's timestamp; one register differs |
| `rel/rel_6c754.cpp` | `fn_1_6C754` | 136 | 89.3 | same pair loop with clamp and five-argument vtable call (slot 0x14); GC/2.7 folds the pair base into the load offsets |
| `rel/rel_23ad74.cpp` | `fn_1_23AD74` | 32 | 25.0 | same four stores (two zero words, the byte, then the inline-storage pointer); retail schedules the byte load before the zero stores |
| `rel/rel_f31c.cpp` | `fn_1_F31C` | 168 | 94.4 | same resource-id compare, rebind and changed-flag test; register choice and one load schedule differ |
| `rel/rel_f408.cpp` | `fn_1_F408` | 236 | 76.1 | same two manager allocations (0xE0/0xD20), helper creations, cross-links, global register and +0x960 flag; GC/2.7 colours the manager, handles and id differently and is 8 bytes shorter |
| `rel/rel_5028.cpp` | `fn_1_5028` | 80 | 95.0 | same pending-byte test, list release and two clears; one word differs in the address materialisation |
| `rel/rel_13b304.cpp` | `fn_1_13B304` | 132 | 99.7 | same element loop calling the +4 object's +0xC release and the conditional free; one word of loop addressing differs |

### Twin-group equivalents (2026-12-11, n1-tools)

Five exact twin groups that resisted matching (largest first), one unit per
copy: every copy was checked instruction-identical to the reference with the
same symbol equality pattern, and each unit's symbols are substituted from its
own relocations. Generated by `tools/gen_equiv_twins.py` from
`src/rel/equiv_twins/*.tpl`; the templates' struct names are unique to them.
`nm -u` of every unit equals its retail object's undefined set (no invented
symbols), and both retail hashes stay green with the units linked from their
target objects. Copies inside the weapons range REL 0x0B8F44..0x0E3794 are
skipped (16 of the fn_1_2CB00 group: another worker owns that range).

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_14d760.cpp` and 25 more units | `fn_1_14D760`, `fn_1_14DE80`, `fn_1_14E89C`, `fn_1_14F8E4`, `fn_1_150540`, `fn_1_151008`, `fn_1_1512BC`, `fn_1_154B6C`, `fn_1_1559F8`, `fn_1_156F50`, `fn_1_1573C4`, `fn_1_157544`, `fn_1_159BA0`, `fn_1_15AA2C`, `fn_1_15BF84`, `fn_1_15C244`, `fn_1_15C980`, `fn_1_15CAC0`, `fn_1_15D3CC`, `fn_1_15D54C`, `fn_1_160A60`, `fn_1_161838`, `fn_1_162784`, `fn_1_162CFC`, `fn_1_163374`, `fn_1_1634F4` | 320 each | 84.0 | chain builder through an allocator vtable (+0x1C): three allocations, six vtable stores, back pointers and the argument+8 copy traced store by store; mwcc colours and schedules the chain differently |
| `rel/equiv_2cb00.cpp` and 6 more units | `fn_1_2CB00`, `fn_1_55648`, `fn_1_5AEF0`, `fn_1_61AB4`, `fn_1_9E8EC`, `fn_1_B6E10`, `fn_1_B7524` (7 of 23 copies; the rest are in the weapons range) | 172 each | 59.6 | matrix build on a 0x60-byte alloca frame (two 4x4 blocks and a vector); only out[0..3] are observable, the dead frame stores are kept through a volatile buffer and the uninitialised 0x1C read is reproduced; mwcc does not reproduce the stwux prologue |
| `rel/equiv_2407d4.cpp` and 22 more units | `fn_1_2407D4`, `fn_1_2414DC`, `fn_1_242708`, `fn_1_243ABC`, `fn_1_243EC8`, `fn_1_2466B4`, `fn_1_246C5C`, `fn_1_247168`, `fn_1_247F7C`, `fn_1_248E4C`, `fn_1_249468`, `fn_1_249FC4`, `fn_1_24ACD4`, `fn_1_24B930`, `fn_1_24C198`, `fn_1_24D234`, `fn_1_24DF38`, `fn_1_250790`, `fn_1_250A84`, `fn_1_251014`, `fn_1_251BAC`, `fn_1_2523C8`, `fn_1_254A54` | 128 each | 61.2 | static initializer: three float limits, three vtable words at +0x18 and __register_global_object(+0x18, dtor, +0xC); .ctors word emitted with __declspec(section ".ctors") as in rel_19858c.cpp, .bss left to the auto bss object; store scheduling differs |
| `rel/equiv_1888b0.cpp` and 11 more units | `fn_1_1888B0`, `fn_1_1899DC`, `fn_1_18D31C`, `fn_1_18DFA4`, `fn_1_18E918`, `fn_1_190008`, `fn_1_190E2C`, `fn_1_191A6C`, `fn_1_192778`, `fn_1_193490`, `fn_1_1944F4`, `fn_1_195510` | 284 each | 88.1 | create-then-destroy factory returning the field at o + (*(void**)global)->0x390: same constructor call, vtable stores, refcount and string releases and delete; register allocation differs |
| `rel/equiv_20e1d0.cpp` and 8 more units | `fn_1_20E1D0`, `fn_1_20E288`, `fn_1_21F574`, `fn_1_21F62C`, `fn_1_225690`, `fn_1_226194`, `fn_1_227098`, `fn_1_227570`, `fn_1_22879C` | 184 each | 76.8 | global-init guard (state bit 2 at +0x24), callback with the global and a function address, then refcount release; same calls and arguments, register allocation differs |
| `rel/equiv_14edc0.cpp` and 3 more units | `fn_1_14EDC0`, `fn_1_156164`, `fn_1_15B198`, `fn_1_1611CC` | 1276 each | 49.8 | state dispatch 1/4/5 plus a default that tests one flag through a call and returns 0x20: case 1 checks a byte at +0x17 and a vtable +0x60 call on the +0x1C object, every case allocates two 0x10-byte and one 0x18-byte node through the allocator vtable +0x1C and rewrites the node vtable three times (base, middle, leaf) before installing it at self->8->0x10; every store and call argument traced, mwcc colours and schedules the chain differently |
| `rel/equiv_2632ec.cpp` and 2 more units | `fn_1_2632EC`, `fn_1_2890C4`, `fn_1_2A18FC` | 972 each | 8.4 | vector insert(pos, n, value) on 8-byte elements: length_error string path, capacity doubling with the 0x1FFFFFFF cap, reallocation through the allocator and release of the old block, tail move, backward shift and fill with the self-reference adjustment; the source is a generic C loop, so mwcc does not reproduce retail's unrolled copies |
| `rel/equiv_14dfc0.cpp` and 1 more unit | `fn_1_14DFC0`, `fn_1_15CC00` | 1360 each | 16.3 | state dispatch 1/4/5: case 1 tests +0x17 and vtable +0x60, calls vtable +0x80 into +0x34, case 5 writes 6 to +0x4C, default returns 0x18/0x17 from +0x14 and +0x68; each case builds the three-node chain through allocator vtable +0x1C; register allocation and scheduling differ |
| `rel/equiv_27f9a0.cpp` and 1 more unit | `fn_1_27F9A0`, `fn_1_27FE84` | 1252 each | 58.2 | element-array filter: two fn_1_2F1DAC transforms, plane distance, remove-by-last-copy, projected point written into the inner object's +0x10 (wrapper +0x20) and distance rejection, then push_back through fn_1_274AA0/fn_1_273BD4; mwcc keeps the loop compact where retail unrolls the copies |
| `rel/equiv_1551bc.cpp` and 1 more unit | `fn_1_1551BC`, `fn_1_15A1F0` | 1200 each | 24.8 | same node-builder as the fn_1_14DFC0 family with modes 4/5/7, case 5 writing 2 to +0x4C and every other mode returning 5; three allocations and the vtable rewrite chain per case, register allocation differs |
| `rel/equiv_16c880.cpp` and 1 more unit | `fn_1_16C880`, `fn_1_175124` | 1188 each | 5.5 | bit-stream record writer: 8-bit tag, 16-bit reservation, object halfword, vtable slot 0x14 call, patched length and byte align, with put_bits copying LSB first under retail's 8-bit capacity check; retail inlines an unrolled byte-wise bit copy where the C is a bit loop |
| `rel/equiv_277348.cpp` and 1 more unit | `fn_1_277348`, `fn_1_277A6C` | 1068 each | 9.2 | vector insert(pos, n, value) on 0x18-byte elements, maximum 0x0AAAAAAA: same length_error path, doubling with the 0x05555555 cap, fn_1_236CD0 allocation and fn_1_275A64 release, tail move, backward shift and fill; the C copies whole 24-byte elements where retail copies three 8-byte chunks |
| `rel/equiv_1567f0.cpp` and 1 more unit | `fn_1_1567F0`, `fn_1_15B824` | 1120 each | 38.9 | state dispatch 4/5/6, default returns 0x16 after one flag call; cases build the three-node chain through allocator vtable +0x1C, case 5 writes 8 to +0x4C and reuses one leaf vtable twice; register choice and schedule differ |
| `rel/equiv_14648c.cpp` and 4 more units | `fn_1_14648C`, `fn_1_1469B0`, `fn_1_146DF8`, `fn_1_148768`, `fn_1_14BE48` | 332 each | 63.9 | no dispatch: two 0x10-byte nodes and one 0x18-byte node through allocator vtable +0x1C, the big node pointing at both small ones and installed at self->8->0x10; the second node has one fewer vtable store; register allocation differs |
| `rel/equiv_155088.cpp` and 2 more units | `fn_1_155088`, `fn_1_15A0BC`, `fn_1_162140` | 308 each | 61.0 | two-node dispatch: mode 4 allocates one node with +0xC = 1, mode 5 first writes 5 to +0x4C then the same node with another leaf vtable, every other mode returns 0xD; one vtable store sequence differs in colour |
| `rel/equiv_1a0660.cpp` and 2 more units | `fn_1_1A0660`, `fn_1_1B0D50`, `fn_1_1C8420` | 308 each | 19.7 | append-if-absent on a 0x14-byte element array: null and full checks (signed capacity compare), vtable slot 2 called with (self, item, element) per entry, early reject on a nonzero result, else 0x14-byte copy at the end and count++; mwcc does not reproduce retail's guard-stack stores |
| `ig/igA_800A82D4.cpp` | `fn_800A82D4` | 232 | 0.0 | matrix inverse driver: same fn_800A83BC adjugate call, determinant epsilon test on `__float_min`, `1/det` scale of the adjugate into the output and the two status words; mwcc inlines the determinant into the driver where retail calls it out of line (no `noinline` pragma available) |
| `ig/igA_800A82D4.cpp` | `fn_800A83BC` | 844 | 58.36 | adjugate: the same 16 cofactor expressions over the input's 16 floats; retail spills float products through `stfd`/`lfd` pairs and mwcc schedules the products in a different order |
| `ig/igA_800A82D4.cpp` | `fn_800A8708` | 252 | 86.06 | 4x4 determinant: same fully expanded cofactor expression; two products are scheduled apart |
| `ig/igA_800A82D4.cpp` | `fn_800A8804` | 1300 | 26.96 | Gram-Schmidt with homogeneous divide, three rsqrt Newton chains, cross product and determinant sign fix; same calls/arguments and the same six output stores, scalar sqrt instead of the inlined paired-single rsqrt sequence |
| `ig/igA_800AAAA8.cpp` | `fn_800AAAA8` | 912 | 21.37 | matrix -> quaternion with largest-diagonal selection; same reads, branch structure, sqrt and four output stores in every path, mwcc schedules the products differently and the sqrt sequence is the bit-hack Newton one |
| `ig/igA_800AAAA8.cpp` | `fn_800AAE38` | 352 | 95.80 | Euler -> quaternion (half angles): same six cos/sin calls with the same arguments and the same four products |
| `ig/igA_800AAAA8.cpp` | `fn_800AAF98` | 248 | 90.81 | quaternion -> 4x4 matrix: same 2x products and identity tail; register allocation differs |
| `ig/igA_800AAAA8.cpp` | `fn_800AB090` | 192 | 95.31 | quaternion -> 3x3 matrix: same nine products; one register choice differs |
| `ig/igA_800AAAA8.cpp` | `fn_800AB150` | 272 | 84.93 | axis rotation -> Euler: same identity/axis-rotation calls, asin clamp to [-1,1] and the two atan2 pairs, cos test and zero branch; schedule differs |
| `ig/igA_800AAAA8.cpp` | `fn_800AB260` | 1048 | 48.33 | quaternion slerp: same dot, hemisphere flip and degree-6 polynomial weights (same constants in the same order), polynomial evaluation scheduled differently |
| `ig/igA_800AAAA8.cpp` | `fn_800AB678` | 164 | 76.34 | quaternion nlerp with the hemisphere flip: same dot test and four lerps |
| `ig/igA_800AAAA8.cpp` | `fn_800AB71C` | 292 | 69.21 | quaternion product: same four 0.5-scaled combinations; mwcc reuses the products differently |
| `ig/igA_800AAAA8.cpp` | `fn_800AB840` | 276 | 31.55 | segment start/delta/length with the normalise guard; same stores and 5e-7 test |
| `ig/igA_800AAAA8.cpp` | `fn_800AB954` | 368 | 27.64 | transforms the segment direction through the matrix (two fn_800AD8E4 calls with the same arguments) and renormalises; register allocation differs |
| `ig/igA_800ABFE8.cpp` | `fn_800AC22C` | 304 | 52.30 | sphere radius scaled by the matrix and renormalised through `fn_800AD8E4` (3 args, the matrix traced in r5); same stores, mwcc schedules the squared row lengths differently |
| `ig/igA_800ABFE8.cpp` | `fn_800AC35C` | 148 | 77.38 | sphere vs AABB: same early-outs, per-axis squared excess and radius test; loop kept as the 3-iteration unrolled compare |
| `ig/igA_800ABFE8.cpp` | `fn_800AC3F0` | 96 | 95.63 | sphere vs plane: same centre dot normal, radius add and `<= 0` result; one register differs |
| `ig/igA_800ABFE8.cpp` | `fn_800AC450` | 124 | 82.26 | sphere vs sphere: same radii sum and squared centre distance; the radius sum is squared twice in retail, kept |
| `ig/igA_800ABFE8.cpp` | `fn_800AC4CC` | 332 | 32.61 | segment vs box slab: same normal dot, radius expansion and two clamped distance tests; retail keeps values in different registers |
| `ig/igA_800ABFE8.cpp` | `fn_800AC618` | 84 | 71.19 | sphere guard then `fn_800B0F94(arg1, arg0)` (arguments swapped in the asm) and boolean normalise |
| `ig/igA_800ABFE8.cpp` | `fn_800AC66C` | 260 | 69.38 | sphere vs box: same per-axis max/min squared distances and the `<= r2` / `< sum` results; register allocation differs |
| `ig/igA_800ABFE8.cpp` | `fn_800AC770` | 164 | 81.68 | sphere vs sphere with the exact-touch 2/1 results; same compares |
| `ig/igA_800ABFE8.cpp` | `fn_800AC814` | 240 | 66.83 | box vs box: same two `fn_800B0F38` calls (arg0, point or corner) and `fn_800B1010` fallback, 2/1/0 result |
| `ig/igA_800ABFE8.cpp` | `fn_800AC904` | 116 | 99.79 | point vs sphere: same radius guard and squared-distance test, one word differs |
| `ig/igA_800ABFE8.cpp` | `fn_800AC978` | 308 | 26.62 | segment vs sphere: same midpoint grow path, `fn_800A156C` + `fn_800B1144(..., 8)` path and radius store; the normalise chain is scheduled differently |
| `ig/igA_800ABFE8.cpp` | `fn_800ACAAC` | 472 | 41.37 | sphere merge: same adopt/grow/average branches and radius arithmetic; retail keeps the operands in other registers |
| `ig/igA_800ABFE8.cpp` | `fn_800ACC84` | 124 | 65.90 | sphere vs box: the same two `fn_800B10E8(arg0, ...)` calls (corner point traced); register choice differs |
| `ig/igA_800ABFE8.cpp` | `fn_800ACD00` | 356 | 33.48 | point vs sphere: same adopt-centre path and centre move along the delta; register allocation and schedule differ |
| `ig/igA_800B3A7C.cpp` | `fn_800B3A7C` | 44 | 99.09 | virtual slot 0x10C on the object; one word differs in the vtable load |
| `ig/igA_800B3A7C.cpp` | `fn_800B3AE8` | 152 | 64.29 | unpacks the ARGB word at +0x43C into four 1/255-scaled floats; the unsigned-int-to-float conversions are scheduled differently |
| `ig/igA_800B3A7C.cpp` | `fn_800B3B94` | 20 | 59.0 | two stores to the out word (0, then +0x438); retail keeps the value in r4, mwcc reloads it |
| `ig/igA_800B3A7C.cpp` | `fn_800B3D08` | 616 | 95.45 | primitive dispatch: same per-kind vertex counts, mode words, `fn_800B8DA0`/`fn_800B4F90` arguments and common `fn_800B903C`+`fn_800B45CC` tail; the float bump of the global is scheduled differently |
| `ig/igA_800B3A7C.cpp` | `fn_800B3F70` | 536 | 89.21 | batched primitive draw: same vertex-buffer prepare, `fn_800B8DA0`/`fn_800B4F90` arguments, per-kind mode words and running vertex-count accumulation; the colour bump is scheduled differently |
| `rel/rel_e08c0.cpp` | `fn_1_E08C0` | 320 | 10.3 | emitter update: same offset read, two stream submits and bit read; retail keeps the offset/vector blocks at 0x14/0x2C in a 0x40 frame and rounds each sum with `frsp`, mwcc uses a 0x30 frame and stores the `fadds` result directly |
| `rel/rel_df474.cpp` | `fn_1_DF474` | 348 | 2.4 | list constructor: same fn_1_CFD30 call, vtable pair, field clears and comma split through fn_1_A2378 capped at 4; frame (0x130 fixed vs retail's aligned 0x140 dynamic for the 0x100 buffer) and callee-saved registers differ, loop test signed vs unsigned |
| `rel/rel_ca638.cpp` | `fn_1_CA638` | 324 | 2.5 | spin update: same counter scale, cos/sin half angle, axis block through fn_1_5AF9C and fn_1_C3B54; size within 4 bytes, register allocation and scheduling differ |
| `rel/rel_d4fa8.cpp` | `fn_1_D4FA8`, `fn_1_D50C4` | 504 | 7.6 | target update and manager dispatch: same state tests, distance threshold and vtable slots 0x2C/0x30/0x34/0x40; the distance sum contracts into `fmadds` where retail multiplies and adds (fp contract on), register allocation differs |
| `rel/rel_d29e4.cpp` | `fn_1_D29E4`, `fn_1_D2A34` | 652 | 14.4 | projectile spawn: same pool allocation through vtable 0x1C, vtable chain stores, position/block/byte fields, radius select and registration; the rotation (cos scalar + sin-scaled axis at +0x10) is passed as one struct like retail (0x7C shorter in other spots), register allocation differs |
| `rel/rel_cb574.cpp` | `fn_1_CB574` | 644 | 2.7 | state serialisation: same position-minus-offset submit, 2-float orientation, two 8-bit fields, bit-writer flags and 3-bit field; size within 4 bytes, scheduling and register allocation differ |
| `rel/rel_e0b28.cpp` | `fn_1_E0B28` | 628 | 7.2 | emitter event submit: same base update, two bit reads, position event, scale select and fn_1_6C* stream finalise; mwcc drops retail's unreachable 0x228/0x22C block (0x4C shorter), register allocation differs |
| `rel/rel_ba650.cpp` | `fn_1_BA650`, `fn_1_BA7A0` | 508 | 0.8 | missile item ctor/dtor: same base ctor arguments, vtable pair, effect/linked object creation at +0x74/+0x70, transform copy and fn_1_2D77C submit; size within 8 bytes, scheduling and register allocation differ throughout |
| `rel/rel_bb5f4.cpp` | `fn_1_BB5F4` | 688 | 5.4 | state deserialisation: same 16-bit MSB-first field, sign bit negation and two flag bits after the fn_1_B71A8 base read; the generic bit-read loop replaces retail's unrolled template reader (0xF4 shorter), fn_1_BB878 matches |
| `rel/rel_c5fd0.cpp` | `fn_1_C5FD0`, `fn_1_C6120` | 752 | 4.8 | two-bit write, spin update and hit flag: same base write, two bits of the byte-swapped +0x70 with index +2, same spin cos/sin shape and +0x38 bit-1 switch; the rotation (cos scalar + sin-scaled axis at +0x10) is passed as one struct like retail, the generic bit writer makes it 0xF8 shorter, register allocation differs |
| `rel/rel_c644c.cpp` | `fn_1_C644C` | 344 | n/a | two-bit byte-swapped read into +0x40; the generic bit reader is shorter than retail's unrolled one |
| `rel/rel_c65e4.cpp` | `fn_1_C65E4` | 308 | n/a | orientation spin through fn_1_5AF9C with the full rotation (cos scalar, axis * sin vector); register allocation differs |
| `rel/rel_bb5f4.cpp` | (follow-up) | | | bit order fixed: the 16-bit field is assembled LSB first and then byte-swapped, like retail; the first version assembled MSB first |
| `rel/rel_d3228.cpp` | `fn_1_D3228`, `fn_1_D3350`, `fn_1_D3464` | 732 | 12.1 | projectile collision dispatch: same state switch (5 distance test, 3/4/0xE), manager dispatch with vtable slots 0x2C/0x30/0x34 and the fn_1_7C30C lookup, and the +0xD0 bit write after the fn_1_D0128 base; distance sum contracts into `fmadds`, 0x24 shorter overall |
| `rel/rel_169c94.cpp` | `fn_1_169C94` | 104 | 73.1 | same stores, three-float copy and id counter; mwcc reloads each float instead of holding them in f4/f3/f0 (load order and register choice differ) |
| `rel/rel_3ba24.cpp` | `fn_1_3BA24` | 164 | 95.1 | same vtable slot 0x2C call, subsystem resets and conditional free; mwcc loads the vtable base into r5 then r12 where retail reuses r12 |
| `rel/rel_938c.cpp` | `fn_1_938C` | 220 | 9.1 | same 0x80-slot loop (count re-read each pass, callback, three clears) and the same counter resets; only the register allocation differs |
| `rel/rel_3ae2c.cpp` | `fn_1_3AE2C` | 264 | 48.5 | same 23 calls and 7 handler registrations with the same descriptors; mwcc rematerialises the descriptor base per call instead of keeping it in r31 (48 bytes longer) |
| `rel/rel_2374e8.cpp` | `fn_1_2374E8` | 92 | 21.7 | same two vtable stores, fields and the 0x200/3/flag allocation; mwcc schedules the address materialisation and the call arguments differently |
| `rel/rel_2374e8.cpp` | `fn_1_237544` | 176 | 50.0 | same vtable store, +0x10 release, guarded slot 8 call, base store and free; register allocation differs |
| `rel/rel_37e24.cpp` | `fn_1_37F04` | 108 | 29.6 | same 0.001-scaled int conversion and fn_1_231134 call; mwcc materialises the two address bases in registers where retail folds the offsets into the loads |
| `rel/rel_3b64c.cpp` | `fn_1_3B64C` | 124 | 62.4 | five destructor-chain registrations; retail holds the data-table base in r31 across the calls, GC/2.7 rematerialises `lis`/`addi` at each use (known base-hoist class) |
| `rel/rel_417cc.cpp` | `fn_1_417CC` | 236 | 94.2 | twelve registrations at a 0x10 stride; same r31 base hoist, everything else identical |
| `rel/rel_1061b0.cpp` | `fn_1_1061B0` | 76 | 65.7 | retail folds the shared rodata float into `lfs @l(r5)`, GC/2.7 materialises its address with an extra `addi` (0x50 vs 0x4C); using a literal would add a `.rodata` object this carve does not own |
| `rel/rel_1d024c.cpp` | `fn_1_1D024C` | 108 | 87.7 | four registrations; same r31 base hoist |
| `rel/rel_1d2b78.cpp` | `fn_1_1D2B78` | 108 | 87.7 | four registrations at a 0xC stride; same r31 base hoist |
| `rel/rel_4e2e4.cpp` | `fn_1_4E2E4` | 108 | 95.3 | intrusive list splice: same loads/stores and order; register allocation of the relink block differs (same size) |
| `rel/rel_255ea8.cpp` | `fn_1_255EA8` | 156 | 67.2 | endian fix-up switch: same kind test and two callees; retail swaps through the float load/store pair, this swaps the bytes directly (0x84 vs 0x9C) |
| `rel/rel_28a5c8.cpp` | `fn_1_28A5C8` | 180 | 56.7 | array teardown: same descending 0x10-stride loop, element release calls and count reset; the inlined destructor's repeated null guards are folded away (0x80 vs 0xB4) |
| `rel/rel_d7de8.cpp` | `fn_1_D7DE8` | 148 | 99.7 | destructor: only the virtual-slot target register differs (retail loads `*(void**)obj` into r12, GC/2.7 into r5 then moves) |
| `rel/rel_d53d8.cpp` | `fn_1_D53D8` | 148 | 99.7 | same destructor shape, same two-word register difference |
| `rel/rel_9ece4.cpp` | `fn_1_9ECE4` | 172 | 84.9 | destructor: virtual release, +4 handle refcount and optional free all reproduced; retail's 8-iteration delay loop and register choice differ (0xBC vs 0xAC) |
| `rel/rel_169420.cpp` | `fn_1_169420` | 216 | 99.4 | three handle teardowns: only the virtual-slot target register differs (retail chains `*(void**)obj` into r12, GC/2.7 uses r5) |
| `rel/rel_69170.cpp` | `fn_1_69170` | 192 | 98.9 | 0x54-stride slot sweep with refcounted release: same tests, calls and clears; the refcount test reads the word back like retail but register allocation around the release differs |
| `rel/rel_20af8.cpp` | `fn_1_20AF8` | 108 | 84.6 | same four 0x170-stride virtual resets (slot 0x10 with arg 1) and pending-byte clear; the loop index and sub-object base are coloured in the other registers |
| `rel/rel_20cbc.cpp` | `fn_1_20CBC` | 60 | 99.2 | same word store, helper call and two byte stores; one word differs in the argument register |
| `rel/rel_20eb0.cpp` | `fn_1_20EB0` | 60 | 92.3 | same singleton load, +4 vtable base and slot 0x34 call; GC/2.7 materialises the vtable with an extra load |
| `rel/rel_4c3f8.cpp` | `fn_1_4C3F8` | 56 | 91.7 | same global object load and slot 0x5C call; register allocation differs |
| `rel/rel_4c6ec.cpp` | `fn_1_4C6EC` | 120 | 93.0 | same state test, early-out call and block arm; the block base is materialised differently |
| `rel/rel_4cab0.cpp` | `fn_1_4CAB0` | 96 | 95.2 | same vtable call (slot 0x1C on arg0+0x14) and five-argument tail call; GC/2.7 reloads the vtable base |
| `rel/rel_4cb10.cpp` | `fn_1_4CB10` | 120 | 67.5 | same block arm, static parameters, byte flag and word stores; GC/2.7 folds the bss base into the offsets where retail keeps it in a register |
| `rel/rel_4cb88.cpp` | `fn_1_4CB88` | 36 | 93.3 | same two stores from the loader's timestamp; one register differs |
| `rel/rel_6c754.cpp` | `fn_1_6C754` | 136 | 89.3 | same pair loop with clamp and five-argument vtable call (slot 0x14); GC/2.7 folds the pair base into the load offsets |
| `rel/rel_23ad74.cpp` | `fn_1_23AD74` | 32 | 25.0 | same four stores (two zero words, the byte, then the inline-storage pointer); retail schedules the byte load before the zero stores |
| `rel/rel_f31c.cpp` | `fn_1_F31C` | 168 | 94.4 | same resource-id compare, rebind and changed-flag test; register choice and one load schedule differ |
| `rel/rel_f408.cpp` | `fn_1_F408` | 236 | 76.1 | same two manager allocations (0xE0/0xD20), helper creations, cross-links, global register and +0x960 flag; GC/2.7 colours the manager, handles and id differently and is 8 bytes shorter |
| `rel/rel_5028.cpp` | `fn_1_5028` | 80 | 95.0 | same pending-byte test, list release and two clears; one word differs in the address materialisation |
| `rel/rel_13b304.cpp` | `fn_1_13B304` | 132 | 99.7 | same element loop calling the +4 object's +0xC release and the conditional free; one word of loop addressing differs |
| `ig/igA_800B4188.cpp` | `fn_800B4188` | 252 | n/m | paired-single weighted skinning accumulation; scalar C with the same per-vertex sums and the same stored xyz |
| `ig/igA_800B4188.cpp` | `fn_800B4284` | 140 | n/m | paired-single 4x4 transform of a vertex list; scalar C |
| `ig/igA_800B4188.cpp` | `fn_800B4310` | 88 | n/m | paired-single 3x4 transform of one vertex; scalar C |
| `ig/igA_800B4188.cpp` | `fn_800B4368` | 140 | n/m | per-element wrapper around `fn_800B4310` |
| `ig/igA_800B4188.cpp` | `fn_800B43F4` | 236 | n/m | three-element wrapper around `fn_800B4310` |
| `ig/igA_800B4188.cpp` | `fn_800B44E0` | 236 | n/m | GX attribute-stream setup, one call per attribute kind in the flags word |
| `ig/igA_800B4188.cpp` | `fn_800B45CC` | 80 | n/m | latches the pending value into the published slot |
| `ig/igA_800B2D50.cpp` | `fn_800B2D50` | 220 | n/m | graphics object teardown: releases two matrix lists and eight cached objects, frees the cache block, base destructors |
| `ig/igA_800B4F88.cpp` | `fn_800B4F88` | 8 | n/m | member accessor, returns self + 0x1C |
| `ig/igA_800B461C.cpp` | `fn_800B461C` | 2412 | 72.9 | GX attribute prepare: same vtable +0x340/+0x58 queries, 8-slot mode cache and round-robin via fn_800B44E0, fn_8018DAE0/GXSetArray attribute enables (pos/norm/colour/texcoord), optional fn_800B4188/fn_800B4284 skinning into the fn_800B9204 buffer with DCFlushRange, colour-word setup via GXSetChanAmbColor/GXSetChanMatColor/GXSetChanCtrl and the +0x554 mask; retail reloads the +0x34 flags word after every ori and keeps the redundant null-check arms and four separate colour temp slots that GC/2.7 folds (564 vs 603 insns, same 48 bl + 6 bctrl sites) |
| `rel/rel_b92e0.cpp` | `fn_1_B92E0` | 360 | 63.7 | missile ctor: same fn_1_B7744 args (0x24/3/8 and the two rodata floats), vtable pair stores, zero block, fn_1_231B68 "Missile" creation with the +0x34/+0x38 floats and fn_1_9C624; the +0x94 inner loads and the +0xB8 offset are the same, floating-point and register schedule differ |
| `rel/rel_b92e0.cpp` | `fn_1_B9448` | 156 | 99.7 | destructor: same vtable pair, slot 0x30 on +0x70, fn_1_230F80 on +0x74, fn_1_B77C4 and the signed-short free; one register differs |
| `rel/rel_b92e0.cpp` | `fn_1_B94E4` | 800 | 76.9 | update: same fn_1_C15BC(+0x88, 4) guard, dot product of the +0x10 matrix row with +0x80..+0x88, 1000.0f/100.0f scales, -1.5f cache and translation adds through aligned vector temporaries; copies of the temporaries and schedule differ |
| `rel/rel_b92e0.cpp` | `fn_1_B9804` | 188 | 70.4 | age update: same +0xB8 range test, 0.001f * +0x74 * (f32)(u32)+0x8 subtraction from +0x90 and clamp to +0x78; conversion and register choice differ |
| `rel/rel_b92e0.cpp` | `fn_1_B98C0` | 636 | 65.5 | effect spawn: same basis fill from the +0x94 inner (+0x40 row, +0x50..+0x5C), cos/sin of pi/2 through fn_1_5AF9C with the rotation aggregate (cos at +0x0, axis*sin at +0x10), 0x38-byte allocation, vtable/kind chain stores and fn_1_E0280 by the +0x44 flag; matrix lanes retail leaves uninitialised are zeroed |
| `rel/rel_b92e0.cpp` | `fn_1_B9B3C` | 172 | 18.3 | basis copy: same m[4..6] to out[0..2] and -m[0] to out[3]; the dead stack stores retail keeps are omitted |
| `rel/rel_b92e0.cpp` | `fn_1_B9BE8` | 740 | 53.6 | effect spawn with target: same early-out on +0x40, basis and rotation aggregate, allocation, fn_1_E0280(e, arg, ...), fn_1_C1530(arg+0x88, 0x14, 0) or slot 0x2C(arg, +0x3C, +0x44) dispatch; uninitialised matrix lanes zeroed, schedule differs |
| `rel/rel_c6ca0.cpp` | `fn_1_C6CA0` | 636 | 52.1 | colour write: same fn_1_C2BC0 base, +0xC limit clamp, 255/limit scale and bit-by-bit 8-bit write (source MSB first) plus the +0x70 flag bit; written as a plain bit loop |
| `rel/rel_c6ca0.cpp` | `fn_1_C6F9C` | 208 | 95.6 | state/release: same state-6 fn_1_7D48C/fn_1_7D838 pair and the +0x100/+0x78/+0xA0/+0x90/+0x94 release gates around fn_1_577C0; compare order differs |
| `rel/rel_c7228.cpp` | `fn_1_C7228` | 552 | 28.9 | intensity read: same fn_1_C2F58 base, 8-bit LSB-first stream read scaled by +0xC/255 into +0x40 and the +0x44 flag bit; read rewritten as a loop |
| `rel/rel_c7228.cpp` | `fn_1_C7450` | 80 | 89.1 | copy: same fn_1_C30B8 pair then +0x74/+0x70 into +0x40/+0x44; one store order differs |
| `rel/rel_c7228.cpp` | `fn_1_C74A0` | 144 | 91.4 | decay: same fn_1_C2F54, ms/1000 subtraction and clamp at 0; register choice differs |
| `rel/rel_c7e58.cpp` | `fn_1_C7E58` | 480 | 28.7 | intensity read without flag: same fn_1_C2F58 base and 8-bit LSB-first read scaled by +0x50/255 into +0x40; read rewritten as a loop |
| `rel/rel_c7e58.cpp` | `fn_1_C8078` | 144 | 91.4 | decay: same fn_1_C2F54, ms/1000 subtraction and clamp at 0; register choice differs |
| `rel/rel_c8f20.cpp` | `fn_1_C8F20` | 160 | 83.4 | flag write: same fn_1_C2BC0 base and one-bit write from +0x70; bit expression differs |
| `rel/rel_c8f20.cpp` | `fn_1_C8FC0` | 360 | 81.9 | event submit: same +0x2EE0 age test, +0x98..+0xD4 block copy into the stack record, +0xAC mask fold over the +0xF0 entries through fn_1_39360 and fn_1_27180 call, then fn_1_C2BB8; structure and schedule differ |
| `rel/rel_c8f20.cpp` | `fn_1_C9128` | 268 | 97.6 | event object: same fn_1_272CC/fn_1_2C618 id test, 0xC-byte allocation, vtable/kind chain and fn_1_1698D0 submit, timestamp/id reset; register choice differs |
| `rel/rel_c9ad0.cpp` | `fn_1_C9AD0` | 668 | 93.1 | item list rescan: same two fn_1_2D79C/fn_1_2B4A0 iterator passes, 0x2C-kind counting with the id compare, mask/kind skip test, second pass clearing +0x70/+0xC, fn_1_57228(id or 1) and +0xC set; matched iterator idiom, register allocation differs |
| `rel/rel_cf99c.cpp` | `fn_1_CF99C` | 56 | 76.9 | ctor: same field stores (arg, lbl_1_data_CC9C, size, kind, 0x10, lbl_1_data_11E24, 0) in order; register choice differs |
| `rel/rel_cf99c.cpp` | `fn_1_CFA64` | 292 | 57.1 | effect update: same world-state 6 debug call, +0x84 ms branch (1.0f when negative) into fn_1_184708 with the two rodata blocks, position/orientation submit through fn_1_6C33C/fn_1_6C3A8/fn_1_6C4C0/fn_1_6C0D8; block layout and schedule differ |
| `rel/rel_cf99c.cpp` | `fn_1_CFB88` | 172 | 18.3 | basis copy: same m[4..6] to out[0..2] and -m[0] to out[3]; the dead stack stores retail keeps are omitted |
| `rel/rel_cf99c.cpp` | `fn_1_CFC34` | 204 | 66.5 | crate event: same +0x1E state-2 test, "game:crate_smash" fn_1_1031B8 call with the +0xC/+0x10/+0x14 floats, fn_1_6C160(2, 0) and +0x114 = 5.0f; variadic promotion and schedule differ |
| `rel/rel_3b64c.cpp` | `fn_1_3B64C` | 124 | 62.4 | five destructor-chain registrations; retail holds the data-table base in r31 across the calls, GC/2.7 rematerialises `lis`/`addi` at each use (known base-hoist class) |
| `rel/rel_417cc.cpp` | `fn_1_417CC` | 236 | 94.2 | twelve registrations at a 0x10 stride; same r31 base hoist, everything else identical |
| `rel/rel_1061b0.cpp` | `fn_1_1061B0` | 76 | 65.7 | retail folds the shared rodata float into `lfs @l(r5)`, GC/2.7 materialises its address with an extra `addi` (0x50 vs 0x4C); using a literal would add a `.rodata` object this carve does not own |
| `rel/rel_1d024c.cpp` | `fn_1_1D024C` | 108 | 87.7 | four registrations; same r31 base hoist |
| `rel/rel_1d2b78.cpp` | `fn_1_1D2B78` | 108 | 87.7 | four registrations at a 0xC stride; same r31 base hoist |
| `rel/rel_4e2e4.cpp` | `fn_1_4E2E4` | 108 | 95.3 | intrusive list splice: same loads/stores and order; register allocation of the relink block differs (same size) |
| `rel/rel_255ea8.cpp` | `fn_1_255EA8` | 156 | 67.2 | endian fix-up switch: same kind test and two callees; retail swaps through the float load/store pair, this swaps the bytes directly (0x84 vs 0x9C) |
| `rel/rel_28a5c8.cpp` | `fn_1_28A5C8` | 180 | 56.7 | array teardown: same descending 0x10-stride loop, element release calls and count reset; the inlined destructor's repeated null guards are folded away (0x80 vs 0xB4) |
| `rel/rel_d7de8.cpp` | `fn_1_D7DE8` | 148 | 99.7 | destructor: only the virtual-slot target register differs (retail loads `*(void**)obj` into r12, GC/2.7 into r5 then moves) |
| `rel/rel_d53d8.cpp` | `fn_1_D53D8` | 148 | 99.7 | same destructor shape, same two-word register difference |
| `rel/rel_9ece4.cpp` | `fn_1_9ECE4` | 172 | 84.9 | destructor: virtual release, +4 handle refcount and optional free all reproduced; retail's 8-iteration delay loop and register choice differ (0xBC vs 0xAC) |
| `rel/rel_169420.cpp` | `fn_1_169420` | 216 | 99.4 | three handle teardowns: only the virtual-slot target register differs (retail chains `*(void**)obj` into r12, GC/2.7 uses r5) |
| `rel/rel_69170.cpp` | `fn_1_69170` | 192 | 98.9 | 0x54-stride slot sweep with refcounted release: same tests, calls and clears; the refcount test reads the word back like retail but register allocation around the release differs |
| `rel/equiv_14fb4c.cpp` and 2 more units | `fn_1_14FB4C`, `fn_1_156C50`, `fn_1_15BC84` | 696 each | 35.0 | event-node factory: state switch 6..12 read from parent->8->0x34 (retail jump table kept as a guard read), one 0x10-byte allocation through allocator vtable +0x1C and three vtable stores; mwcc lays the switch out differently |
| `rel/equiv_250158.cpp` and 1 more unit | `fn_1_250158`, `fn_1_254040` | 968 each | 83.3 | recursive tree teardown: for both child slots kills the grandchildren through itself, then the release pair on self, the child release, the two self finalisers and the free; every call and argument traced, register colouring differs |
| `rel/equiv_16dce0.cpp` and 1 more unit | `fn_1_16DCE0`, `fn_1_17350C` | 832 each | 10.4 | bit-stream reader: two 16-bit MSB-first copies chunked by byte boundary, the repeated-halfword fold, max tracking at +0x84 and the conditional position advance; mwcc does not unroll the two bit loops like retail |
| `rel/equiv_27a2f4.cpp` and 1 more unit | `fn_1_27A2F4`, `fn_1_27A4D8` | 484 each | n/a | three-element ordering on 0x14-byte elements by a cached key: two branchless compares, early out, then whole-element swaps; no symbol references and no fuzzy score in the report |
| `rel/equiv_1a09b0.cpp` and 1 more unit | `fn_1_1A09B0`, `fn_1_1AEF4C` | 284 each | 64.8 | append-if-absent on an 8-byte array: capacity check, per-element vtable +8 call, duplicate reject via a stack-held flag and the two-word append; mwcc keeps the flag in a register |
| `rel/equiv_274680.cpp` and 1 more unit | `fn_1_274680`, `fn_1_288FB0` | 276 each | 34.1 | erase one 8-byte element and shift the tail left (count-1 iterations, mwcc unrolls 8x), count decrement, position returned; mwcc does not unroll |
| `rel/equiv_2590c4.cpp` and 1 more unit | `fn_1_2590C4`, `fn_1_259D40` | 260 each | 81.6 | mode-1 teardown: erase self from the two lists at +0x1C/+0x20 through fn_1_97CE0(list+8, entry), vtable +0xC call, fn_1_2A6B1C(self, 1), both pointers cleared; register allocation and the loop-end computation order differ |
| `rel/equiv_1c3fdc.cpp` and 2 more units | `fn_1_1C3FDC`, `fn_1_1C4098`, `fn_1_1C4218` | 188 each | 85.5 | id registration in the +0x90 table: backwards duplicate scan with last-empty recall, reuse or append under a 0x10000 cap; the 5th call argument is homed at 8(r1) in retail, passed in r7 here |
| `rel/rel_21334.cpp` | `fn_1_21334` | 608 | 72.6 | per-frame input mapping (27 ranges, edge state, mode trigger); same calls and constants, register allocation and float compare sequence differ |
| `rel/rel_20dc4.cpp` | `fn_1_20DC4`, `fn_1_20E00` | 60, 64 | 99.9 | two virtual forwarders into the global input interface; one word differs in each (this adjustment) |
| `rel/rel_20dc4.cpp` | `fn_1_20E40` | 52 | 70.4 | same branches and byte loads; the boolean tail returns a different register shape |
| `rel/rel_2159c.cpp` | `fn_1_2159C`, `fn_1_215AC` | 16, 16 | 68.8 | same indexed loads through a 12-byte element; the address add is scheduled differently |
| `rel/rel_2197c.cpp` | `fn_1_2197C` | 120 | 89.7 | destructor with the two vtable stores and the conditional delete; store order around the sub-object call differs |
| `rel/rel_25984.cpp` | `fn_1_25984` | 92 | 94.8 | budget remainder helper; the branch keeps the values in different registers |
| `rel/rel_16887c.cpp` | `fn_1_16887C` | 292 | 67.5 | list-to-list destructor; same node surgery and virtual call, different register allocation |
| `rel/rel_16887c.cpp` | `fn_1_1689A0` | 152 | 52.9 | list visitor dispatching slot 0x18; same loop and call, different schedule |
| `rel/rel_20f50.cpp` | `fn_1_20F50` | 240 | 98.3 | controller poll: same vtable slots, change flag and repeat store; one register differs |
| `rel/rel_20f50.cpp` | `fn_1_21040` | 588 | 60.8 | 27-entry input snapshot: same slots, constants and clamp order; the unrolled 4-float block is scheduled differently |
| `rel/rel_2513c.cpp` | `fn_1_251A4` | 400 | 88.5 | four-slot refresh: same manager/slot calls, selectors and field clears; register allocation differs |
| `rel/rel_2513c.cpp` | `fn_1_25334` | 272 | 80.8 | state change reset: same predicate, four vtable calls and slot clears; loop shape differs |
| `rel/rel_2513c.cpp` | `fn_1_25444` | 188 | 88.7 | accumulate into slot 0x3C from the global table sum; same clamp, different register use |
| `rel/rel_2513c.cpp` | `fn_1_25500` | 156 | 57.7 | active-state predicate from two global objects; same tests, branch layout differs |
| `ig/igA_8003C9AC.cpp` | `fn_8003C9AC` | 84 | 100.0 | OSGetTime * 8000 / (bus clock derived divisor); every word matches except the helper-call argument setup |
| `ig/igA_8003CA1C.cpp` | `fn_8003CA1C` | 144 | 99.7 | ticks -> seconds via slot 0x54, quotient + remainder/1e9; one word differs |
| `ig/igA_8003CA1C.cpp` | `fn_8003CAAC` | 112 | 83.2 | cached elapsed value or base minus cached plus fresh slot 0x88 read; 64-bit add/sub order differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CB1C` | 144 | 99.7 | ns ticks (slot 0x5C) -> seconds; one word differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CBAC` | 84 | 99.3 | resume timer: re-read clock (slot 0x88) into base; vtable load register differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CC00` | 116 | 98.1 | pause timer: elapsed += now - base; register allocation differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CC74` | 92 | 99.3 | reset elapsed to limit, re-read base when running; vtable load register differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CCEC` | 88 | 99.5 | restart: running, elapsed = limit, base = clock; vtable load register differs |
| `ig/igA_8003CB1C.cpp` | `fn_8003CD44` | 84 | 90.2 | set slot 0x78 from seconds * 1e9; call setup order differs (retail loads vtable into r12 first) |
| `rel/rel_13b304.cpp` | `fn_1_13B388` | 224 | 78.7 | singleton allocation, field init and two device meta registrations; same slots and stores, different register use |
| `rel/rel_13b304.cpp` | `fn_1_13B468` | 264 | 79.5 | device state machine: same state classes, vtable slots 0x90/0x94 and restart-after-change loop; schedule differs |
| `rel/rel_13b304.cpp` | `fn_1_13B570` | 68 | 62.1 | appends a (handler, argument) pair to the two six-entry tables; same stores and bound check, different addressing |
| `rel/rel_21670.cpp` | `fn_1_21670` | 184 | 73.4 | maximum over one 20-byte group of the table at +0x158, with retail's duplicate call on the non-maximum path; register use differs |

### Twin-group equivalents (2026-12-11, n1-tools)

Five exact twin groups that resisted matching (largest first), one unit per
copy: every copy was checked instruction-identical to the reference with the
same symbol equality pattern, and each unit's symbols are substituted from its
own relocations. Generated by `tools/gen_equiv_twins.py` from
`src/rel/equiv_twins/*.tpl`; the templates' struct names are unique to them.
`nm -u` of every unit equals its retail object's undefined set (no invented
symbols), and both retail hashes stay green with the units linked from their
target objects. Copies inside the weapons range REL 0x0B8F44..0x0E3794 are
skipped (16 of the fn_1_2CB00 group: another worker owns that range).

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_14d760.cpp` and 25 more units | `fn_1_14D760`, `fn_1_14DE80`, `fn_1_14E89C`, `fn_1_14F8E4`, `fn_1_150540`, `fn_1_151008`, `fn_1_1512BC`, `fn_1_154B6C`, `fn_1_1559F8`, `fn_1_156F50`, `fn_1_1573C4`, `fn_1_157544`, `fn_1_159BA0`, `fn_1_15AA2C`, `fn_1_15BF84`, `fn_1_15C244`, `fn_1_15C980`, `fn_1_15CAC0`, `fn_1_15D3CC`, `fn_1_15D54C`, `fn_1_160A60`, `fn_1_161838`, `fn_1_162784`, `fn_1_162CFC`, `fn_1_163374`, `fn_1_1634F4` | 320 each | 84.0 | chain builder through an allocator vtable (+0x1C): three allocations, six vtable stores, back pointers and the argument+8 copy traced store by store; mwcc colours and schedules the chain differently |
| `rel/equiv_2cb00.cpp` and 6 more units | `fn_1_2CB00`, `fn_1_55648`, `fn_1_5AEF0`, `fn_1_61AB4`, `fn_1_9E8EC`, `fn_1_B6E10`, `fn_1_B7524` (7 of 23 copies; the rest are in the weapons range) | 172 each | 59.6 | matrix build on a 0x60-byte alloca frame (two 4x4 blocks and a vector); only out[0..3] are observable, the dead frame stores are kept through a volatile buffer and the uninitialised 0x1C read is reproduced; mwcc does not reproduce the stwux prologue |
| `rel/equiv_2407d4.cpp` and 22 more units | `fn_1_2407D4`, `fn_1_2414DC`, `fn_1_242708`, `fn_1_243ABC`, `fn_1_243EC8`, `fn_1_2466B4`, `fn_1_246C5C`, `fn_1_247168`, `fn_1_247F7C`, `fn_1_248E4C`, `fn_1_249468`, `fn_1_249FC4`, `fn_1_24ACD4`, `fn_1_24B930`, `fn_1_24C198`, `fn_1_24D234`, `fn_1_24DF38`, `fn_1_250790`, `fn_1_250A84`, `fn_1_251014`, `fn_1_251BAC`, `fn_1_2523C8`, `fn_1_254A54` | 128 each | 61.2 | static initializer: three float limits, three vtable words at +0x18 and __register_global_object(+0x18, dtor, +0xC); .ctors word emitted with __declspec(section ".ctors") as in rel_19858c.cpp, .bss left to the auto bss object; store scheduling differs |
| `rel/equiv_1888b0.cpp` and 11 more units | `fn_1_1888B0`, `fn_1_1899DC`, `fn_1_18D31C`, `fn_1_18DFA4`, `fn_1_18E918`, `fn_1_190008`, `fn_1_190E2C`, `fn_1_191A6C`, `fn_1_192778`, `fn_1_193490`, `fn_1_1944F4`, `fn_1_195510` | 284 each | 88.1 | create-then-destroy factory returning the field at o + (*(void**)global)->0x390: same constructor call, vtable stores, refcount and string releases and delete; register allocation differs |
| `rel/equiv_20e1d0.cpp` and 8 more units | `fn_1_20E1D0`, `fn_1_20E288`, `fn_1_21F574`, `fn_1_21F62C`, `fn_1_225690`, `fn_1_226194`, `fn_1_227098`, `fn_1_227570`, `fn_1_22879C` | 184 each | 76.8 | global-init guard (state bit 2 at +0x24), callback with the global and a function address, then refcount release; same calls and arguments, register allocation differs |
| `rel/rel_bdc5c.cpp` | `fn_1_BDC5C`, `fn_1_BDDE4`, `fn_1_BDE80` | 1076 | 2.7 | bowling bomb ctor/dtor/update: same base init, vtable pair, model creation into +0x74, trail into +0x70 from the +0x78->+0x2C->+0x00->+0x94 transform, target distance/dot clear and +0xA0 integration; mwcc inlines and colours differently (0x35C vs 0x434) |
| `rel/rel_e1ef4.cpp` | `fn_1_E1EF4` | 1508 | 2.7 | item event bit-stream reader: 4+4+32 bits, flag plus optional 32, counter (+4->+0xC) minus field, fn_1_258D0/fn_1_25B00, then fn_1_AAED4 or fn_1_AABDC with (id-1, field2, value, optional); the inlined LSB-first bit reader is reproduced byte for byte, mwcc schedules the copies differently (0x610 vs 0x5E4) |
| `rel/rel_c16ec.cpp` | `fn_1_C16EC` | 1976 | 90.4 | item state dispatcher: two flag words at +8/+0xC, timer bank +0x10..+0x60 aged by the counter, mode from owner->+0x78->+0x3E0 (9/13 special clears, the 0x200 blocks through fn_1_AEDB0 and fn_1_7C30C/fn_1_AECE4/fn_1_AED24); mwcc drops the duplicated flag tests retail emits |
| `rel/rel_e024c.cpp` | `fn_1_E024C`, `fn_1_E0280` | 1304 | 2.7 | proximity scan: range init fn_1_2D79C/mask filter over the lbl_1_bss_967C list, per-object id/flag filter (o != a2, fn_1_C15BC bit 0x13), distance from self+0xC..+0x14 to obj+0x10..+0x18, normalise and vtable 0x1C under the radius, then the same with mask 0x10, radius + 1580C and vtable 0x20; the normalised-vector stores retail leaves on the frame are dead (no stack address reaches a call), so mwcc emits 0x290 vs 0x518 |
| `rel/rel_dbf0c.cpp` | `fn_1_DBF0C`, `fn_1_DBF68`, `fn_1_DC158`, `fn_1_DC204`, `fn_1_DC264`, `fn_1_DC39C` | 1296 | 2.7 | missile item spawn: ready test (fn_1_CFF2C or vtable 0x30), mode-6 re-arm of lbl_1_bss_1E6F0 or the a2 notify (vtable 0x2C with +0xD0) plus the 0x34-byte trail item (vtable chain 1D70/1E1B0/12588/12220, position self+0x10..0x18, +0x1C from +0xD0, +0x20 block from fn_1_DC158 over self+0x60), fn_1_E0280 neighbour scan with world +0xC4 and registration; the vtable slots carry different signatures per class (variadic), mwcc keeps createItem and fn_1_DC158 out of line (0x8CC vs 0x510) |
| `rel/rel_c5294.cpp` | `fn_1_C5294`, `fn_1_C5488`, `fn_1_C5648`, `fn_1_C5658` | 1384 | 2.7 | item state and bit-stream side: list walk (mask 8) testing entries with +0x40 target and +0x3C state 3/4 through fn_1_13ACB4 on the position, id-vs-+0xDC guard and vtable 0x28; 3 bits of the byte-swapped +0x70 plus one bit of +0x74; +0x74 setter; mode-6 re-arm (7/8/9 for id 1/2/5) or fn_1_56EEC/fn_1_56F18 registration with the bss flags; mwcc chunks the bit writer differently (0x490 vs 0x568) |
| `rel/rel_be0d0.cpp` | `fn_1_BE0D0`, `fn_1_BE378`, `fn_1_BE424` | 1688 | 2.7 | projectile trail spawn: +0x94 latch, rotation from owner transform (m40 + m50..m5C) with cos/sin of 152E8, 0x34-byte item (vtables 1D70/1E1B0/12588/114B4, u16 9, +0x1C from self+0x40, +0x20 block from fn_1_BE378 = {+0x10,+0x14,+0x18,-+0x0}), neighbour scan with world +0xC4/+0xC8 and registration; the per-target variant marks the transform, filters +0x88 bit 0x13, records +0xB8 via fn_1_55988 and ends in fn_1_C1530 or other's vtable 0x2C; mwcc keeps the helpers out of line (0x4A8 vs 0x698) |
| `rel/rel_d4604.cpp` | `fn_1_D4604`, `fn_1_D48DC`, `fn_1_D495C` | 1616 | 2.7 | homing pull and stream state: list walk (mask 4) matching +0xB2 against entry->+0x8->+0x8, normalised pull toward +0x58..+0x60 scaled by arg/156C4 * world+0x240; peer copy of +0xD1 into +0x90 with +0xE0 block and +0xF4->+0xA, +0xD0 into +0xB0; two stream bits then fn_1_28A70 block, 16 bits and a sign bit into +0xB2; mwcc emits the bit reads differently (0x4BC vs 0x650) |
| `rel/rel_bb928.cpp` | `fn_1_BB928`, `fn_1_BBA58`, `fn_1_BBAF4`, `fn_1_BBBC4`, `fn_1_BBD34`, `fn_1_BBF08`, `fn_1_BBFB4` | 1816 | 2.7 | homing projectile trail: ctor/dtor pair (vtable 1128C, model 11280 into +0x74, fn_1_9CE48 trail into +0x70, +0x50/+0x60 block from a4's transform); +0xC0 block into +0xA0 scaled by 15284 plus transform +0x30; +0xB0 countdown, transform +0x10 capture, |velocity . axis| test against lazily set bss float and world +0x298 re-arm; 0x34-byte item (u16 0xC, vtables 1D70/1E1B0/12588/376C, +0x20 from fn_1_BBF08) registration; attach via fn_1_55988(other, 5, +0x40) and fn_1_27E48(self+0x10, 7); mwcc differs in the rotation setup (0x660 vs 0x718) |
| `rel/rel_d5344.cpp` | `fn_1_D5344` | 148 | n/a | effect holder ctor: owner store, fn_1_AE7C0 on +0x4, vtable pair lbl_1_data_121A4, +0x14/+0x15 clear, 8-byte entry from the owner's vtable 0x1C into +0x10 |
| `rel/rel_c312c.cpp` | `fn_1_C312C`, `fn_1_C31D4` | 304 | 56.7, 100.0 | effect emitter ctor/dtor (carved from tu_0c312c): owner/source/+0xC byte stores, vtable pair CC9C then 11650 at +0x4, +0x10 = 0x20, +0x14 clear, source +0xC..+0x14 into +0x20..+0x28 with w = 15398, +0x20 into +0x30 and +0x30..+0x3C into +0x40..+0x4C; dtor runs fn_1_69010 on +0x14 via lbl_1_bss_16CB0, vtable CC9C and the conditional delete; mwcc drops the dead frame block (0x10C vs 0x130) |
| `rel/rel_dc708.cpp` | `fn_1_DC708` | 104 | 50.0 | one constructor (carved from tu_0dc708): fn_1_CF99C(self, a2, a3, 0x1E), vtable lbl_1_data_123C0, +0x14/+0x18/+0x1C cleared, +0x20/+0x28 from 15788 and +0x24 = -1; 13/26 words agree, the field store order differs by 4 bytes |
| `rel/rel_dd11c.cpp` | `fn_1_DD11C`, `fn_1_DD190` | 288 | 0.0 | two small vector copies (carved from tu_0dc708): a plain 4-float copy and {in[4], in[5], in[6], -in[0]}; the dead input copies retail leaves on the frame are dropped, so mwcc emits 0x4C vs 0x120 and the frame offsets differ |
| `rel/rel_c4510.cpp` | `fn_1_C4510`, `fn_1_C4660`, `fn_1_C4894`, `fn_1_C48FC` | 1228 | 2.7 | item update and id matching: 3 bits of the byte-swapped +0x100 after fn_1_C2BC0; list walk (mask 8) with the +0xE/+0xF gates, +0x40 target state 3/4, fn_1_13ACB4 position test and vtable 0x28 on id equal/differ, then fn_1_C3B54; lbl_1_bss_36DB4 id probe returning 153F8 or 153F0; peer match under the +0x78 and peer +0x90/+0x94/+0xA0 gates, re-registering through fn_1_DA6D4 or fn_1_56EEC and setting +0x60; mwcc inlines the bit writer differently (0x3CC vs 0x4CC) |
| `rel/rel_caec4.cpp` | `fn_1_CAEC4` | 116 | 0.0 | 4-float copy (carved from tu_0cad14): retail negates the fourth lane twice, so it is a plain copy; the dead input copies on the frame are dropped and mwcc emits 0x24 vs 0x74 |
| `rel/rel_cb0c4.cpp` | `fn_1_CB0C4`, `fn_1_CB170` | 316 | 0.0 | transform read {in[4], in[5], in[6], -in[0]} and destructor (vtable 11B58 then B2F0, fn_1_AE80C(+0x30, 0), fn_1_169CFC, conditional delete), carved from tu_0cad14; the dead frame copies are dropped (0xB8 vs 0x13C) |
| `rel/rel_d25c8.cpp` | `fn_1_D25C8` | 172 | 0.0 | transform read {in[4], in[5], in[6], -in[0]} (carved from tu_0d2144); the dead input copies retail leaves on the frame are dropped (0x28 vs 0xAC) |
| `rel/rel_d2914.cpp` | `fn_1_D2914` | 160 | 97.5 | one-bit state write (carved from tu_0d2144): fn_1_D0128 then the +0xD4 byte written at stream bit +0x10 when it fits, advancing it; 39/40 words agree, only the byte test (`clrlwi.` vs `cmplwi`) is scheduled one word apart |
| `rel/rel_d40e8.cpp` | `fn_1_D40E8`, `fn_1_D416C`, `fn_1_D42C8` | 848 | 7.5 | item release and stream write (carved from tu_0d3abc): vtable 0x30 gate then 0x34 on self and the other object; the other object's +0x88 flags drive bit 2/0x13/0/6/0xB handling (fn_1_C1604/fn_1_C1010) and vtable 0x2C(other, self+0, 6, self+0xD0); +0xD0/+0xD1 as single stream bits after fn_1_D0128, then the +0xE0 block through fn_1_28194 and +0xF4 u16 through fn_1_AA38; 0x354 vs 0x350 |
| `rel/rel_d7d44.cpp` | `fn_1_D7D44`, `fn_1_D7D4C` | 164 | n/a | effect holder thunk (-4 this into fn_1_D78AC) and ctor (vtable pair 121C0, +0x14..+0x20 clears, 8-byte entry into +0x10) |
| `rel/rel_5744c.cpp` | `fn_1_5744C` | 40 | 89.5 | signed compare of self->0xB0 against the global's +0x68 returned as a flag: retail builds it from the sign bits and the carry, GC/2.7 uses a shorter form (0x2C vs 0x28) with the same result |
| `rel/rel_6c2fc.cpp` | `fn_1_6C2FC` | 64 | 86.8 | double scale of fn_1_18419C(self->0->0x1C) truncated to the low word: same helper chain and constant; three words differ |
| `rel/rel_aece4.cpp` | `fn_1_AECE4` | 64 | 66.2 | predicate on the global mode, self->8 and the argument: same tests and 0/1 returns; GC/2.7 branches around the returns instead of the retail conditional return and folds the last test into a set |
| `rel/rel_aed24.cpp` | `fn_1_AED24` | 140 | 88.7 | mode guard then self->0x10/8/0xC stores from the global object: same tests, field stores and 3/1 selection; GC/2.7 hoists the guard result differently (0x90 vs 0x8C) |
| `rel/rel_9ef18.cpp` | `fn_1_9EF18` | 88 | 85.9 | refcounted release of +4 and clear: same test, count store, 0x7FFFFF mask and fn_800590E4; GC/2.7 merges the count read-back (0x54 vs 0x58) |
| `rel/rel_42308.cpp` | `fn_1_42308` | 112 | 62.0 | two fn_1_800DC/fn_1_4BC60 table registrations: same calls, arguments and return 1; GC/2.7 rematerialises the lbl_1_data_5300 base after each call instead of holding it in r31 (0x80 vs 0x70) |
| `rel/rel_13ae44.cpp` | `fn_1_13AE44` | 128 | 99.7 | deleting destructor over the self->4 list: same fn_1_13A6D8, vtable slot 0x2C and delete; two words differ |
| `rel/rel_253160.cpp` | `fn_1_253160` | 132 | 18.1 | array scan returning the first non-zero vtable slot 0x34 result: same loop, bound and return; GC/2.7 saves the callee-saved registers with _savegpr_29 where retail stores them one by one (0x74 vs 0x84) |
| `rel/rel_27180.cpp` | `fn_1_27180` | 160 | 80.2 | 0x44-byte state block copy into self->0x3A8 with the word override and valid byte: every store is present; GC/2.7 schedules the loads and stores in a different order |
| `rel/rel_231134.cpp` | `fn_1_231134` | 164 | 76.2 | clamp to self->0x5C, scale by self->0x58 with the 0.95 bias, clamp to [1, self->0x60] and call fn_1_2AC15C: same tests and call; GC/2.7 folds the two clamps (0x94 vs 0xA4) |
| `rel/rel_11458.cpp` | `fn_1_11458` | 184 | 79.8 | three refcounted releases at +0x1C/+0x20/+0x24 with slot clears: same sequence; GC/2.7 merges the repeated count read-back (0xAC vs 0xB8) |
| `rel/rel_26b3c.cpp` | `fn_1_26B3C` | 184 | 50.3 | find cursor over the container: same fn_1_26994/fn_1_269A0 calls, next > cur test, mask -1/intersection/kind stops and advance; GC/2.7 uses _savegpr_29 and colours mask/kind in callee-saved registers |
| `rel/rel_169144.cpp` | `fn_1_169144` | 156 | 76.4 | deleting destructor: same fn_1_169420 teardown, lbl_1_bss_49064 release through fn_1_176610 and vtable slot 0x2C, and delete; prologue and registers differ (0x94 vs 0x9C) |
| `rel/rel_fe58.cpp` | `fn_1_FE58` | 228 | 84.2 | deleting destructor: same global handle release, +8 teardown calls, vtable slot 0x2C, +0xC release and delete; GC/2.7 keeps self and flag in swapped registers (0xD4 vs 0xE4) |
| `rel/rel_1a07c4.cpp` | `fn_1_1A07C4` | 220 | 96.4 | boot object creation with the kind switch and the three vtable stores: same allocations, stores and return 1; two words differ |
| `rel/rel_1a08a0.cpp` | `fn_1_1A08A0` | 208 | 78.6 | boot object destruction: same vtable restores, kind switch, buffer/object frees and slot clear; GC/2.7 folds the repeated null checks (0xC4 vs 0xD0) |
| `rel/rel_1039c8.cpp` | `fn_1_1039C8` | 252 | 98.8 | array flush or ring push plus the +0x294->0x1C->0x10->4 handle reset and 0x2F8 set: same calls and modulo; four words differ |
| `rel/rel_103ac4.cpp` | `fn_1_103AC4` | 216 | 98.9 | the reverse of fn_1_1039C8 (clear 0x2F8, flush or push): same calls; one word differs |
| `rel/rel_1798b0.cpp` | `fn_1_1798B0` | 400 | 88.8 | tagged variant read (type:8 | offset:24) with the per-type float conversions: the word rebuild is expressed as a shift, same payload pointer, switch and results (0x178 vs 0x190) |
| `rel/rel_179b38.cpp` | `fn_1_179B38` | 420 | 66.1 | the same variant read formatted through the variadic fn_1_13A2DC (float promoted for type 4) and fn_1_13A368 for type 5; register and schedule differ (0x1AC vs 0x1A4) |
| `rel/rel_269ac.cpp` | `fn_1_269AC` | 400 | 63.8 | container erase: same mask/kind walk, list unlink sequence and +0x14 decrement; the iterator copy is folded into plain locals (0x160 vs 0x190) |
| `rel/rel_396dc.cpp` | `fn_1_396DC` | 192 | 93.0 | boot manager one-time setup: same vtable slot 0x1C allocation, three vtable base stores and 0x158 flag; 18 words differ in the vcall setup |
| `rel/rel_8c04.cpp` | `fn_1_8C04` | 288 | 43.2 | indexed table lookup by kind: the jump table maps 1 to +0x7C4, 0xD to +0xB50, 0xE/0xF to +0x460 and 0x13 to +0x2C8; the switch is written from that mapping, GC/2.7 lays the cases out differently (0x114 vs 0x120) |
| `rel/rel_72b4.cpp` | `fn_1_72B4` | 280 | 86.5 | 0xFA-slot idle/sate walk with the per-state handlers (the 0x196C jump table: 2..8 -> 7A80/7CD8/7F9C/80F0/8204/8404/8324) and the 0x5DD0 reset; GC/2.7 reorders the switch (0xFC vs 0x118) |
| `rel/rel_6dd8.cpp` | `fn_1_6DD8` | 268 | 90.7 | slot allocation, header format and field stores: same scan, fn_1_84E0 fallback, 9 early-out and (h == 0) ? 0x80 : 0; GC/2.7 keeps more in registers (0x118 vs 0x10C) |
| `rel/rel_67f8.cpp` | `fn_1_67F8` | 284 | 98.5 | timing feed with the 0x368/0x369 branches, 5-mode special case and 0x39 refresh: same calls, constants and stamp store; 20 words differ in register choice |
| `rel/rel_6c4c0.cpp` | `fn_1_6C4C0` | 268 | 90.6 | mode-1 moved-distance submit and mode-2 copy: same fn_800A6EFC reads, 1.0f test, fn_1_1D8A30 call and cached floats; GC/2.7 schedules the vector loads differently (0x104 vs 0x10C) |
| `rel/rel_1168cc.cpp` | `fn_1_1168CC` | 244 | 74.8 | deleting destructor: same two subobject teardowns, three handle releases and delete; the local release helper is not inlined (0x110 vs 0xF4) |
| `rel/rel_104860.cpp` | `fn_1_104860` | 248 | 82.7 | +0x2D8 close: same owner-flag branch, two frame reset calls, release and 0x2FB unregister, or the ring push; GC/2.7 colours the frame pointer differently (0xF4 vs 0xF8) |
| `rel/rel_1059cc.cpp` | `fn_1_1059CC` | 256 | 77.8 | array element release loop through the arena vtable slot 0x2C, array release and slot clears: same loop and calls; count/index registers differ (0xFC vs 0x100) |
| `rel/rel_136b4c.cpp` | `fn_1_136B4C` | 224 | 78.0 | constructor: same vtable store, +0x14 subobject build, global list append, owner store and clears; the +0x18 bitfield updates are written as masks (0xB8 vs 0xE0) |
| `rel/rel_16f0e0.cpp` | `fn_1_16F0E0` | 332 | 93.6 | deleting destructor: same +0xC handle release, 0xC-stride array teardown with the +0x10 handles, detach from lbl_1_bss_49064 and delete; register choice differs (0x148 vs 0x14C) |
| `rel/rel_fc8c.cpp` | `fn_1_FC8C` | 460 | 77.6 | renderer init: same 0x164 allocation, +0xC handle chain, four metric products, display lookup, frame stamp and releases; GC/2.7 schedules the allocator and metric calls differently (0x1C0 vs 0x1CC) |
| `rel/equiv_14fb4c.cpp` and 2 more units | `fn_1_14FB4C`, `fn_1_156C50`, `fn_1_15BC84` | 696 each | 35.0 | event-node factory: state switch 6..12 read from parent->8->0x34 (retail jump table kept as a guard read), one 0x10-byte allocation through allocator vtable +0x1C and three vtable stores; mwcc lays the switch out differently |
| `rel/equiv_250158.cpp` and 1 more unit | `fn_1_250158`, `fn_1_254040` | 968 each | 83.3 | recursive tree teardown: for both child slots kills the grandchildren through itself, then the release pair on self, the child release, the two self finalisers and the free; every call and argument traced, register colouring differs |
| `rel/equiv_16dce0.cpp` and 1 more unit | `fn_1_16DCE0`, `fn_1_17350C` | 832 each | 10.4 | bit-stream reader: two 16-bit MSB-first copies chunked by byte boundary, the repeated-halfword fold, max tracking at +0x84 and the conditional position advance; mwcc does not unroll the two bit loops like retail |
| `rel/equiv_27a2f4.cpp` and 1 more unit | `fn_1_27A2F4`, `fn_1_27A4D8` | 484 each | n/a | three-element ordering on 0x14-byte elements by a cached key: two branchless compares, early out, then whole-element swaps; no symbol references and no fuzzy score in the report |
| `rel/equiv_1a09b0.cpp` and 1 more unit | `fn_1_1A09B0`, `fn_1_1AEF4C` | 284 each | 64.8 | append-if-absent on an 8-byte array: capacity check, per-element vtable +8 call, duplicate reject via a stack-held flag and the two-word append; mwcc keeps the flag in a register |
| `rel/equiv_274680.cpp` and 1 more unit | `fn_1_274680`, `fn_1_288FB0` | 276 each | 34.1 | erase one 8-byte element and shift the tail left (count-1 iterations, mwcc unrolls 8x), count decrement, position returned; mwcc does not unroll |
| `rel/equiv_1c3fdc.cpp` and 2 more units | `fn_1_1C3FDC`, `fn_1_1C4098`, `fn_1_1C4218` | 188 each | 85.5 | id registration in the +0x90 table: backwards duplicate scan with last-empty recall, reuse or append under a 0x10000 cap; the 5th call argument is homed at 8(r1) in retail, passed in r7 here |
| `rel/rel_21a5c.cpp` | `fn_1_21A5C` | 108 | 99.6 | hot census unit: state-3 check, then the value is handed to vtable slot 0x14 by address; retail loads the vtable base into r12 for the call, GC/2.7 loads it into r7 and moves |
| `rel/rel_168bc0.cpp` | `fn_1_168BC0` | 204 | 99.9 | hot census unit: deleting destructor with the double handle release at +0x30; the only differing word is the branch target of the first null-guard (retail skips the clear store too, which is unreachable for a non-null object) |
| `rel/rel_168bc0.cpp` | `fn_1_168C8C` | 104 | 83.6 | hot census unit: timestamp delta into vtable slot 0x24, accumulate at +0xC and visit; retail bounces the call result through r0 and loads the vtable base into r12, GC/2.7 moves r3 straight to r4 and schedules the loads differently |
| `rel/rel_168bc0.cpp` | `fn_1_168CF4` | 112 | 81.6 | hot census unit: same body with the argument instead of the timestamp delta; same r0 bounce and vtable base register difference |
| `rel/rel_168bc0.cpp` | `fn_1_168D64` | 72 | 99.3 | hot census unit: 64-bit clock from fn_1_4C3F8 divided by 1000000, low word stored at +0x2C, difference to the old stamp returned; only the epilogue load order differs |
| `rel/rel_dd23c.cpp` | `fn_1_DD23C` | 268 | 99.4 | item/effect destructor (carved from tu_0dd23c): same vtable store, global-probe bit test, release branch through fn_1_61130/fn_1_611CC, fn_1_6BF4C tail, fn_1_CF9D4(self, 0) and final virtual slot 0x2C; register allocation of the probe and of the virtual call differs (0x108 vs 0x10C) |
| `rel/rel_caf38.cpp` | `fn_1_CAF38` | 396 | 21.2 | item ctor (carved from tu_0caf38): 0x33-id setup call with the source floats, AE7C0 on +0x30, the B2F0 then 11B58 vtable blocks, CB0C4 into the +0x84 quaternion, +0x9C/+0xA0/+0xA4 from a6/a7/a5, flags, and the 0x2C-stride table entry (id + name at +8) copied to +0x44 and tested against 0x14/"velo"; the by-value Vec3 argument copy makes mwcc emit 109 words vs retail 99 (integer-register roundtrip for the copy) |
| `rel/rel_cb200.cpp` | `fn_1_CB200` | 876 | 53.3 | proximity/aim check over the lbl_1_bss_967C list (carved from tu_0cb200): +0xA8/+0xAC gate, list walk with the +0x38 mask and +0x8 byte filters, distance normalise and 15.0f limit (rodata read from the split rodata object), dot with obj+0x78->0x2C->0, then the fn_1_9EAF4/fn_1_EA80 switch on +0xA9; retail's dead Vec4 stack copies are dropped and registers differ (147 vs 219 words) |
| `rel/rel_cfd30.cpp` | `fn_1_CFD30` | 324 | 13.6 | item ctor (carved from tu_0cfd30): fn_1_169C94(self, a2, a6, position, 700.0f, 3.0f, y, x), fn_1_AE7C0 on +0x30, B2F0 then 11E3C vtable blocks (+0x38 = 0x10, +0x3C = a7, +0x40 = fn_1_D5794(global, self, a5)), +0x60/+0x70..0x7C from the r6 block, +0x50..0x5C from the Vec4 and the zero clears; the by-value Vec3 argument copy is expanded differently (88 vs 81 words) |
| `rel/rel_cad14.cpp` | `fn_1_CAD14` | 432 | 8.3 | effect transform setup (carved from tu_0cad14): output vector from self+0x10..0x18 with w=1.0f, fn_1_CAEC4 on +0x84, basis through fn_800A66FC, lazy lbl_1_bss_33A80 defaults 0.0f/-7.5f/5.0f, fn_800AAF98 + fn_800A8D9C and the accumulation into the output; dead stack copies dropped (94 vs 108 words) |
| `rel/rel_d78ac.cpp` | `fn_1_D792C`, `fn_1_D7C14` | 256 each | 77.6 | factory wrapper: game-state gate then pool alloc through fn_1_136A10(pool,1), vtable +0x1C(size), per-kind init and fn_1_2D6E8; mwcc colours the factory/object pair differently and keeps the state check in a helper |
| `rel/rel_d78ac.cpp` | `fn_1_D7A2C`, `fn_1_D7ACC` | 160 each | 94.8 | same factory shape with a 0xE0/0x100 allocation; only the callee-saved rotation around the vtable call differs |
| `rel/rel_d78ac.cpp` | `fn_1_D7B6C` | 168 | 95.0 | same factory shape with five initialiser arguments; one register differs around the vtable call |
| `rel/rel_c3564.cpp` | `fn_1_C3564` | 116 | 81.0 | slerp wrapper: forwards (out, in, t) and copies the blended out[0], out[4..7] back; mwcc schedules the stack temp stores differently |
| `rel/rel_c3564.cpp` | `fn_1_C35D8` | 544 | 56.6 | slerp: dot product, sign flip, 1e-7 linear fallback, acos/sin weights with the half-turn adjustment, blend and store. Retail's last store writes an uninitialised f31 to out[7] (source bug); we write 0.0f. mwcc does not keep the sin/acos results in the same registers |
| `rel/rel_c325c.cpp` | `fn_1_C325C` | 604 | 47.1 | follow/lock-on update: distance to the target node, snap over 2.0 or halve-lerp position and slerp orientation, then handle updates. Retail normalises with frsqrte+Newton (we write sqrtf) and passes an uninitialised f1 as the slerp t (we pass 0.5f) |
| `rel/rel_cfe74.cpp` | `fn_1_CFE74` | 184 | 95.5 | item destructor: vtable pair to base, release +0x40 through the manager, base chain and conditional delete; one word differs in the handle test |
| `rel/rel_cfe74.cpp` | `fn_1_CFF2C` | 508 | 66.1 | item update: 0x24 flag, mode-6 early out, 0x88/0x80/0x84 timers, two effect-list probes when 0x80 expires, then fn_1_D0BB0; mwcc keeps the timer and delta values in different registers |
| `rel/rel_cf8ac.cpp` | `fn_1_CF8AC` | 108 | 81.4 | item field copy (position triple, +0x84..+0x90 floats, +0x3C/+0x40 words, +0xA8/+0xA9 bytes, +0xAC word, +0xB4 byte); mwcc interleaves the loads and stores differently |
| `rel/rel_d3abc.cpp` | `fn_1_D3ABC` | 164 | 80.5 | update gate: fn_1_CFF2C, virtual +0x30, fn_1_D3B60 mirrors into the 0xD1 flag with the 0xC changed flag on a flip; mwcc keeps the two branches in a different order |
| `rel/rel_de11c.cpp` | `fn_1_DE11C` | 104 | 89.4 | finish item: virtual +0x30 test, +0x34 clear, fn_1_DE72C, state 0xE4 = 3; one branch word differs |
| `rel/rel_de11c.cpp` | `fn_1_DE184` | 416 | 93.1 | state select: mode 6 reacts to fn_1_7D48C == 10, else the 0xE8..0xEB guard and the 0xE4 switch (0 remembers 0xD0, 2 triggers +0x2C and finishes); retail passes garbage in r4/r5 to the self +0x2C call (we pass none, variadic slot), register colouring differs |
| `rel/rel_de11c.cpp` | `fn_1_DE324` | 296 | 83.3 | teardown: early out on states 1/3, state-0 branch with the 0x84 test, virtual +0x30/+0x34, fn_1_DE72C and the other object's +0x34 when its 0x3C is not 5; branch layout differs |

### Non-matching REL link cleanup (2026-12-11, w2-e2)

After merging main, `python3 configure.py --non-matching && ninja` had three
unresolved references left (the rest of the reported ~31 were already fixed):

| Undefined | Unit | Cause and fix |
|---|---|---|
| `__dl__FPv` | `rel/rel_1d4aec.cpp` | weak deleting destructors mwcc emits for the local element classes `Ref`, `RefT`, `StrDeep`, `StrFlat` (they are never called: the objects live inside others). Each class now declares its own `operator delete` forwarding to `__dl__8igObjectFPv`, which the DOL defines |
| `__copy` | `rel/rel_cb200.cpp` | `it2 = it` copied the 0xD-byte iterator as a struct, which mwcc turns into a `__copy` call; the four fields are copied one by one now |
| `sqrtf` | `rel/rel_cb200.cpp`, `rel/rel_d4604.cpp`, `rel/rel_e024c.cpp` | they declared `sqrtf` instead of including `include/fake_tgmath.h`, the inline `__frsqrte` + Newton `sqrtf` that reproduces retail's sequence |

The non-matching REL links after these changes; the matching build keeps both
retail hashes green.
| `rel/equiv_23ff48.cpp` and 6 more units | `fn_1_23FF48`, `fn_1_242BD0`, `fn_1_246A64`, `fn_1_248464`, `fn_1_24BCF0`, `fn_1_24CB2C`, `fn_1_24E2D0` | 164 each | 26.8 | destructor chain: first vtable install, the +0x10 object release, second vtable and the flagged finaliser with 0x1A; the four inlined base-destructor null tests on the virtual-base pointer at +8 all test the same address and collapse to one, so the object is shorter (0x84 vs 0xA4) |
| `rel/equiv_07d304.cpp` and 5 more units | `fn_1_7D304`, `fn_1_869CC`, `fn_1_8989C`, `fn_1_89D4C`, `fn_1_8A030`, `fn_1_8A3A0` | 116 each | 100.0 | one-shot registration: global object load, key call, 9-argument registrar with the last argument homed at 8(r1), ready byte at +8; every instruction word matches under relocation masking |
| `rel/equiv_239a38.cpp` and 4 more units | `fn_1_239A38`, `fn_1_2577BC`, `fn_1_25A128`, `fn_1_25A414`, `fn_1_25C348` | 208 each | 17.3 | four-level destructor chain: four vtable installs, fn_1_2A6B1C(self, 1), the +8 subobject destruction, final vtable and the flagged finaliser with 0x11; retail re-tests self (and +8 three times) after every store, which collapses in C, and colours the chain differently (0xA8 vs 0xD0) |
| `rel/equiv_25af34.cpp` and 3 more units | `fn_1_25AF34`, `fn_1_266DB0`, `fn_1_267A20`, `fn_1_2782F8` | 128 each | 15.6 | element release: cached-pointer compare at +0xC, re-resolve and cache refresh, detach through fn_1_23AEB0 with the +4 owner, release and count decrement; same calls and order, GC/2.7 colours the three saved values differently (0x74 vs 0x80) |
| `rel/equiv_145034.cpp` and 3 more units | `fn_1_145034`, `fn_1_14CC1C`, `fn_1_14CCB4`, `fn_1_14CD4C` | 152 each | 97.4 | 0x10-byte node through the allocator vtable +0x1C, three vtable stores in a row (last wins), owner, 0xFF, install at +0xC, flag +0x4C and return 1; one word differs in the vtable slot load |
| `rel/equiv_24155c.cpp` and 3 more units | `fn_1_24155C`, `fn_1_248ECC`, `fn_1_24AD54`, `fn_1_252448` | 172 each | 14.0 | factory: tag check on the rodata string, 0x100-byte node with the size word stored before the null test, construct with the context, vtable install, initialiser and three tail clears; same calls and order, GC/2.7 keeps the node in r31 instead of retail's r29 so the frame is 0x10 smaller |
| `rel/equiv_28dc6c.cpp` and 3 more units | `fn_1_28DC6C`, `fn_1_28E9B8`, `fn_1_2933EC`, `fn_1_2950A0` | 224 each | 14.3 | destructor chain: five vtable installs, two fn_1_2A6B1C(self, 1) calls, the +8 subobject destruction, final vtable and the flagged finaliser with 8; retail re-tests self after every store (collapsed in C) and colours the chain differently (0xBC vs 0xE0) |
| `rel/equiv_257e14.cpp` and 2 more units | `fn_1_257E14`, `fn_1_259E44`, `fn_1_26090C` | 244 each | 14.8 | destructor chain with a vtable +0xC call after the first install, two fn_1_2A6B1C(self, 1) calls, +8 subobject destruction, final vtable and flagged finaliser with 0x11; retail re-tests self after every store (collapsed in C), 0xD4 vs 0xF4 |
| `rel/equiv_17f54c.cpp` and 2 more units | `fn_1_17F54C`, `fn_1_18D8A4`, `fn_1_18F148` | 240 each | 40.0 | create-read-delete: 0x10-byte igObject through operator new, construct, vtable and two ref clears, the context +0x390 indexed field read (retail `lwzx` base=object), then vtable, both ref releases with the 0x7FFFFF count test and delete; same calls and order, register colours differ |
| `rel/equiv_2430b8.cpp` and 2 more units | `fn_1_2430B8`, `fn_1_24B2CC`, `fn_1_24F3F0` | 228 each | 24.6 | container teardown: pointer-array walk to +0xF8 calling vtable +8 with (element, 1), array release, fn_1_23FC38(self, 0) and flagged finaliser with 0x1A; retail reloads the bound each iteration and re-tests the +0xF4 subobject four times (kept as a reloading loop and one test), 0xC8 vs 0xE4 |
| `rel/equiv_242788.cpp` and 2 more units | `fn_1_242788`, `fn_1_246CDC`, `fn_1_250B04` | 176 each | 13.6 | factory: tag check, 0xF8-byte node with the size word stored before the null test, construct with the context, vtable install, initialiser and global instance counter bump; same calls and order, register colouring and frame differ |
| `rel/equiv_0a6f00.cpp` and 2 more units | `fn_1_A6F00`, `fn_1_A7A34`, `fn_1_A8908` | 148 each | 24.3 | constructor: two vtable installs, second argument at +4, rodata float at +8, three-argument probe and conditional recompute of the float; same calls and order, GC/2.7 keeps the three arguments in r3-r5 where retail saves them in r29-r31 (0x98 vs 0x94) |
| `rel/equiv_1196c0.cpp` and 2 more units | `fn_1_1196C0`, `fn_1_12B22C`, `fn_1_131050` | 632 each | 42.4 | lifetime tick and steering update: life counter clamp, target-vs-position delta through the +4 callback table, distance normalised with the retail frsqrte + three Newton steps (rodata 0.5 and 3.0) and compared with speed*0.001f*dt, then set-position or move-and-set through slots +0x0C/+0x10; the table entries are called with self as first argument (function-pointer table, not a C++ vtable), same size 0x278 and every call argument traced, register allocation and scheduling differ |
| `rel/equiv_14f2bc.cpp` and 2 more units | `fn_1_14F2BC`, `fn_1_156660`, `fn_1_15B694` | 400 each | 59.0 | mode dispatcher: OSResetSystem path, and the mode-2 builder of three 0x10/0x10/0x18 nodes through allocator vtable +0x1C (three vtable stores each, last wins, third links the first two at +0x10/+0x14 and is installed at self->f8+0x10); same 0x190 size, every call and store traced, register allocation differs |
| `rel/equiv_2506a8.cpp` and 1 more unit | `fn_1_2506A8`, `fn_1_2545C8` | 232 each | 12.1 | list node allocator: count guard with the fprintf/abort assert on &__files[0xA0], 0x14-byte node, two-word vector at +0xC, owner merged into the low-bit flag at +8, link at list+0/+4 by the front flag, count bump, registrar with ctx+4 and head cache by the second flag; the instruction sequence is the retail one but the prologue uses _savegpr_26 where retail uses stmw r26, so every word is shifted (0xF0 vs 0xE8) |
| `rel/equiv_106e88.cpp` and 2 more units | `fn_1_106E88`, `fn_1_106EE4`, `fn_1_106F40` | 92 each | 95.2 | twelve-slot release sweep; the loop counter and indexed load are scheduled differently from retail's unrolled pointer walk |
| `rel/equiv_23ae4c.cpp` and 2 more units | `fn_1_23AE4C`, `fn_1_25ADA4`, `fn_1_26675C` | 100 each | 65.5 | tree lower_bound with a hidden return slot; GC/2.7 colours node/parent/sentinel differently and rematerialises the sentinel |
| `rel/equiv_020a8c.cpp` and 1 more unit | `fn_1_20A8C`, `fn_1_20C18` | 108 each | 84.6 | four stride-0x170 objects, virtual +0x10 with 1, then clear +0x7200; loop counter and vtable load schedule differ |
| `rel/equiv_01b790.cpp` | `fn_1_1B790` | 116 | 27.5 | four-float copy; retail also builds a 4x4 matrix on the stack that is never read (every store is below r1 and the single load reads an unwritten slot), so it is omitted and the unit is much shorter |
| `rel/equiv_242600.cpp` and 2 more units | `fn_1_242600`, `fn_1_246B54`, `fn_1_25097C` | 136 each | 100.0 | two string handles built from rodata, appended (the second append takes the first call's return), destroyed in reverse with -1 and reset; every word matches under relocation masking |
| `rel/equiv_137248.cpp` and 1 more unit | `fn_1_137248`, `fn_1_138238` | 140 each | 91.7 | flagged teardown: bit 5 of +0x18 and a live +0xC member gate a vtable +0x18 call, then the +8 destructor slot and the +8 member's +0x2C slot; one branch word differs |
| `rel/equiv_075ddc.cpp` and 1 more unit | `fn_1_75DDC`, `fn_1_76C10` | 148 each | 99.5 | flagged destructor chain: vtable store, member release, owner free, base teardown and delete; one word differs |
| `rel/equiv_1c87d8.cpp` and 1 more unit | `fn_1_1C87D8`, `fn_1_1C898C` | 148 each | 87.0 | registration sweep over a global list (item address, two callback addresses, the +0x58 field twice); same calls and accesses, register allocation differs |
| `rel/equiv_1e0314.cpp` and 1 more unit | `fn_1_1E0314`, `fn_1_1E090C` | 148 each | 66.6 | two class probes with short-circuit evaluation; GC/2.7 schedules the meta loads and the branches differently |
| `rel/equiv_263250.cpp` and 1 more unit | `fn_1_263250`, `fn_1_277164` | 156 each | 56.2 | 64-bit tree lower_bound; mwcc's 64-bit compare sequence differs from retail's xor/subfc idiom |
| `rel/equiv_2942c0.cpp` and 1 more unit | `fn_1_2942C0`, `fn_1_294574` | 156 each | 53.3 | element sweep with the stride from vtable +0x54; register colouring and loop shape differ |
| `rel/equiv_1c99f4.cpp` | `fn_1_1C99F4` | 148 | 94.3 | element sweep from the same template as 2942c0; one branch word differs |
| `rel/equiv_061130.cpp` and 1 more unit | `fn_1_61130`, `fn_1_611CC` | 156 each | 100.0 | two ref clears at +0xCC/+0xD0 with the owner reloaded between them; every word matches under relocation masking |
| `rel/equiv_2483c0.cpp` and 1 more unit | `fn_1_2483C0`, `fn_1_24BC4C` | 164 each | 99.8 | constructor: two vtable stores, three clears and two vector pushes; one word differs |
| `rel/equiv_24a044.cpp` and 1 more unit | `fn_1_24A044`, `fn_1_24B9B0` | 164 each | 80.0 | tagged factory: tag check, 0xFC-byte node with the size word stored before the null test, construct, vtable, initialise and clear +0xF4; register colouring differs |
| `rel/rel_1af214.cpp` | `fn_1_1AF214` | 348 | 90.7 | array-of-handles release loop (carved from tu_1af214): each entry releases +8/+4/+0 (count--, else vtable slot 8(x,-1) then fn_1_1B8E20) and clears them, then the array is released; GC/2.7 splits the three inlined release copies differently |
| `rel/rel_1da8f8.cpp` | `fn_1_1DA8F8` | 336 | 92.1 | vector-of-16-byte reserve (carved from tu_1da230): length check 0x0FFFFFFF with the stderr message and abort, fn_1_236CD0 block, element copy, three-field exchange, fn_1_1DAAA8 destructor and fn_1_236D24 free; the per-iteration null check of the new block is kept; register colouring differs |
| `rel/rel_1ae9f8.cpp` | `fn_1_1AE9F8` | 816 | 58.7 | deleting destructor of nine 12-byte intrusive members (tail of tu_1ae204): high-to-low, vtable 24C0C, release +8 handle through fn_1_1A12E4/fn_1_1B8E20 and clear, vtable 24810; +0x6C = -0x7BA, +0x70 rodata float, positive flag deletes through fn_80006E00; mwcc unrolls the helper differently (0x330 vs 0x3xx) |
| `rel/rel_1d80b0.cpp` | `fn_1_1D80B0` | 932 | 68.9 | spatial query (head of tu_1d80b0): per position, filter lbl_1_bss_53298+0x380 with fn_8005A5AC, first hit in its +0x1C->+0x10 table after a lazy fn_1_1D7844 collision, fn_1_2BA3D4 test, notify fn_1_1D947C, append the id to a 0x58-byte key and insert it with fn_8002836C unless fn_1_1DA230 finds it; lock brackets and handle refcounts traced; the {x,z,y} vector shuffle and the f31 store are retail's |
| `rel/rel_1d8454.cpp` | `fn_1_1D8454` | 724 | 62.3 | keyed-table removal (inside tu_1d80b0): 0x58-byte key {handle, 20 ints -1, count}, fn_1_1D8728 lookup, stored entry copied with a second refcount, ids walked high to low through lbl_1_bss_53618->+0x1C->+0x10 and fn_8005A5AC/fn_1_1D951C, fn_800284A4 slot free, both handles released; mwcc schedules the shared release tails differently |
| `rel/rel_1af370.cpp` | `fn_1_1AF370` | 1208 | 70.2 | deleting destructor of the big boot object (rest of tu_1af214): +0x88/+0x84/+0x80 handle releases, the polymorphic +0x7C object (three vtable stores 24838/24828/2481C, +4 payload dispatched on +0xC to fn_1_1B8DCC/fn_1_1B8E20/fn_1_1B8EB8, free), the nine 12-byte members at +0x60..+0, then fn_80006E00 for a positive flag; GC/2.7 colours the shared release tails differently |
| `rel/rel_1da4c4.cpp` | `fn_1_1DA4C4` | 1076 | 2.3 | vector-of-16-byte insert(pos, n, value) (inside tu_1da230): length check 0x0FFFFFFF with the stderr message and abort, growth doubles below 0x07FFFFFF then jumps to the max, fn_1_236CD0 block plus prefix/n/suffix copies, field exchange, fn_1_1DAAA8 and fn_1_236D24; in place it fills past the end or moves the tail, shifts the middle backwards (re-pointing value) and fills. Same call/relocation set as retail and 0x440 vs 0x434 bytes, but GC/2.7 schedules every element copy differently |
| `rel/rel_59d58.cpp` | `fn_1_59D58` | 40 | ~40 | one predicate: true when `0x16 <= b[0xC] < 0x1B`; mwcc emits a branchless range test where retail branches twice (score from a mnemonic diff; same result for every byte value) |
| `rel/rel_59f14.cpp` | `fn_1_59F14` | 36 | ~89 | tail-forwarder: load `[self+0x3C]` and call `fn_1_6C4B4`; same instructions, different frame bookkeeping |
| `rel/rel_5b004.cpp` | `fn_1_5B004` | 276 | ~29 | quaternion product with a 0.5 factor; same expression tree, mwcc keeps the intermediates in different FPRs so the sequence differs |
| `rel/rel_5b004.cpp` | `fn_1_5B118` | 104 | ~42 | four floats converted through `fn_1_17E3C` then stored; same call and stores, different frame layout |
| `rel/rel_5b004.cpp` | `fn_1_5B180` | 500 | ~55 | blend/clamp of two 3D vectors with a speed scale; same loads, stores, branches and `fn_800AB678` call, other register allocation |
| `rel/rel_59fb8.cpp` | `fn_1_59FE8` | 964 | 96.3 | field-by-field object copy written as the exact retail load/store order; mwcc schedules the 240 loads and stores differently (fn_1_59FB8 in the same unit matches 100 %) |
| `rel/rel_5a77c.cpp` | `fn_1_5A77C` | 180 | 94.0 | same global read, `fn_1_4ED20` call, busy check and the two state stores; mwcc lays the short-circuit and the repeated float compare out with a different branch structure |
| `rel/rel_5a978.cpp` | `fn_1_5A978` | 208 | 85.5 | same id tracking at +0xC98/+0xC94, event call and published id; register colouring and branch layout differ |
| `rel/rel_5fda8.cpp` | `fn_1_5FDA8` | 212 | 65.2 | same case mapping (read from the retail jump-table relocations) and returned `lbl_1_data_B318` offsets; mwcc lays the two chained switches out differently |
| `rel/rel_5fda8.cpp` | `fn_1_5FE7C` | 112 | 65.4 | same max/percent-10 computation and +0x908/+0x90C/+0x910 stores; mwcc strength-reduces the signed modulo differently |
| `rel/rel_5d5a8.cpp` | `fn_1_5D5A8` | 288 | 88.9 | same enum switch (case table from the retail jump-table relocations), visibility flag, widget hide and four updater calls; mwcc lays the switch and the flag tests out differently |
| `rel/rel_4ed10.cpp` | `fn_1_4ED10` | 16 | 25.0 | element accessor: mwcc folds the +0x20 field into the index register (`addi r0,r4,0x20; lwzx r3,r3,r0`); retail adds the scaled index to the base and uses `lwz 0x20(r3)` |
| `rel/rel_4edd8.cpp` | `fn_1_4EDD8` | 16 | 25.0 | the same 0x14-byte element accessor with field +0x2C: the same index fold |
| `rel/rel_138e14.cpp` | `fn_1_138E14` | 80 | 60.0 | creates the default object through fn_8006666C and calls vtable slot 0x50 on a stack temporary; GC/2.7 colours the temporary, the object and the vtable chain differently (12/20 words) |
| `rel/rel_1b8d78.cpp` | `fn_1_1B8D78` | 84 | 90.5 | fetches the manager at lbl_1_bss_730+0x54 and calls its virtual slot 0x1C; two words differ in the vtable load chain |
| `rel/rel_97ce0.cpp` | `fn_1_97CE0` | 116 | 17.2 | vector erase: the tail copy is a countdown `mtctr`/`bdnz` loop in retail (element count from the signed (end-pos)>>3); GC/2.7 schedules the pointer walk differently (0x70 vs 0x74 bytes) |
| `rel/rel_13b864.cpp` | `fn_1_13B864` | 124 | 93.5 | vtable dispatch loop over the object array: two words differ in the vtable slot load and the argument setup |
| `rel/rel_275be4.cpp` | `fn_1_275BE4` | 252 | 81.6 | unique insert into an ordered map with a signed 64-bit key: same walk, left/leftmost flags and insert call; the carry-chain compares use other registers |
| `rel/rel_1cdec8.cpp` | `fn_1_1CDEC8` | 252 | 81.9 | destructor: same two refcounted releases, virtual slot 0x4C and named-member clear; GC/2.7 expands the two inlined releases differently (0x124 vs 0xFC) |
| `rel/equiv_2787cc.cpp` and 1 more unit | `fn_1_2787CC`, `fn_1_278C98` | 1228 each | 57.4 | introsort over 24-byte elements with the jitter counter, median-of-three, descending partition and smaller-side recursion; every loop bound, element order and swap field traced from the asm (the swaps move only words 0/8/0xC/0x10), but GC/2.7 schedules the partition registers differently |
| `rel/equiv_1c4154.cpp` and 1 more unit | `fn_1_1C4154`, `fn_1_1C42D4` | 196 each | 82.9 | registration into the +0x90 array with the count at +0x94; the downward scan and slot reuse match, register colouring differs |
| `rel/equiv_23acb0.cpp` and 1 more unit | `fn_1_23ACB0`, `fn_1_2969F0` | 196 each | 90.0 | unique insert into an ordered tree: same walk, left/leftmost flags and insert call; GC/2.7 colours the node registers and orders the flag stores differently |
| `rel/equiv_268cd4.cpp` and 1 more unit | `fn_1_268CD4`, `fn_1_268E7C` | 208 each | 60.0 | flagged destructor: inlined member destructors all on +0xC, the +0x14 release, base teardown and sized delete; GC/2.7 keeps the repeated null tests differently |
| `rel/equiv_275f48.cpp` and 1 more unit | `fn_1_275F48`, `fn_1_27647C` | 216 each | 82.6 | constructor: two vtable installs, three subobject builds, capacity-driven grow and per-index fill, final resize; register colouring differs |

### Twin-group equivalents, round 3 (2026-12-11, n1-tools)

Fourteen exact twin groups with auto copies left, one unit per remaining copy:
every copy was checked instruction-identical to the reference with the same
symbol equality pattern, and each unit's symbols are substituted from its own
relocations. Generated by `tools/gen_equiv_twins.py` from
`src/rel/equiv_twins/*.tpl`. `nm -u` of every unit equals its retail object's
undefined set plus only mwcc's `_savegpr_*`/`_restgpr_*` helpers, and both
retail hashes stay green with the units linked from their target objects.

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_18d6bc.cpp` and 2 more units | `fn_1_18D6BC`, `fn_1_18ECB8`, `fn_1_1911CC` | 488 each | 91.4 | two name-registration halves: fetch a string object, intern a static string through the lazy pool (new 0x10 + ctor), assign, release the temporary header, set the mode word (+8 = 0 then 0xC), finalise, register with the owner and drop the object refcount; two copies run a second fetch routine and name for the second half (18d6bc_b.tpl); register allocation differs |
| `rel/equiv_1f01e0.cpp` and 2 more units | `fn_1_1F01E0`, `fn_1_21C85C`, `fn_1_2295AC` | 480 each | 82.4 | destructor chain of five base blocks, each installing its vtable and releasing its member (+0x28, +0x20, +0x1C, +0x10, +0xC), then the string header from fn_1_19FE2C(+8), and a positive short flag deletes the object; returns self; the repeated null tests are collapsed, register allocation differs |
| `rel/equiv_193830.cpp` and 1 more unit | `fn_1_193830`, `fn_1_1958B0` | 692 each | 83.3 | three name registrations at +0xA8/+0xB0/+0xBC of one static block with modes 0/4/0x10, each interning a static string through the lazy pool, assigning, releasing the temporary header, finalising and dropping the refcount; two of the three fetches use another routine; register allocation differs |
| `rel/equiv_27f04c.cpp` and 1 more unit | `fn_1_27F04C`, `fn_1_27F2D8` | 652 each | 59.1 | plane projection: a 4-vector from a+0x150 is negated and fed to a builder, transformed through *self and again through a+0x190, and the plane distance is d = v2.x*a[0x1E0] + v2.y*a[0x1E4] + v2.z*a[0x1E8] - a[0x1F0]; below the rodata threshold it returns the default, else it stores d at +0x44, the source vector at +0, the scaled point at +0x10, the result row at +0x20, the flag byte at +0x40 and the second projection at +0x30, and returns d; every store traced, the FP schedule differs |
| `rel/equiv_2ba3d4.cpp` and 1 more unit | `fn_1_2BA3D4`, `fn_1_2EDC64` | 552 each | 89.4 | scans self->0x20 6-byte items (three u16 indices) over the array at self->0x18, transforms each through fn_1_2F044C with the three 16-byte elements, tracks the largest value below a global float and the smallest above its negation with separate fn_1_2BA5FC tests, then the flag-selection tail (both ok -> 1, neither -> 0, else the caller's flag); bounds, element order and every call traced |
| `rel/equiv_17e620.cpp` and 1 more unit | `fn_1_17E620`, `fn_1_1F7EFC` | 544 each | 75.1 | create-then-destroy factory: 0x28-byte allocation, base ctor, four vtable stores with member clears, field read at o + (*global)->0x390, then reverse vtable stores, refcount releases of +0x24/+0x20/+0x1C/+0x10/+0xC, string release of +8 and delete; register allocation differs |
| `rel/equiv_2734dc.cpp` and 1 more unit | `fn_1_2734DC`, `fn_1_288BF8` | 504 each | 66.3 | introsort over 8-byte elements: insertion sort under 21, else two median candidates from a shared %5 jitter counter (reset to -4 every five picks behind a byte guard), median of three against the last element, keyed partition; pivot-at-front swaps first and last and runs a second keyed partition, otherwise the smaller half is recursed and the loop continues on the larger; the two key bytes are uninitialised stack bytes in retail and are reproduced as uninitialised locals; register allocation differs |
| `rel/equiv_20a460.cpp` and 1 more unit | `fn_1_20A460`, `fn_1_22F888` | 436 each | 77.4 | create-then-destroy factory for a 0x20-byte object (the group's third copy is the hand unit rel_1d4aec): four vtable stores with member clears, field read at o + (*global)->0x390, reverse vtable stores, refcount releases of +0x1C/+0x10/+0xC, string release of +8 and delete |
| `rel/equiv_1462e4.cpp` and 1 more unit | `fn_1_1462E4`, `fn_1_1485C0` | 424 each | 81.4 | node builder: two virtual calls on the inner object (vtable +0x6C then +0x34, both with a stack argument); a zero result resets through fn_1_14582C(self, 0), else three allocations through the allocator vtable +0x1C (0x10, 0x10, 0x18) with allocator, a vtable word rewritten twice, the middle object and a counter; the 0x18 node holds the first two and lands at mid+0x10; returns 1 |
| `rel/equiv_220dc0.cpp` and 1 more unit | `fn_1_220DC0`, `fn_1_224794` | 412 each | 61.6 | item removal: takes the first item of self->0x20's array (addRef), ensures the global registry, tries fn_8005A5AC(item, registry); on hit it releases through the registry, on miss it creates a key with fn_1_1E8B78(0), hands it to fn_1_1E94E8, drains the container (release each tail item, shrink, clear the slot) and registers the key; both temporaries released |
| `rel/equiv_277774.cpp` and 1 more unit | `fn_1_277774`, `fn_1_277E98` | 396 each | 69.0 | vector reserve for 0x18-byte elements: early return when n fits the capacity, length_error message + throw helper above 0xAAAAAAA, fn_1_236CD0(n*24, 0xE), element copy loop into the new block while counting, three-word swap with the temporary (unless it is the vector) and fn_1_275A64(tmp, -1); the temporary's +0x2C word receives a stack address inside the loop as in retail; mwcc copies elements differently |
| `rel/equiv_1470c4.cpp` and 1 more unit | `fn_1_1470C4`, `fn_1_14AB18` | 372 each | 81.1 | node builder with a single virtual call (vtable +0x3C on self->8->8->0x1C, no extra arguments): zero resets through fn_1_14582C(self, 0); else three allocations (0x10, 0x10, 0x18) through the allocator vtable +0x1C, each with allocator, a vtable word rewritten twice, the middle object and a counter; the 0x18 node holds the first two and lands at mid+0x10; returns 1 |
| `rel/equiv_149144.cpp` and 1 more unit | `fn_1_149144`, `fn_1_1495B4` | 360 each | 87.1 | node builder without a virtual call: clears +0x34 of self->8->8, then three allocations (0x10, 0x10, 0x18) through the allocator vtable +0x1C with allocator, a vtable word rewritten twice, the middle object and a counter; the first two end in one vtable, the 0x18 node in another and holds them at +0x10/+0x14; returns 1 |
| `rel/equiv_226f44.cpp` and 1 more unit | `fn_1_226F44`, `fn_1_22741C` | 340 each | 86.4 | guarded rebind: returns 0 when either static byte is set; both arguments are validated through fn_8005A5AC against two global registries (invalid -> null), the target's vtable +0x64 is called with (0xC, 0), the source addRef'd, the target's +0x68 released and replaced, vtable +0x98 runs, then +0x68 is released and cleared |
| `rel/rel_cc280.cpp` | `fn_1_CC280` | 8 | n/a | this-adjusting thunk: retail is a bare `subi; b fn_1_CB7C8`, mwcc never tail-calls an external callee from C and emits a frame + `bl` (no objdiff score for the 8-byte function) |
| `rel/rel_cc280.cpp` | `fn_1_CC288` | 200 | 91.7 | item ctor: field stores and values identical, mwcc turns the five-word zero loop into a pointer-walking loop instead of retail's indexed `stwx` |
| `rel/rel_cc280.cpp` | `fn_1_CC350` | 284 | 91.3 | item dtor: same calls (vtable +8 with -1, owner slot 0x2C, fn_1_CC634, four fn_1_69010 pool frees) and vtable pair; store order and register colouring differ |
| `rel/rel_cc280.cpp` | `fn_1_CC46C` | 456 | 85.0 | refcounted handle assignment through the +0x58/+0x3C table; the inlined increment/release pair compiles with a different register allocation and the two branches interleave differently |
| `rel/rel_e2dcc.cpp` | `fn_1_E2E68` | 268 | 73.5 | dtor: same handle releases at +0x6A8/+0x6A4 and optional free; mwcc inlines the member destructors with a different guard duplication and register colouring (fn_1_E2DCC of the same unit matches) |
| `rel/rel_e2dcc.cpp` | `fn_1_E2F74` | 312 | 87.5 | buffer fill: same virtual 0x60/0x64 calls and 0x108-step triple copy from lbl_80239B10; mwcc orders the address computation and the loop bookkeeping differently |
| `rel/rel_df1a0.cpp` | `fn_1_DF1A0` | 152 | 75.3 | mode-field copy after fn_1_D1C78(self, desc); the 0x90 flag and 0xA3 compare are written as `== 1` / `== 2`, mwcc materialises the two booleans in a different order and register set |
| `rel/rel_db0f0.cpp` | `fn_1_DB0F0` | 408 | 76.5 | quad placement: same fn_1_17E3C rotation, 0x60-byte aligned frame, scale/add and fn_1_232BAC hit path; mwcc schedules the float temporaries and the frame stores differently |
| `rel/rel_d7e7c.cpp` | `fn_1_D7E7C` | 440 | 8.8 | proximity/aim refresh over the lbl_1_bss_967C iterator: same filter, fn_1_13AFBC call (self+0x10, out, item vector, item+0x78->0x5C, vector in f2..f5) and vtable+0x28 dispatch; mwcc inlines the iterator and colours it all differently (16/181 words) |
| `rel/rel_d7e7c.cpp` | `fn_1_D8034` | 284 | n/a | same iterator filter, sets +0x60 on each entry, then clears +0x14/+0x18/+0x1C/+0x20; the loop body is two words and the score is dominated by the shared inlined iterator |
| `rel/rel_e30ac.cpp` | `fn_1_E30AC` | 884 | 6.3 | effect-buffer flush: same three fn_800D84A4 descriptors, vtable 0x60/0x64 pairs, byte-lane fade, per-block/element vertex/index/table writes and 0x108 cursor wrap; the object is only 20 bytes shorter, but mwcc orders the buffer preparation and the block loop differently (unit score 27/430 words) |
| `rel/rel_e30ac.cpp` | `fn_1_E3420` | 836 | 6.3 | particle spawn: same fn_1_59F14 / fn_800AD76C / fn_1_59F14 / fn_800A8D9C calls with the same arguments, the same length gate, item flag test, count bumps and position/rotation split; the inlined sqrt Newton sequence uses local statics instead of the retail rodata constants (unit score) |
| `rel/rel_c26bc.cpp` | `fn_1_C26BC` | 380 | ~2 | position pull-back: same length normalisation, manager +0x4E4 step scale, 1/len scale, step-versus-vector restore choice and subtraction from +0x14/+0x18/+0x1C; mwcc schedules the int-to-float conversion after the length block and its sqrt inline adds a sign test retail does not have (2/123 words) |
| `rel/rel_c26bc.cpp` | `fn_1_C2838` | 112 | ~2 | descriptor copy: same +8/+0xC/+0x68/+0x80/+0x84 stores and the fn_1_53774 non-zero flag at +0x20; register colouring differs (unit score) |
| `rel/rel_bfe84.cpp` | `fn_1_BFE84` | 536 | 91.1 | effect on/off switch: same five calls with the same arguments, the +0x8B0 id gate, +0x159 byte writes and +0x94 handle lifecycle; retail makes two more dead copies of the position on the stack |
| `rel/rel_d546c.cpp` | `fn_1_D546C` | 808 | 8.9 | per-entry item update: same init calls (fn_1_D78D0, fn_1_D6B20), same iterator/filter, the +0x38 bit-2 aim call through vtable 0x40 and the per-kind switch (0x24..0x28, default) with the rodata limit, manager +0x50 offset and vtable 0x44 dispatch; register colouring and the entry tests are scheduled differently (18/202 words) |
| `rel/rel_cd800.cpp` | `fn_1_CD800` | 116 | 0.0 | vector-to-matrix helper: same four output floats and the three repeated vector rows with the negated w in the last row; retail also stores the uninitialised frame word at +0x14 into row 1 column 3 (undefined), here written as 0, and keeps the dead scratch stores (volatile) which mwcc schedules differently (0/29 words) |
| `rel/rel_cefb4.cpp` | `fn_1_CEFB4` | 352 | 17.0 | effect update: same fn_1_CDD90/fn_1_CE744 choice on +0x38, the same flag logic (state 3 with +0x5D clear or +0x38 clear, forced 0 unless +0x4C->+0x1E is 1), the same fn_1_106270 vector call and the fn_1_1061B0 handle creation through vtable +0x1C; register colouring differs (15/88 words) |
| `rel/rel_c0604.cpp` | `fn_1_C0604` | 212 | 91.0 | effect tick: same frame-delta add, same gate (flag 2 / +0x8B0 == -1 / +0x98), same fn_1_BFE84, fn_1_C009C, fn_1_60F44(bit 10) and fn_1_BF104 loop, +0x9C clear; only the surrounding register moves differ |
| `rel/rel_c0604.cpp` | `fn_1_C06D8` | 144 | 91.0 | entry reset: same field stores in retail's order (words, rodata floats, -1 pair, zero pair, two bytes) and the final id from lbl_1_bss_1330C->+0x24 + index*0x64; eight words differ in store scheduling (81/89 words for the unit) |
| `rel/rel_c009c.cpp` | `fn_1_C009C` | 1384 | 60.0 | effect state update: same four lazy globals, flag-0x10 branch, fn_1_6C5CC/fn_1_6C43C handle calls, the 12- and 7-argument fn_1_1031B8 registrations, fn_1_1035B0, fn_1_1032D0, the +0x18 fade clamp/toggle, the off-path release and the fn_800AD840 lerp into both +0xEC blocks with fn_1_184708; every call's arguments match, register colouring and the branch layout differ (6/346 words) |
| `rel/rel_cee98.cpp` | `fn_1_CEE98` | 284 | 7.0 | effect resource creation: same +0x40/+0x24 gate, the kind-to-descriptor selection (2..4, 5..7, 8..0xA, 0xB..0xD at +0x1CC/+0x1E0/+0x1F4/+0x208), fn_1_68E30(pool, desc, 1), the +0x60 clear, fn_1_CC46C(self, handle, 0), the zero vector through fn_1_6C33C, fn_1_6C43C(1) and the 0x3E8 timer; the kind tests are laid out differently (5/71 words) |
| `rel/rel_cbbd4.cpp` | `fn_1_CBBD4` | 256 | 3.0 | item activation wrapper: same fn_1_CB7CC forward, fn_1_20A68 notify, lazy +0x3B0/+0x3B8 seeds, fn_1_94390(a+0x78, fn_1_CAD14, self, three floats) and fn_1_579A8 on state 2/3; register colouring and the two guards are laid out differently (2/64 words) |
| `rel/rel_59fb8.cpp` | `fn_1_59FE8` | 964 | 96.3 | field-by-field object copy written as the exact retail load/store order; mwcc schedules the 240 loads and stores differently (fn_1_59FB8 in the same unit matches 100 %) |
| `rel/rel_5a77c.cpp` | `fn_1_5A77C` | 180 | 94.0 | same global read, `fn_1_4ED20` call, busy check and the two state stores; mwcc lays the short-circuit and the repeated float compare out with a different branch structure |
| `rel/rel_5a978.cpp` | `fn_1_5A978` | 208 | 85.5 | same id tracking at +0xC98/+0xC94, event call and published id; register colouring and branch layout differ |
| `rel/rel_5fda8.cpp` | `fn_1_5FDA8` | 212 | 65.2 | same case mapping (read from the retail jump-table relocations) and returned `lbl_1_data_B318` offsets; mwcc lays the two chained switches out differently |
| `rel/rel_5fda8.cpp` | `fn_1_5FE7C` | 112 | 65.4 | same max/percent-10 computation and +0x908/+0x90C/+0x910 stores; mwcc strength-reduces the signed modulo differently |
| `rel/rel_5d5a8.cpp` | `fn_1_5D5A8` | 288 | 88.9 | same enum switch (case table from the retail jump-table relocations), visibility flag, widget hide and four updater calls; mwcc lays the switch and the flag tests out differently |
| `rel/rel_10267c.cpp` | `fn_1_10267C` | 208 | 85.1 | ring-buffer opcode dispatch (four handlers, modulo index); same switch and calls, GC/2.7 colours the queue fields differently |
| `rel/rel_12f91c.cpp` | `fn_1_12F91C` | 88 | 64.1 | nine-argument registrar call from the global registry; retail materialises the argument block from globals, GC/2.7 loads each argument in place |
| `rel/rel_13717c.cpp` | `fn_1_13717C` | 128 | 83.1 | allocator helper: vtable slot `+0x1C` for 0x34 bytes, class vtable install, seven words cleared; same slot and stores, register allocation differs |
| `rel/rel_1380c0.cpp` | `fn_1_1380C0` | 136 | 84.1 | the 0x38-byte variant of `fn_1_13717C`; same reason |
| `rel/rel_176610.cpp` | `fn_1_176610` | 140 | 58.4 | destructor chain with three vtable writes at `+0x1C` and a conditional free; retail keeps the member address in a register across the writes, GC/2.7 rematerialises it |
| `rel/rel_213d9c.cpp` | `fn_1_213D9C` | 108 | 100.0 | guarded flag update; every instruction equal to retail, kept Equivalent with the unit |
| `rel/rel_2526b8.cpp` | `fn_1_2526B8` | 148 | 79.1 | base-16 rolling string hash with 28-bit fold, modulo and compare; same operations, GC/2.7 schedules the fold differently |
| `rel/rel_258aa8.cpp` | `fn_1_258AA8` | 172 | 50.0 | small constructor with one 4-byte refcount allocation; retail keeps a full EH cleanup epilogue that GC/2.7 does not emit for the same source |
| `rel/rel_246cc.cpp` | `fn_1_246CC` | 240 | 100.0 | mode-gated transform chain and cached float; every instruction equal to retail, kept Equivalent with the unit |
| `rel/rel_2ac15c.cpp` | `fn_1_2AC15C` | 252 | 61.5 | fractional-accumulator normalisation (floor/ceil by range) then per-element call; same operations, float register allocation differs |
| `rel/rel_7a80.cpp` | `fn_1_7A80` | 236 | 87.1 | object attach through `fn_1_13B96C`, manager slot `+0xB4`, link and release; same calls and vtable offsets, two words differ |
| `rel/rel_1058fc.cpp` | `fn_1_1058FC` | 208 | 91.7 | pool teardown: release the owned object, walk the array backwards, clear; same slots and loop, two words differ in the loop bookkeeping |
| `rel/rel_1b8878.cpp` | `fn_1_1B8878` | 208 | 69.8 | global teardown: singleton release through `+0x388` vtable and payload slot `+0x2C`, pool return, four fields cleared; same calls, GC/2.7 colours the chain differently |
| `rel/rel_5a3ac.cpp` | `fn_1_5A3AC` | 976 | n/a | per-frame HUD update: speed easing to the class table value, two transform submissions through fn_1_6C40C slots and the item timer; same offsets, calls and arguments, scalar float C (headless worker: objdiff TUI unavailable, score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B378` | 1056 | n/a | steering lean: mode-group switch, busy check, clamped lean ease and the two quaternion submissions; same calls and offsets (headless worker: score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B798` | 416 | n/a | ready predicate: twelve scene-flag early-outs, override pair, speed cap and the widget-id test; same tests in retail order (headless worker: score not measured) |
| `rel/rel_5a830.cpp` | `fn_1_5A830` | 328 | 98.8 | player-list search for a node whose object (+0x14 == 0xE) has the local player's u16 id and a set +0x72 byte; the iterator sentinel and bucket filter follow retail (headless worker: score not measured) |
| `rel/rel_5b938.cpp` | `fn_1_5B938` | 972 | n/a | item-box open/close animation: lazy static vectors in lbl_1_bss_13AE8, timer drive, fn_800AD840 scale interpolation and fn_1_184708 submission to two widgets (headless worker: score not measured) |
| `rel/rel_5d324.cpp` | `fn_1_5D324` | 644 | n/a | creates/releases the two item icon objects at +0x50/+0x54 and syncs their widget state from scene flags and speed; same fn_1_68E30 ids and state calls (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5FB4C` | 908 | n/a | speed slots: clamped speed factor and the eight fn_1_106270 enables keyed on scene->0x2C (fn_1_106270 takes only object and enable; the extra argument registers retail leaves set are caller leftovers) (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5F8B8` | 660 | n/a | speed-class icon: mode-to-slot mapping from the retail jump table, class/state dispatch to the lbl_1_data_B318 icon strings and the fn_1_1031B8 submit (headless worker: score not measured) |
| `rel/rel_d7e7c.cpp` | `fn_1_D7E7C` | 440 | 8.8 | proximity/aim refresh over the lbl_1_bss_967C iterator: same filter, fn_1_13AFBC call (self+0x10, out, item vector, item+0x78->0x5C, vector in f2..f5) and vtable+0x28 dispatch; mwcc inlines the iterator and colours it all differently (16/181 words) |
| `rel/rel_d7e7c.cpp` | `fn_1_D8034` | 284 | n/a | same iterator filter, sets +0x60 on each entry, then clears +0x14/+0x18/+0x1C/+0x20; the loop body is two words and the score is dominated by the shared inlined iterator |
| `rel/rel_e30ac.cpp` | `fn_1_E30AC` | 884 | 6.3 | effect-buffer flush: same three fn_800D84A4 descriptors, vtable 0x60/0x64 pairs, byte-lane fade, per-block/element vertex/index/table writes and 0x108 cursor wrap; the object is only 20 bytes shorter, but mwcc orders the buffer preparation and the block loop differently (unit score 27/430 words) |
| `rel/rel_e30ac.cpp` | `fn_1_E3420` | 836 | 6.3 | particle spawn: same fn_1_59F14 / fn_800AD76C / fn_1_59F14 / fn_800A8D9C calls with the same arguments, the same length gate, item flag test, count bumps and position/rotation split; the inlined sqrt Newton sequence uses local statics instead of the retail rodata constants (unit score) |
| `rel/rel_c26bc.cpp` | `fn_1_C26BC` | 380 | ~2 | position pull-back: same length normalisation, manager +0x4E4 step scale, 1/len scale, step-versus-vector restore choice and subtraction from +0x14/+0x18/+0x1C; mwcc schedules the int-to-float conversion after the length block and its sqrt inline adds a sign test retail does not have (2/123 words) |
| `rel/rel_c26bc.cpp` | `fn_1_C2838` | 112 | ~2 | descriptor copy: same +8/+0xC/+0x68/+0x80/+0x84 stores and the fn_1_53774 non-zero flag at +0x20; register colouring differs (unit score) |
| `rel/rel_d546c.cpp` | `fn_1_D546C` | 808 | 8.9 | per-entry item update: same init calls (fn_1_D78D0, fn_1_D6B20), same iterator/filter, the +0x38 bit-2 aim call through vtable 0x40 and the per-kind switch (0x24..0x28, default) with the rodata limit, manager +0x50 offset and vtable 0x44 dispatch; register colouring and the entry tests are scheduled differently (18/202 words) |
| `rel/rel_cd800.cpp` | `fn_1_CD800` | 116 | 0.0 | vector-to-matrix helper: same four output floats and the three repeated vector rows with the negated w in the last row; retail also stores the uninitialised frame word at +0x14 into row 1 column 3 (undefined), here written as 0, and keeps the dead scratch stores (volatile) which mwcc schedules differently (0/29 words) |
| `rel/rel_cefb4.cpp` | `fn_1_CEFB4` | 352 | 17.0 | effect update: same fn_1_CDD90/fn_1_CE744 choice on +0x38, the same flag logic (state 3 with +0x5D clear or +0x38 clear, forced 0 unless +0x4C->+0x1E is 1), the same fn_1_106270 vector call and the fn_1_1061B0 handle creation through vtable +0x1C; register colouring differs (15/88 words) |
| `rel/rel_c0604.cpp` | `fn_1_C0604` | 212 | 91.0 | effect tick: same frame-delta add, same gate (flag 2 / +0x8B0 == -1 / +0x98), same fn_1_BFE84, fn_1_C009C, fn_1_60F44(bit 10) and fn_1_BF104 loop, +0x9C clear; only the surrounding register moves differ |
| `rel/rel_c0604.cpp` | `fn_1_C06D8` | 144 | 91.0 | entry reset: same field stores in retail's order (words, rodata floats, -1 pair, zero pair, two bytes) and the final id from lbl_1_bss_1330C->+0x24 + index*0x64; eight words differ in store scheduling (81/89 words for the unit) |
| `rel/rel_c009c.cpp` | `fn_1_C009C` | 1384 | 60.0 | effect state update: same four lazy globals, flag-0x10 branch, fn_1_6C5CC/fn_1_6C43C handle calls, the 12- and 7-argument fn_1_1031B8 registrations, fn_1_1035B0, fn_1_1032D0, the +0x18 fade clamp/toggle, the off-path release and the fn_800AD840 lerp into both +0xEC blocks with fn_1_184708; every call's arguments match, register colouring and the branch layout differ (6/346 words) |
| `rel/rel_cee98.cpp` | `fn_1_CEE98` | 284 | 7.0 | effect resource creation: same +0x40/+0x24 gate, the kind-to-descriptor selection (2..4, 5..7, 8..0xA, 0xB..0xD at +0x1CC/+0x1E0/+0x1F4/+0x208), fn_1_68E30(pool, desc, 1), the +0x60 clear, fn_1_CC46C(self, handle, 0), the zero vector through fn_1_6C33C, fn_1_6C43C(1) and the 0x3E8 timer; the kind tests are laid out differently (5/71 words) |
| `rel/rel_cbbd4.cpp` | `fn_1_CBBD4` | 256 | 3.0 | item activation wrapper: same fn_1_CB7CC forward, fn_1_20A68 notify, lazy +0x3B0/+0x3B8 seeds, fn_1_94390(a+0x78, fn_1_CAD14, self, three floats) and fn_1_579A8 on state 2/3; register colouring and the two guards are laid out differently (2/64 words) |
| `rel/rel_7cd8.cpp` | `fn_1_7CD8` | 708 | 77.9 | resource-loader step: entry through `fn_1_13B96C`, payload via vtable +0x3C, pool handle from `lbl_1_bss_730+0x54`, then buffer/holder build, link and release; every call argument, vtable slot and field offset traced, GC/2.7 colours and schedules all registers differently (word match 4/177, 4 bytes longer) |
| `rel/rel_7cd8.cpp` | `fn_1_7F9C` | 340 | 76.6 | the same loader step without the 0x20C buffer: payload, handle, `fn_1_13C8AC`, release, holder create and publish; same calls and slots, register allocation differs (word match 4/85) |
| `rel/rel_7cd8.cpp` | `fn_1_80F0` | 276 | 85.1 | the same loader step publishing `fn_1_17A134(holder, mgr, handle, payload)`; same calls and slots, register allocation differs (word match 4/69) |
| `rel/rel_7cd8.cpp` | `fn_1_8204` | 288 | 85.8 | the same loader step through the `lbl_1_bss_730+0x80` vtable (+0xB4 create, +0xE4 release after `fn_1_1B9840`); same calls and slots, register allocation differs (word match 5/72) |
| `rel/rel_7cd8.cpp` | `fn_1_8324` | 224 | 86.6 | the same loader step through the self+0x44 vtable +0xB8 with a 0x20 size argument; same calls and slots, register allocation differs (word match 4/56) |
| `rel/rel_7cd8.cpp` | `fn_1_8404` | 220 | 86.4 | the same loader step through the self+0x44 vtable +0xB4; same calls and slots, register allocation differs (word match 4/55) |
| `rel/rel_7cd8.cpp` | `fn_1_84E0` | 300 | 65.7 | name-to-id matcher: eight `strstr` tests against `lbl_1_data_D58+0xC70..+0xCB0` returning 1..9 (the last pair shares one branch); the table order is exact, GC/2.7 expands each test with different registers and a longer sequence (word match 6/75, 0x30 longer) |
| `rel/rel_7cd8.cpp` | `fn_1_860C` | 224 | 94.6 | deferred-callback sweep over the 0xFA entries of 0x60 bytes: run every pending one (kind != 9, state 3) through `fn_1_13A368` into a 0x40-byte buffer with its argument, then report whether any entry is free (kind != 9, state 0); only the two loop counters differ |
| `rel/rel_6b550.cpp` | `fn_1_6B550` | 244 | 1.6 | builds the two resource paths "chars/%s" and "karts/%s" from the character/kart ids and hands them to `fn_1_68BBC` with the names "player"/"kart" (kind 2, +0x18/+0x10 biases); every call and string offset traced, GC/2.7 uses a shorter frame and different registers (word match 1/61) |
| `rel/rel_17d24.cpp` | `fn_1_17D24` | 280 | 0.0 | quaternion rotate of a vector, scalar factor (2w^2-1): retail keeps a 16-byte-aligned frame for the paired-single FPR saves and schedules the FMA chain tightly; the port's plain float version has a normal frame and different registers. Retail also stores an uninitialised FPR into v[3], the port writes 1.0f |
| `rel/rel_17d24.cpp` | `fn_1_17E3C` | 260 | 0.0 | the same rotation into an output vector; same frame/FMA-schedule difference and the same uninitialised w store (port writes 1.0f) |
| `rel/rel_5a3ac.cpp` | `fn_1_5A3AC` | 976 | n/a | per-frame HUD update: speed easing to the class table value, two transform submissions through fn_1_6C40C slots and the item timer; same offsets, calls and arguments, scalar float C (headless worker: objdiff TUI unavailable, score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B378` | 1056 | n/a | steering lean: mode-group switch, busy check, clamped lean ease and the two quaternion submissions; same calls and offsets (headless worker: score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B798` | 416 | n/a | ready predicate: twelve scene-flag early-outs, override pair, speed cap and the widget-id test; same tests in retail order (headless worker: score not measured) |
| `rel/rel_5a830.cpp` | `fn_1_5A830` | 328 | 98.8 | player-list search for a node whose object (+0x14 == 0xE) has the local player's u16 id and a set +0x72 byte; the iterator sentinel and bucket filter follow retail (headless worker: score not measured) |
| `rel/rel_5b938.cpp` | `fn_1_5B938` | 972 | n/a | item-box open/close animation: lazy static vectors in lbl_1_bss_13AE8, timer drive, fn_800AD840 scale interpolation and fn_1_184708 submission to two widgets (headless worker: score not measured) |
| `rel/rel_5d324.cpp` | `fn_1_5D324` | 644 | n/a | creates/releases the two item icon objects at +0x50/+0x54 and syncs their widget state from scene flags and speed; same fn_1_68E30 ids and state calls (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5FB4C` | 908 | n/a | speed slots: clamped speed factor and the eight fn_1_106270 enables keyed on scene->0x2C (fn_1_106270 takes only object and enable; the extra argument registers retail leaves set are caller leftovers) (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5F8B8` | 660 | n/a | speed-class icon: mode-to-slot mapping from the retail jump table, class/state dispatch to the lbl_1_data_B318 icon strings and the fn_1_1031B8 submit (headless worker: score not measured) |
| `rel/rel_238660.cpp` | `fn_1_238660` | 296 | 54.6 | buffered writer: same ring-buffer copy/flush loop and vtable +0xC flush; GC/2.7 keeps the stream and count in different callee-saved registers and lays the loop out differently |
| `rel/rel_238660.cpp` | `fn_1_238788` | 296 | 53.3 | buffered reader: mirror of the writer with the vtable +0x10 refill; same register-colouring difference |
| `rel/rel_278378.cpp` | `fn_1_278378` | 32 | 22.5 | range object init: same five stores (two clears, the byte, the self+4 pointer); GC/2.7 orders the address computation differently, everything else identical |
| `rel/rel_1795ac.cpp` | `fn_1_1795AC` | 132 | 90.1 | holder constructor: same vtable +0x1C allocation of 0x18, fn_1_17927C wrap and fn_1_17946C init; GC/2.7 colours the manager and the object in swapped registers |
| `rel/rel_247bc.cpp` | `fn_1_247BC` | 64 | 99.4 | vtable +0x3C float into +0x9C: same call and store, one word differs in the argument copy |
| `rel/rel_247bc.cpp` | `fn_1_247FC` | 40 | 100.0 | unsigned `>=` as a byte: every word matches; the unit is equivalent because of its sibling |
| `rel/rel_4e498.cpp` | `fn_1_4E498` | 52 | 68.8 | forwarder to fn_1_4E4CC with the argument's +4 word: same call and arguments, GC/2.7 colours the saved self differently |
| `rel/rel_59cfc.cpp` | `fn_1_59CFC` | 92 | 40.6 | id-to-string switch over lbl_1_data_B318: same targets, GC/2.7 emits the compare tree in another order |

### Twin-group equivalents, round 3, second batch (2026-12-11, n1-tools)

Eight more exact twin groups, 19 units, same generation and checks as the
batch above (`nm -u` equals each retail object's undefined set plus only
`_savegpr_*`/`_restgpr_*`; both retail hashes green).

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_201874.cpp` and 4 more units | `fn_1_201874`, `fn_1_202EC0`, `fn_1_206540`, `fn_1_208E34`, `fn_1_209350` (the group's sixth copy is matched in rel_1f6de4) | 100 each | 100.0 | static initializer: three vtable words into one object, its +4/+8 words set to 1 and registration with a destructor and a node; the .ctors word is emitted by the unit's own ctor_ref, so the object's fuzzy score is 100 but the unit stays Equivalent for the .ctors/.bss ownership |
| `rel/equiv_25afd4.cpp` and 1 more unit | `fn_1_25AFD4`, `fn_1_2A1DE0` | 336 each | 72.3 | list-node insert: length_error message when the owner count is past -2, 0x14-byte node from fn_1_236CD0(0x14, 0xE), two words of the caller's value at node+0xC, node+8 = out | (node+8 & 1), link into out[0]/out[1] by the first byte flag, count bump, fn_1_23B41C(node, owner+4), optional owner+0xC store; returns the node; stack-address scratch stores at +0x20/+0x38 reproduced with local addresses, mwcc schedules differently |
| `rel/equiv_19dee0.cpp` and 1 more unit | `fn_1_19DEE0`, `fn_1_19E230` | 320 each | 80.5 | create-then-destroy factory: 0x34-byte allocation, base ctor, five vtable stores with clears of +0x2C/+0x30, field read at o + (*global)->0x390, reverse vtable stores, two refcount releases and delete |
| `rel/equiv_1961d8.cpp` and 1 more unit | `fn_1_1961D8`, `fn_1_20A018` | 300 each | 83.6 | create-then-destroy factory: 0x18-byte allocation, base ctor, three vtable stores with clears of +8/+0x14, field read at o + (*global)->0x390, reverse vtable stores, refcount release of +0x14, string release of +8 and delete |
| `rel/equiv_25057c.cpp` and 1 more unit | `fn_1_25057C`, `fn_1_254464` | 268 each | 88.2 | unique insert into an ordered tree with a two-word key: same walk, inlined key compare, left/leftmost flags and insert call; register allocation and flag order differ |
| `rel/equiv_1503f4.cpp` and 1 more unit | `fn_1_1503F4`, `fn_1_16296C` | 268 each | 90.2 | mode-select node builder: +0x34 == 0x12 gives counter 0xA and one vtable, otherwise counter 9 and another; the 0x10-byte node from the allocator vtable +0x1C gets allocator, ${s1}, middle object, counter and ${s2}, lands at mid+0x10; returns 1 |
| `rel/equiv_27a72c.cpp` and 1 more unit | `fn_1_27A72C`, `fn_1_27A804` | 216 each | 69.1 | selection sort over 0x18-byte elements, descending by the key at each element's word 0: n-1 passes scanning for the largest and moving it to the front; the move copies only words 0/8/0xC/0x10 (retail loads three doubles and stores their high words), skipped when already in front; no symbol references |
| `rel/equiv_268bfc.cpp` and 1 more unit | `fn_1_268BFC`, `fn_1_268DA4` | 216 each | 68.3 | destructor: ${s1} install, +0x30 member teardown through ${s2} when +0x34 is set, +0x24 container through ${s3}(..., 0), +8 sub-object through ${s4}(..., -1), ${s5} install, and a positive short flag deletes through ${s6}(self, self+4, 0xD); returns self |
| `rel/rel_5aa48.cpp` | `fn_1_5AA48` | 1192 | 49.9 | same field copies, speed factor, quaternion rotation, projection and fn_1_5B180 call; the float expression tree is scheduled differently and retail's 16-byte aligned frame uses a stwux prologue |
| `rel/rel_5bd04.cpp` | `fn_1_5BD04` | 2552 | 74.8 | same state-machine dispatch, mode-to-slot switch tables, timer block and widget calls; mwcc lays the chained switches out differently |
| `rel/rel_5bd04.cpp` | `fn_1_5C6FC` | 908 | 76.4 | same mode mapping and widget enable/disable calls with fn_1_6C3DC/widget arguments; branch layout differs |
| `rel/rel_5bd04.cpp` | `fn_1_5CA88` | 868 | 43.3 | same lean accumulator, quaternion reads through the one-argument fn_1_6C4B4 and the three vector writes; mwcc colours the float temporaries differently |
| `rel/rel_5bd04.cpp` | `fn_1_5CDEC` | 1336 | 86.1 | same widget-state priority chain and fn_1_4EDD8 fraction test; branch layout differs |
| `rel/rel_5feec.cpp` | `fn_1_5FEEC` | 324 | 69.0 | same normalized direction and three pointer outputs; float temporaries coloured differently |
| `rel/rel_5feec.cpp` | `fn_1_60030` | 220 | 100.0 | same three helper calls with the millisecond delta from lbl_1_bss_84C0; matches |
| `rel/rel_5feec.cpp` | `fn_1_6010C` | 888 | 80.7 | same item-box scan, enable decision and fn_1_E3420 target choice; the iterator is the matched fn_1_57228 idiom, register allocation differs |
| `rel/rel_5feec.cpp` | `fn_1_60484` | 588 | 91.3 | same state reset and widget clears at +0x38/+0x40/+0x3C; register allocation only |
| `rel/rel_5feec.cpp` | `fn_1_606D0` | 1436 | 63.3 | same two-widget lean update with the 0.5 threshold hysteresis; the paired-single vector code is written as scalar C |
| `rel/rel_5feec.cpp` | `fn_1_60C6C` | 728 | 54.5 | same lean fraction and fn_1_1DE3EC submit; the widget direction mix is scheduled differently |
| `rel/rel_1a12e4.cpp` | `fn_1_1A12E4` | 268 | 89.3 | holder destructor: same vtable installs, element walk with `fn_1_1A0F44` and kind switch; the inlined double null test and the `_savegpr_28` frame shape differ |
| `rel/rel_1ca3d4.cpp` | `fn_1_1CA3D4` | 236 | 98.8 | container destructor: same release loops and `fn_1_1CB97C`/`fn_1_1CC97C` destroys; the element pointer is reloaded once more than retail |
| `rel/rel_1d4600.cpp` | `fn_1_1D4600` | 104 | 70.9 | boot helper: same `fn_1_136A10` fetch, vtable +0x2C call and three-word clear; the vtable call is a C function pointer instead of retail's `mtctr` sequence |
| `rel/rel_59b08.cpp` | `fn_1_59B08` | 88 | 12.3 | index-to-mode map: same 27-entry result table (read from the retail jump table), written as a byte array instead of code-label jump table entries |
| `rel/rel_106ec.cpp` | `fn_1_106EC` | 80 | 23.7 | per-index float store with the 0.99 clamp: same two stores and table base; GC/2.7 folds the address computation before the branch where retail repeats it in both arms |
| `rel/rel_5a3ac.cpp` | `fn_1_5A3AC` | 976 | n/a | per-frame HUD update: speed easing to the class table value, two transform submissions through fn_1_6C40C slots and the item timer; same offsets, calls and arguments, scalar float C (headless worker: objdiff TUI unavailable, score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B378` | 1056 | n/a | steering lean: mode-group switch, busy check, clamped lean ease and the two quaternion submissions; same calls and offsets (headless worker: score not measured) |
| `rel/rel_5b378.cpp` | `fn_1_5B798` | 416 | n/a | ready predicate: twelve scene-flag early-outs, override pair, speed cap and the widget-id test; same tests in retail order (headless worker: score not measured) |
| `rel/rel_5a830.cpp` | `fn_1_5A830` | 328 | 98.8 | player-list search for a node whose object (+0x14 == 0xE) has the local player's u16 id and a set +0x72 byte; the iterator sentinel and bucket filter follow retail (headless worker: score not measured) |
| `rel/rel_5b938.cpp` | `fn_1_5B938` | 972 | n/a | item-box open/close animation: lazy static vectors in lbl_1_bss_13AE8, timer drive, fn_800AD840 scale interpolation and fn_1_184708 submission to two widgets (headless worker: score not measured) |
| `rel/rel_5d324.cpp` | `fn_1_5D324` | 644 | n/a | creates/releases the two item icon objects at +0x50/+0x54 and syncs their widget state from scene flags and speed; same fn_1_68E30 ids and state calls (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5FB4C` | 908 | n/a | speed slots: clamped speed factor and the eight fn_1_106270 enables keyed on scene->0x2C (fn_1_106270 takes only object and enable; the extra argument registers retail leaves set are caller leftovers) (headless worker: score not measured) |
| `rel/rel_5fb4c.cpp` | `fn_1_5F8B8` | 660 | n/a | speed-class icon: mode-to-slot mapping from the retail jump table, class/state dispatch to the lbl_1_data_B318 icon strings and the fn_1_1031B8 submit (headless worker: score not measured) |
| `rel/rel_238660.cpp` | `fn_1_238660` | 296 | 54.6 | buffered writer: same ring-buffer copy/flush loop and vtable +0xC flush; GC/2.7 keeps the stream and count in different callee-saved registers and lays the loop out differently |
| `rel/rel_238660.cpp` | `fn_1_238788` | 296 | 53.3 | buffered reader: mirror of the writer with the vtable +0x10 refill; same register-colouring difference |
| `rel/rel_278378.cpp` | `fn_1_278378` | 32 | 22.5 | range object init: same five stores (two clears, the byte, the self+4 pointer); GC/2.7 orders the address computation differently, everything else identical |
| `rel/rel_1795ac.cpp` | `fn_1_1795AC` | 132 | 90.1 | holder constructor: same vtable +0x1C allocation of 0x18, fn_1_17927C wrap and fn_1_17946C init; GC/2.7 colours the manager and the object in swapped registers |
| `rel/rel_4e498.cpp` | `fn_1_4E498` | 52 | 68.8 | forwarder to fn_1_4E4CC with the argument's +4 word: same call and arguments, GC/2.7 colours the saved self differently |
| `rel/rel_59cfc.cpp` | `fn_1_59CFC` | 92 | 40.6 | id-to-string switch over lbl_1_data_B318: same targets, GC/2.7 emits the compare tree in another order |
| `rel/equiv_14dc7c.cpp` and 1 more unit | `fn_1_14DC7C`, `fn_1_15C770` | 212 each | 94.5 | node builder: zero self->8->8->0x4C, allocate 0x10 through vtable +0x1C of self->0, fill the node (owner, three vtable stores at +4, self->8 at +8, zero at +0xC), install at self->8->0x10; returns 0x1A when inner+0x14 and inner+0x68->8 are set, else 0x1E |
| `rel/equiv_14dd50.cpp` and 1 more unit | `fn_1_14DD50`, `fn_1_15C844` | 196 each | 94.1 | node builder without the leading clear: allocate 0x10 through vtable +0x1C of self->0, fill the node (owner, three vtable stores at +4, self->8 at +8, 1 at +0xC), install at self->8->0x10; returns 0x1B when inner+0x14 and inner+0x68->8 are set, else 0x1F |
| `rel/rel_ccacc.cpp` | `fn_1_CCACC` | 3380 | 78.0 | per-frame weapon update: filtered list walks, item-icon animation switch, warp-pad state machine and bar/cooldown easing; same call targets, offsets and arguments as retail (the distance block drops the dead direction normalisation and keeps sqrtf) (headless worker: score not measured) |
| `rel/rel_cdd90.cpp` | `fn_1_CDD90` | 2484 | n/a | weapon HUD state machine: icon creation, item selection, distance thresholds and the two icon widgets driven by the mount state; same calls and offsets, retail's dead direction normalisation replaced by sqrtf (headless worker: score not measured) |
| `rel/rel_cdd90.cpp` | `fn_1_CE744` | 1876 | n/a | item icon set rebuild: five icon handles at +0x28, ref-counted releases, per-kind icon slot mapping and the +0x30 icon teardown, ending in fn_1_CCACC (headless worker: score not measured) |
| `rel/rel_21c18.cpp` | `fn_1_21C18` | 80 | 85.0 | input-state reset: same state-byte/argument branch and fn_1_20DC4 forwarder; the else branch's dead float arguments are kept to mirror retail's loads (unit score) |
| `rel/rel_21dfc.cpp` | `fn_1_21DFC` | 124 | 83.3 | controller manager query: same 0x2C slot loop and all-ok accumulator; register colouring differs (unit score) |
| `rel/rel_21dfc.cpp` | `fn_1_21E78` | 184 | 83.3 | running max over slot 0x30, including retail's second call when the maximum wins; float compare schedule differs (unit score) |
| `rel/rel_21dfc.cpp` | `fn_1_21F30` | 160 | 83.3 | 64-bit slot sum returned in r3/r4 without carry propagation, mirrored with two u32 sums (unit score) |
| `rel/rel_21dfc.cpp` | `fn_1_21FD0` | 48 | 83.3 | single slot 0x38 call on the first interface; register choice only (unit score) |
| `rel/rel_21728.cpp` | `fn_1_21728` | 180 | 83.4 | per-slot id walk counting the two fn_1_215AC results; both counters returned packed in u64 (unit score) |
| `rel/rel_21728.cpp` | `fn_1_21870` | 112 | 83.4 | best float at +0x154 entry field over the +0x158 id list, -1 when empty; register colouring differs (unit score) |
| `rel/rel_21728.cpp` | `fn_1_218E0` | 84 | 83.4 | constructor storing both class tables in retail order, the byte at +4 and the +0x14 init; register choice only (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_23720` | 136 | 65.5 | zero case forwards self and the slot index to fn_1_23810 (m2c dropped them), else fills the stack block and starts the handle (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_237A8` | 40 | 65.5 | guarded slot field stores; same offsets (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_23810` | 64 | 65.5 | guarded handle stop and clear; same offsets (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_23850` | 36 | 65.5 | guarded two-byte store; same offsets (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_23874` | 84 | 65.5 | stack parameter block: byte/word/halfword layout at 0,4,0xC,0xE,0x10,0x12,0x14 with the fctiwz of 255*f (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_238C8` | 352 | 65.5 | two handle blocks with the one-time guards at bss+0x550..0x56C and the fn_80082ED0/fn_8008306C/fn_80082D10 calls; block fields mirror the retail stack stores (unit score) |
| `rel/rel_236d8.cpp` | `fn_1_23A28` | 44 | 65.5 | flag store and +0x159 init call; register choice only (unit score) |
| `rel/rel_24224.cpp` | `fn_1_24224` | 56 | 70.8 | arena registration of the 0x23C28 callback; same four arguments (unit score) |
| `rel/rel_24224.cpp` | `fn_1_2425C` | 324 | 70.8 | channel table build: while 8 groups, per-entry xyz stores from fn_1_1798B0, closing vtable 0x2C call, global enable; the group counter advances only on a zero (unit score) |
| `rel/rel_24224.cpp` | `fn_1_243A0` | 600 | 70.8 | per-frame channel advance: 0x10-byte entries, 0x94-byte group tables, timer decay, position wrap and max tracking, final vtable 0x24 submit; float compare schedule differs (unit score) |
| `rel/rel_24224.cpp` | `fn_1_245F8` | 84 | 70.8 | clears the 8 entries' byte at 0x1C+0x10*i then fn_1_24688; returns self (unit score) |
| `rel/rel_26ec8.cpp` | `fn_1_26EC8` | 696 | 81.5 | pad slots and active-list sweep with the fn_1_26B3C/fn_1_269A0/fn_1_269AC iterator, filter mask and -1/byte exits, vtable 0x10/0x14 calls; register colouring differs (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_247BC` | 64 | 75.8 | vtable 0x3C result stored at +0x9C; register choice only (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_247FC` | 40 | 75.8 | unsigned compare of the global +0x194 against the argument +0x14; register choice only (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24824` | 308 | 75.8 | speed-source select, one-time guard, <=0/>=-threshold pair, bit-7 flag test and widget sum with max; the fcmpo/cror pairs written as plain C (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24958` | 460 | 84.9 | mode switch on the source +0x2C into the state field, then two guarded widget sums; same offsets and call-free body (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24B24` | 436 | 75.8 | mode clamp to 0xC and the guarded widget sum for a mode change; same offsets (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24CD8` | 432 | 75.8 | populates +8/+0xC from arg2+0x40, byte +1 edge detect and widget sum; the m2c-broken compare is the old/new +0xC pair from the asm (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24E88` | 320 | 75.8 | timer accumulate/reset with the magic-double u32->f32 conversion and two one-time guards, then the 0x30 slot test; same thresholds (unit score) |
| `rel/rel_247bc.cpp` | `fn_1_24FC8` | 288 | 75.8 | mode-dependent byte selects, gated flag combine and widget sum; same offsets (unit score) |
| `rel/rel_1a12e4.cpp` | `fn_1_1A12E4` | 268 | 89.3 | holder destructor: same vtable installs, element walk with `fn_1_1A0F44` and kind switch; the inlined double null test and the `_savegpr_28` frame shape differ |
| `rel/rel_1ca3d4.cpp` | `fn_1_1CA3D4` | 236 | 98.8 | container destructor: same release loops and `fn_1_1CB97C`/`fn_1_1CC97C` destroys; the element pointer is reloaded once more than retail |
| `rel/rel_1d4600.cpp` | `fn_1_1D4600` | 104 | 70.9 | boot helper: same `fn_1_136A10` fetch, vtable +0x2C call and three-word clear; the vtable call is a C function pointer instead of retail's `mtctr` sequence |
| `rel/rel_59b08.cpp` | `fn_1_59B08` | 88 | 12.3 | index-to-mode map: same 27-entry result table (read from the retail jump table), written as a byte array instead of code-label jump table entries |
| `rel/rel_106ec.cpp` | `fn_1_106EC` | 80 | 23.7 | per-index float store with the 0.99 clamp: same two stores and table base; GC/2.7 folds the address computation before the branch where retail repeats it in both arms |

### Weapons range equivalents (2026-12-11, n1-rel)

Hand units carved from auto units in the weapons/items range
0x0B8F44..0x0E3794. Every call argument was traced against the retail asm;
the undefined-symbol set of each source object equals its retail object's
(except the conversion constants and saved-register helpers noted per unit).
Scores are not measured (headless worker): the sweep word match is 0-9 words
per unit because the prologue/frame and register colouring differ.

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_bed94.cpp` | `fn_1_BED94` | 272 | 82.8 | item manager constructor: stores the three arguments, seeds +0x7C..+0xA0 and the five +0x2C slots, initialises the 5-slot container at +0x40 (fn_80007024 with fn_1_163A0, 0, 0xC, 5), takes the entry count from lbl_1_bss_1330C+0x28, allocates count*0x30 through the first argument's vtable +0x1C and resets the entries with fn_1_C06D8 (headless worker: score not measured) |
| `rel/rel_bed94.cpp` | `fn_1_BEEA4` | 608 | 80.2 | item manager teardown: per-entry handle and +0x1C/+0x20 widget-id release through the scene manager, entry storage freed through vtable +0x2C, the five +0x2C slots and +0x20/+0x24 released from lbl_1_bss_16CB0, +0x10 released through fn_1_104A24, the +0x88 block releases fn_1_106EC and +0x94, then the s16-flag free (headless worker: score not measured) |
| `rel/rel_bed94.cpp` | `fn_1_BF104` | 3284 | 34.1 | hot per-entry item update: create/update/release state machine on the kind object at entry+0 (vtable +0x48/+0x4C/+0x50/+0x54/+0x58/+0x5C/+0x60, flags +0x3C bit 0/1/2/3/4/0x10, +0x40/+0x44), the four inlined release blocks, the widget stream position/rotation (fn_1_6C33C/fn_1_6C3A8, quaternion from cos/sin with fn_1_BFDD8), the event registrations fn_1_1031B8/fn_1_1032D0 and the +0x9C/+0x1C/+0x20 tails (headless worker: score not measured) |
| `rel/rel_ba86c.cpp` | `fn_1_BA86C` | 1180 | n/a | item effect transform update: progress ratio from +0x90 against the manager's +0x4B8/+0x4BC, rotation quaternion from the kart matrix +0x70 and the +0x4C0/+0x4C8/+0x4D8 steering constants, fn_1_BAD08 matrix, fn_800A66FC/fn_800AAF98/fn_800A8D9C position apply, +0xA0.. integration and the +0xB4-driven +0x90 accelerate/damp clamp; the 0x1F4 timer decides done. Retail's xoris/2^52 conversions written as plain casts (headless worker: score not measured) |
| `rel/rel_d119c.cpp` | `fn_1_D119C` | 744 | n/a | item trail position integrator: damped spring from +0x50..+0x58 accelerations and +0x60..+0x68 velocities scaled by the +0x80 countdown fraction over 1000, quaternion rebuild from +0x20 through fn_1_D1484 and the fn_800A66FC/fn_800AAF98 matrix row pull-back scaled by delta*0.001*20, +0x84 countdown clamp (headless worker: score not measured) |
| `rel/rel_d2674.cpp` | `fn_1_D2674` | 672 | n/a | item effect spawn: +0x04 interface +0x30/+0x34 virtuals, event +0x04 +0x2C virtual with (+0xD8, 2, +0xD4), 90-degree X rotation and fn_1_5AF9C transform of the +0x60/+0x70 aggregate, 0x38-byte effect from lbl_1_bss_730+0x54 with four base vtables, position, fn_1_D25C8 output and +0x1C handle, fn_1_E0280 with the +0x220/+0x224 speed, then fn_1_1698D0 registration; every store and argument traced (headless worker: score not measured) |
| `rel/rel_c1f24.cpp` | `fn_1_C1F24` | 1944 | n/a | item descriptor bit-stream reader: 22-bit flag mask, parameter gate with 5- and 2-bit words, per-set-bit 1-bit flags plus the +0x10 byte, +0xC word and the +0x15 vector block (fn_1_AE61C manager vector + fn_1_28A70 stream vector into +0x14/+0x18/+0x1C); the inlined bit copier is written as a helper with the same low-bit-first semantics and the same no-consume overflow return (headless worker: score not measured) |
| `rel/rel_cd874.cpp` | `fn_1_CD874` | 472 | n/a | item count icon layout: two sprintf digits from count/10 and count%10, +0x20 widget position, three +0x40 icon handles created through fn_1_68E30 with the rodata string table and each registered with fn_1_CC46C; the middle icon is skipped for one-digit counts and the third shifts by rodata 0x15538 (headless worker: score not measured) |
| `rel/rel_cd874.cpp` | `fn_1_CDA4C` | 352 | n/a | item icon refresh: base fn_1_CC634, then the +0x18 id through fn_1_813A4 and the lbl_1_bss_1ED2C linear table scan (fn_8003D81C) into the +0x20 handle, or fn_1_CD874 when +0x38 is set; +0x14 = +0x18 and returns 1 (headless worker: score not measured) |
| `rel/rel_cd874.cpp` | `fn_1_CDBAC` | 484 | n/a | per-kind icon creation: kind-to-slot switch (1 -> 0, 2 -> 1, 3..5 -> 2, 6..0xF -> 3), the same table lookup into the +0x28 slot, fn_1_CC46C with slot+1; the +0x40 visible path creates slot 0 from lbl_1_data_11C74 once fn_1_7FF50 reaches 0xD (headless worker: score not measured) |
| `rel/rel_20bd5c.cpp` | `fn_1_20BD5C` | 104 | 75.4 | two-step predicate: byte helper fn_8012534C, then vtable +0x50 on the object at +0x28; same calls, slots and offsets (audit clean), the score gap is register choice and the return-value path |
| `rel/rel_16e020.cpp` | `fn_1_16E020` | 124 | 39.2 | list lookup by 16-bit id through the fn_1_16AFA4/fn_1_16AF98 iterator pair; same calls and offsets (audit clean), the score gap is the loop's register allocation and branch layout |
| `rel/rel_1edb3c.cpp` | `fn_1_1EDB3C` | 260 | 95.8 | lazy ref-counted adoption at +0x14, four slot pairs at +0x58/+0x68 and the vtable +0x60 tail; same calls, slots and offsets (audit clean), only the loop-increment schedule differs |
| `rel/rel_1f3f90.cpp` | `fn_1_1F3F90` | 280 | 65.8 | 64-bit fraction scaled by 0.001 and clamped, then fn_1_1F4828 and vtable +0x68; same calls, slots and offsets (audit clean). The three retail .rodata floats (0.001, 1000000, 0) are literals here, so mwcc pools them locally instead of referencing lbl_1_rodata_17480/84/88 |
| `rel/rel_1fa524.cpp` | `fn_1_1FA524` | 212 | 83.8 | two-list walk: vtable +0x9C per element of the first, fn_801362B8 result kept, fn_80136080 per element of the second; same calls, slots and offsets (audit clean), register colouring only |
| `rel/rel_2142d0.cpp` | `fn_1_2142D0` | 532 | 96.2 | state-machine tick: +0x18 retire, +0x14 poll through +0x54, +0x10 state mapping and +0x58 retire; same calls, slots and offsets (audit clean), one bit-op schedule differs |
| `rel/rel_172df4.cpp` | `fn_1_172DF4` | 748 | 83.8 | per-frame list drain with a millisecond budget (1000/+0x1C against the clock at +0x20): +0x4C manager refresh, inner iteration over +0xAC, per-entry time-slice or retire paths and the +0x38/+0x20/+0x24 budget stamp; same calls and offsets, the only audit delta is a dead r5 zero before fn_1_171868(cur, 0) (two-argument callee) |
| `rel/rel_1e4830.cpp` | `fn_1_1E4830` | 2328 | 82.5 | glyph-run emitter: same calls, vtable slots, metrics offsets and 6-vertex quad writes; alignment 1 right, 2 centred, anything else left; register allocation, frame layout and the cast helper differ, `lbl_1_rodata_17368/1736C` (0.0/0.5) are extern here |
| `rel/rel_1d6858.cpp` | `fn_1_1D6858` | 2292 | 66.1 | per-frame scene update: same calls, vtable slots, bss fields, pool appends and 4x4 copies; mwcc CSEs the `+0x388` index address and schedules the matrix copies differently |
| `rel/rel_1edc44.cpp` | `fn_1_1EDC44` | 2116 | 84.3 | render submission: same calls, pools, vtable slots and per-index fields; mwcc pools `100.0` and the int-to-float magic locally instead of referencing retail's `lbl_1_rodata_173E0/173E8` (audit delta 12) |
| `rel/rel_2282ac.cpp` | `fn_1_2282AC` | 1264 | 67.3 | two-phase scene-entry submission: same calls, pools, high-water marks and +0x1C callbacks; the pool lookup helper folds one `lwz 0x44` away (audit delta 1) |
| `rel/rel_21736c.cpp` | `fn_1_21736C` | 1824 | 82.0 | AX voice state machine: same calls (OSDisableInterrupts/OSRestoreInterrupts, MIXReleaseChannel, AXFreeVoice/AXAcquireVoice, fn_8016B458, AXSetVoiceSrcRatio, MIXSetInput/Pan/SPan, fn_827AA0), the +0x4C voice, +0x54 info and +0x50 ratio fields and the whole parameter-block copy; every offset traced (audit clean) |
| `rel/rel_1f5004.cpp` | `fn_1_1F5004` | 1892 | 61.9 | per-frame particle emitter: 8 random draws through the global object's +0x2C slot, three fn_1_13A57C sin/cos pairs, the rotated offsets and scale into the trail matrix at +0x74..+0x94, the per-iteration fn_1_1F444C decay loop and the threshold callback; same calls, slots and offsets (audit delta 2: mwcc pools the int-to-float magic double locally, and retail's +0x2C vtable load sits 16 instructions before mtctr so the audit does not pair it) |
| `rel/equiv_ebd24.cpp` | `fn_1_EBD24` | 1312 | 77.3 | HUD page panel: same calls, vtable slots (0x34 on +0, 0x2C/0x20 on +4), field offsets and page table; mwcc lays the 13-way state switch out as a local jump table and colours the temporaries differently |
| `rel/equiv_9a54c.cpp` | `fn_1_9A54C` | 1192 | 38.6 | kart separation: same filtered intrusive-list walk, pair selection (4 parameter structs from +0x28/38/48/58 by the +0x38 flags) and perpendicular push; the reciprocal-sqrt refinement is written as sqrtf from `fake_tgmath.h` (same frsqrte + 3 Newton steps), so the constant pool and the dead Vec4 w lanes differ while the math is the same |
| `rel/equiv_fb8b4.cpp` | `fn_1_FB8B4` | 2008 | 71.3 | HUD counter panel animation: same calls, vtable slots (0x20/0x2C on +0x20/+0x24 objects whose vtable is at +4), field offsets and vector updates; mwcc schedules the float temporaries differently (unit score) |
| `rel/equiv_fb8b4.cpp` | `fn_1_FC08C` | 148 | 71.3 | HUD element destructor: same vtable installs (lbl_1_data_14D88 then lbl_1_data_13500) and +0x24 virtual releases, the conditional fn_80006E00 delete helper on a positive s16 flag (unit score) |
| `rel/equiv_8bc78.cpp` | `fn_1_8BC78` | 2580 | 62.2 | kart physics update: same calls (fn_1_2E9D8, fn_1_8CA08, fn_1_8D224, the four fn_1_8D* sub-updates, fn_1_232BAC with its two vectors, fn_1_197278, fn_1_92BC4, the member-pointer state tick via __ptmf_test/__ptmf_scall), field offsets and float integration; mwcc schedules the normalisation and the fused multiplies differently |
| `rel/equiv_9f420.cpp` | `fn_1_9F420` | 1292 | 77.0 | split timing entry update: same calls (fn_1_197F88/197A2C/197758/1979B0/1978E4/197AA4, fn_1_80334, fn_1_9FAF8, fn_1_91FA8, fn_1_9F92C), field offsets and int-to-float timer integration; only the loop shape and register colouring differ |
| `rel/equiv_111718.cpp` | `fn_1_111718` | 3628 | 56.0 | HUD gauge state machine (7 states): same calls, vtable slot 0x34, field offsets, state transitions and matrix normalisation with sqrtf from `fake_tgmath.h`; mwcc schedules the matrix temporaries and float compares differently |
| `rel/rel_1e7d9c.cpp` | `fn_1_1E7D9C` | 180 | 70.4 | same calls, vtable slots and field offsets; retail stores the zero-offset data words with `stw 0x0` off a non-stack base, mwcc emits `stwu r5,0(r3)` for the same stores (audit_equiv flags it; a local `unsigned int*` did not change the emitted form) |
| `rel/rel_1e7d9c.cpp` | `fn_1_1E7E50` | 156 | 89.2 | same flag word and vtable calls (slots 0xBC, 0xD8, 0x2B0); instruction-level diff not recorded in this pass |
| `rel/rel_1e7d9c.cpp` | `fn_1_1E7EEC` | 188 | 60.1 | same slot-selected update path as `fn_1_1E7D9C`; instruction-level diff not recorded in this pass |
| `rel/rel_1e7d9c.cpp` | `fn_1_1E7FA8` | 480 | 84.5 | same table-entry push/pop sequence and calls; instruction-level diff not recorded in this pass |
| `rel/rel_1e7d9c.cpp` | `fn_1_1E8188` | 1024 | 77.3 | same init sequence of calls, vtable slots and field offsets; instruction-level diff not recorded in this pass |
| `rel/equiv_eb194.cpp` | `fn_1_EB194` | 1048 | 64.8 | HUD widget driver: same calls (fn_1_EC614 lookup, fn_1_68E30 create, fn_800AAE38/fn_1_6C3A8 setup, fn_1_EC244/fn_1_6C33C transform, the fn_1_1031B8 event and the 0x19C state switch), field offsets and scale/teardown compare; only the compare/branch order and register colouring differ |

### Twin-group equivalents (2026-12-11, n1-tools)

Exact twin groups with auto copies left, generated by
`tools/gen_equiv_twins.py` from `src/rel/equiv_twins/*.tpl` after a
`tools/find_twins.py` refresh. Each template is one faithful C member traced
against the retail asm; every copy was checked instruction-identical with the
same symbol equality pattern, audited with `tools/audit_equiv.py` (no missing
call, vtable slot or field offset) and `nm -u`-checked.

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_2964c0.cpp` and 1 more unit | `fn_1_2964C0`, `fn_1_2A50AC` | 192 each | 55.5 | destructor chain: three base vtable stores at +0, base destructor body (this, 1), the member at +8 destroyed with 0, final vtable, then free(this, this->4, 0xD) when (short)flags > 0; every store, call argument and vtable slot traced, register allocation and scheduling differ |
| `rel/equiv_1e08d0.cpp` and 3 more units | `fn_1_1E08D0`, `fn_1_20D338`, `fn_1_2147A8`, `fn_1_226E94` | 60 each | 100.0 | static initializer: zero the bss word of the object then register it (object, dtor, registration node); the .text is byte-identical, the .ctors word (owned by the split) is why the unit stays Equivalent |
| `rel/equiv_2431e8.cpp` and 2 more units | `fn_1_2431E8`, `fn_1_24F55C`, `fn_1_2500F8` | 84 each | 90.0 | singleton release: vtable +0x08 call with 1 on the global object, then clear the global; retail's redundant second null test is folded, register choice differs |
| `rel/equiv_24c218.cpp` and 1 more unit | `fn_1_24C218`, `fn_1_251094` | 184 each | 79.5 | factory: resource check on arg2 against a rodata name, 0x160-byte allocation (0x160, 0x1A), +4 size store, arg3 initialiser, vtable store, second initialiser, +0x150 clear and a global counter bump; the null return after the allocation is retail's throw-style new, every call and offset traced |
| `rel/equiv_07e6a8.cpp` and 1 more unit | `fn_1_7E6A8`, `fn_1_AF8B0` | 180 each | 22.6 | five-float copy (+0 and the +0x10 block), read before any store as retail does; retail's frsp roundings are exact for single values and its dynamic-alloca scratch stores are dead, so the C is the five copies only |
| `rel/equiv_09c624.cpp` and 1 more unit | `fn_1_9C624`, `fn_1_9CE48` | 108 each | 88.5 | factory: 0x90-byte allocation (0x90, 0x11), +4 size store, then the three arguments to the constructor; register allocation differs |
| `rel/equiv_23892c.cpp` and 1 more unit | `fn_1_23892C`, `fn_1_2389E0` | 180 each | 100.0 | small-object factory: 0x2C-byte allocation (0x2C, 3), +4 size store, three vtable stores with nine zeroed words at +8..+0x28, then either return the object (+8 == 0) or call vtable +0x08 with 1 and return 0; .text is byte-identical, the .ctors word (owned by the split) is why the unit stays Equivalent |
| `ig/igA_4f5f8.cpp` | `fn_8004F5F8` | 176 | 35.9 | default-pool start-up: same two init slots, two vector heads, pool push and the +0x20/+0x24 stores; GC/2.7 keeps the globals base in `r31` from the first use and reuses `r3` for the second slot call, retail materialises the base late and saves one more register (0xB4 vs 0xB0 bytes) |
| `rel/rel_1edc44.cpp` | `fn_1_1EDC44` | 2116 | 84.3 | render submission: same calls, pools, vtable slots and per-index fields; mwcc pools `100.0` and the int-to-float magic locally instead of referencing retail's `lbl_1_rodata_173E0/173E8` (audit delta 12) |
| `rel/rel_2282ac.cpp` | `fn_1_2282AC` | 1264 | 67.3 | two-phase scene-entry submission: same calls, pools, high-water marks and +0x1C callbacks; the pool lookup helper folds one `lwz 0x44` away (audit delta 1) |
| `rel/equiv_718a0.cpp` | `fn_1_718A0`, `fn_1_7194C` | 172, 2044 | 60.8, 80.9 | actor driver: seven-field registration (fn_1_184068 on lbl_1_data_E1B0+8..+0x38) and an eleven-way action switch whose cases run state machines over +0x1F/+0x18/+0x8 with fn_1_6C198/6C2FC/6C3D0/6C054; same calls, offsets and float updates, mwcc schedules the state branches differently (audit clean apart from li order) |
| `rel/equiv_739cc.cpp` | `fn_1_739CC`, `fn_1_73A68` | 156, 1328 | 62.2, 72.5 | actor driver: six-field registration (fn_1_184068 on lbl_1_data_E3A8+8..+0x48) and a seven-way action switch with two identical two-state loops calling fn_1_6C198/6C1E8/6C2FC/6C3D0/6C054, the mode branch in action 3 picking play/stop; same calls and offsets, mwcc schedules the state branches differently (audit clean apart from li order) |
| `rel/equiv_0ad258.cpp` | `fn_1_AD258` | 2912 | 64.5 | race overlay update: TEV colour setup, fade object (fn_800DE390 + vtable 0x54/0x68/0x9C), transform (fn_800A66FC/786C), a dozen saved scene settings (vtable 0x120..0x3B8), Bane lookup (fn_1_F765C, fn_8009768C, vtable 0x1D0/0x200), five HUD slots (fn_80147C6C width, fn_1_1E4830, fn_800A6EE0, vtable 0x31C/0x1EC/0xF8/0xE0/0x10C), restore and reference release; same calls, slots and offsets (audit clean apart from li order) |
| `rel/equiv_48bc4.cpp` | `fn_1_48BC4` | 1480 | 59.6 | menu selection update: same calls (fn_1_208DC slot objects with vtable 0x2C/0x34/0x38/0x3C, fn_1_49268, the fn_1_4B4AC/fn_1_4B37C/fn_1_4B730 option table, fn_1_1A2C54/1A2E6C/1B1A94/1B1AA0, fn_1_416D8), field offsets and selection-slot state machine; mwcc schedules the long update differently (audit clean apart from address folding) |
| `rel/equiv_276108.cpp` and 1 more unit | `fn_1_276108`, `fn_1_2765D0` | 176 each | n/a | container constructor: zero the three header words, build a 12-byte temporary through the fn_1_278450 init with an out index, release the temporary's third word, fn_1_277200(this, count), then count calls to fn_1_2783EC(&list, &i) with the caller's counter increment after each; every call argument and field offset traced, register allocation and loop layout differ |
| `rel/equiv_240854.cpp` and 1 more unit | `fn_1_240854`, `fn_1_243B3C` | 176 each | n/a | named-resource factory: name-table lookup, 0x104-byte allocation (0x104, 0x1A) with the +4 size word stored before the null test, arg initialiser, vtable store, second initialiser and the +0xF4/+0xF8/+0x100/+0xFC clears in retail's order; every call argument and offset traced, register allocation differs |
| `rel/equiv_086fa0.cpp` and 1 more unit | `fn_1_86FA0`, `fn_1_87028` | 136 each | n/a | accessor dispatcher: selector 0 forwards the out pointers to the +0xC object's helper, selector 1 returns +0x4C and 0x28C8, others return 0, the +0x1C byte cleared on every path; every branch, argument and offset traced, register allocation differs |
| `rel/equiv_077260.cpp` and 1 more unit | `fn_1_77260`, `fn_1_7AEB0` | 172 each | n/a | destructor: ${s1} vtable pair (+0xC, +4 = base+8), +0x24 and +0x28 released through the allocator's vtable +0x2C, +4 base torn down with 0, free when the short flags argument is positive; every store, vtable slot and argument traced, register allocation differs |
| `rel/equiv_3baec.cpp` | `fn_1_3BAEC` | 1788 | 76.4 | front-end screen update: same calls (fn_1_1C4D6C/fn_1_1BC1E0/fn_1_BC1E8/fn_1_1BBF64 message stack, fn_1_208DC slot objects with vtable 0x34/0x2C, fn_1_4B730/fn_1_4C084 option table, fn_1_3F1C4 popup queue with fn_1_3C81C/3C710/3C790/3C5B0, fn_1_1B1AA0/fn_1_1B1A94 input mask), field offsets and branch structure; mwcc schedules the long selection update differently |
| `rel/equiv_3baec.cpp` | `fn_1_3C1E8` | 620 | 58.6 | option-table rebuild: same switch over the screen state (lbl_1_bss_28B0 +0x180/+0x184, +0x17C, fn_1_8087C) selecting the same message ids from lbl_1_data_4248, then fn_1_4B730/fn_1_3E710/fn_1_1BBC64/fn_1_209B0/fn_1_20910; mwcc orders the compare tree differently |
| `rel/equiv_3baec.cpp` | `fn_1_3C49C` | 276 | 82.0 | option chosen: same fn_1_4B730/fn_1_4C084 message push and fn_1_3E710 label with the two message ids picked by the screen state (+0x4C, lbl_1_bss_950+0x369, +0x180), then fn_1_1BBC64 with fn_1_3CD24; register/schedule differences only |
| `rel/equiv_3baec.cpp` | `fn_1_3C5B0` | 352 | 78.3 | row selected callback: same fn_1_103AC4/fn_1_104A24/fn_1_20910/fn_1_4B4AC/fn_8003D81C chain mapping the row to fn_1_827A8(menu, 0/1/2/-1) through the four message ids at +0x7F8..+0x810; the base register of the message table is rematerialised per use |
| `rel/equiv_3baec.cpp` | `fn_1_3C790` | 140 | 97.1 | confirm callback: same fn_1_103AC4/fn_1_104A24/fn_1_20910, option lookup and fn_1_831D8(menu, item, 0); one word differs in the base address folding |
| `rel/equiv_3baec.cpp` | `fn_1_3C81C` | 1120 | 67.9 | option message dispatch: same compare chain on the option string and the same per-branch bodies (fn_1_30AEC, fn_1_9550/fn_1_121C4 pairs, the 0x50-byte Havok-ish parameter copy through fn_1_4B37C, fn_1_27180 with the 0x44-byte descriptor, fn_1_81790/fn_1_20A74); same calls in the same order, mwcc schedules the branches and the long copy differently |
| `rel/equiv_3baec.cpp` | `fn_1_3CC7C` | 168 | 96.9 | option screen exit: same fn_1_20910/fn_1_30618/fn_1_13A54/fn_1_104860 calls and +0x674/+0x670/0x80 offsets; one register choice differs |
| `rel/equiv_3baec.cpp` | `fn_1_3CD24` | 844 | 82.9 | option confirm: same fn_1_80D80/fn_1_811B8/fn_1_811DC/fn_1_81200/fn_1_27180 chain, fn_1_9550/fn_1_121C4/fn_1_103B9C redraw and fn_1_4CC70(4) on the two screen states; same calls and offsets, mwcc schedules the state branches differently |
| `rel/equiv_3baec.cpp` | `fn_1_3D070` | 560 | 58.2 | option description text: same nested switches over (state +0x180, sub state +0x184) selecting the same message ids, then two fn_1_4B730 with fn_1_1A2B38(fn_1_4C084(...)); mwcc builds the compare trees in another order |
| `rel/equiv_3e16c.cpp` | `fn_1_3E16C` | 916 | 91.4 | stat rows: same fn_1_4B4AC/fn_1_4C084/strcmp selection over the +0x518/+0x57C tables, same three unrolled segments with fn_1_13A2DC/fn_1_9F9C/fn_1_4B730 and the final three label updates; register allocation differs |
| `rel/equiv_3e16c.cpp` | `fn_1_3E500` | 324 | 89.6 | option row: same enable/disable branch, same +0x40C/+0x60C stores, same time format (min/sec/hundredths) through fn_1_13A2DC and fn_1_4B730; one instruction shorter |
| `rel/equiv_3e16c.cpp` | `fn_1_3E644` | 204 | 93.9 | option row with second field: same fn_1_13A2DC/fn_1_4B8D4/fn_1_13A2DC chain, lazy lbl_1_bss_C5B0 init and fn_1_E37F4 lookup; argument setup order differs |
| `rel/equiv_3e16c.cpp` | `fn_1_3E75C` | 276 | 95.6 | slot label row: same strncpy-free format chain, per-slot buffer at self+0x54C+c*8, lazy lbl_1_bss_C5B8 init and fn_1_E37F4 fallback; register choice differs |
| `rel/equiv_3e16c.cpp` | `fn_1_3E870` | 640 | 85.1 | entry table rebuild: same n-by-n field copy from +0x64/+0x164 into the stack table, fn_1_1D49A8, then the per-entry and filler format loops with fn_1_13A2DC/fn_1_4B730/fn_1_4B8D4 and the 0x44/0x24 offsets; loop strength reduction differs |
| `rel/equiv_3e16c.cpp` | `fn_1_3EAF0` | 96 | 81.4 | cursor step -1 with wrap 0..6 through lbl_1_bss_C50C+0x62C and fn_1_3D2A0; same two loads/stores, return 1 |
| `rel/equiv_3e16c.cpp` | `fn_1_3EB50` | 96 | 81.4 | cursor step +1 with wrap 0..6 through lbl_1_bss_C50C+0x62C and fn_1_3D2A0; same two loads/stores, return 1 |
| `rel/equiv_3d2a0.cpp` | `fn_1_3D2A0` | 3788 | 59.3 | option description pane: same fn_1_4BF1C/fn_1_4B730 header, same three sprintf counter rows for options 5/6 into lbl_1_bss_C590, and the same per-option table walk (lbl_1_data_4248+0x2E0 stride 0x68) with fn_1_7FF2C flag tests, fn_1_9F9C check/cross glyphs and fn_1_4B730 message updates; mwcc evaluates and schedules the unrolled sequence differently |
| `rel/equiv_530b8.cpp` | `fn_1_530B8` | 1008 | 78.1 | menu screen constructor: same fn_1_169C94 base init (vec + two rodata floats), fn_1_AE7C0 on +0x30, two vtable bases at +4/+0x30, the full field initialiser block (floats at +0x5C..+0x6C/+0xB8/+0xC4/+0x168, -1 at +0xB4, zeroed pointers through +0x16D), the scene-object vtable call at +0xC0, child creation (fn_1_8AEF4, fn_1_9FF2C, fn_1_AE9D4, fn_1_C07A0), the +0x369 branch with the 0x200-bit pool (VFN 0x40, memset) and the two memset calls; mwcc orders the store sequence differently |
| `rel/equiv_530b8.cpp` | `fn_1_534A8` | 120 | 89.3 | non-deleting destructor: same vtable restores, fn_1_AE80C(+0x30, 0), fn_1_169CFC and the a1 > 0 fn_80006E00; register choice differs |
| `rel/equiv_530b8.cpp` | `fn_1_53520` | 596 | 72.8 | deleting destructor: same vtable restores, fn_1_2D79C list walk over lbl_1_bss_967C (fn_1_2B4A0 cursor, key/tag/guard tests, self clear at +0x40), the lbl_1_bss_950+0x369 vtable 0x2C releases, fn_1_9FF98/fn_1_8AF68/fn_1_AE9F4/fn_1_C07C8 cleanup and fn_80006E00; mwcc restructures the nested walk |

### Hot front-end units (2026-12-11, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_53774.cpp` | `fn_1_53774` | 768 | 52.6 | nearest-entity count: same list iterator calls, key/tag/guard tests and squared-radius compare; mwcc spills the vector temporaries to the stack in retail, ours keeps them in registers |
| `rel/equiv_53774.cpp` | `fn_1_53AAC` | 364 | 78.2 | position setter: same fn_1_8B334/fn_1_307C4/fn_1_564B4/fn_1_573D4/fn_1_57B2C/fn_1_D8A7C/fn_1_56EDC/fn_1_570C8 calls and field offsets; retail stores the three floats through a stack temporary as words, ours stores them directly |
| `rel/equiv_53774.cpp` | `fn_1_53C18` | 40 | 82.5 | timer start: same +0x140 guard, 0x6D6 store and (a1 == 0) latch into +0x144; register choice differs |
| `rel/equiv_53774.cpp` | `fn_1_53C40` | 324 | 80.2 | descriptor copy + gauge clamp: same +0x5C..+0x77 stores, +0x160/+0x164/+0x3E0/+0x42C/+0x4C8 tests and rodata constants; retail unrolls the 8-byte copy, ours is a loop |
| `rel/equiv_53774.cpp` | `fn_1_53D84` | 1336 | 88.8 | per-frame HUD update: same calls, field offsets, max0 decay chain, countdown and gauge blend; mwcc schedules the float update chain and the timer branches differently |
| `rel/equiv_553c4.cpp` | `fn_1_553C4` | 644 | 29.4 | bit-stream writer: same scaled-value conversion, big-endian source bytes, bit copy into +4 at position +0x10 (capacity +8) and sign bit; mwcc schedules the byte-copy and blend loops differently |
| `rel/equiv_f41dc.cpp` | `fn_1_F41DC` | 424 | 90.4 | HUD object deleting destructor: same vtable store, two slot-0x2C sub-object releases, screen-id teardown and five refcount releases at +0x60..+0x70; register allocation differs |
| `rel/equiv_f41dc.cpp` | `fn_1_F4384` | 392 | 99.7 | screen show/hide: same +0x80/+0x84/+0x88/+0x8C state tests, fn_1_1031B8 create/destroy pairs and fn_1_103308 teardown; mwcc orders the fade compares differently |
| `rel/equiv_f41dc.cpp` | `fn_1_F450C` | 148 | 76.9 | option callback: same fn_1_EFDCC, strcmp against +0xF0 and two fn_8003D81C tests setting +0x5C; register allocation differs |
| `rel/equiv_f41dc.cpp` | `fn_1_F45A0` | 1040 | 88.0 | per-frame fade: same fn_1_4EDD8/4EDC8 lookups, +0x3E0 state gates, vtable 0x2C calls, +0x70 popup pair, table interpolation at +0x74/+0x78 and matrix calls fn_800A66FC/72A0/6E80/68D8; the state-6 test and the stack frame differ |
| `rel/equiv_f5720.cpp` | `fn_1_F5720` | 964 | 68.1 | track-map polyline: same node-list walk, allocation through vtable 0x1C, point dedup by Manhattan distance, angle loop with atan and the +0x74/+0x78 buffer split; mwcc schedules the float compares differently |
| `rel/equiv_f5720.cpp` | `fn_1_F5AE4` | 360 | 50.7 | map widget constructor: same fn_1_EFBC4 base, vtable store, two fn_80007024 sub-object inits, +0x74..+0x9C float defaults, fn_1_E56D0 object, vtable 0x10/0xC calls, fn_1_9F9C + fn_1_EDD8C; register allocation differs |
| `rel/rel_1dbd08.cpp` | `fn_1_1DBD08` | 1224 | 82.3 | per-frame effect update: same calls (fn_1_205430, vtable 0x9C/0xA0 on the effect object, 0x78 release on the inner object), the lbl_1_bss_54298 state offsets (+0x388..+0x41C, 18 lazily initialised value/guard pairs) and the progress blend/clamp; only register allocation and instruction scheduling differ (audit clean) |
| `rel/rel_16c1c8.cpp` | `fn_1_16C1C8` | 1112 | 86.2 | event-list pump (sibling of fn_1_1730E0): same calls (fn_1_171F98/fn_1_170480, the fn_1_16C620/16CF00/16D574/16D984/16DCE0 handlers, fn_1_1719B0 with the +0x28 flag and the +0x04 state 3 -> 4 / +0x24 context store), stream offsets (+0x04 buffer, +0x0C pos, +0x10 end) and the 13-entry jump-table dispatch; the inlined bit reader is the same helper as rel_1730e0, marked __inline so mwcc inlines it twice like retail (audit clean), the score gap is register colouring and constant folding in the byte-aligned path |
| `rel/rel_1f8fd8.cpp` | `fn_1_1F8FD8` | 936 | 87.8 | scene-entry batch prep: same calls (fn_800A2254/fn_800A21B8/fn_800AD8E4/fn_8007B464 with the fn_1_1F8FB8 comparator, fn_800D84A4 on three render buffers, fn_1_1F9380 twice per entry), holder vtable slots 0x60/0x64/0x90 and the +0x3C mode switch over the +0x4C count/+0x50 entries (the 100%-matched fn_1_1F8FB8 is in the same unit); only stack-slot immediates differ (audit: addi to r1 only) |
| `rel/rel_1f9380.cpp` | `fn_1_1F9380` | 892 | 74.3 | six-vertex quad emitter: same call (fn_1_13A57C sin/cos of the payload +0x20 angle), payload offsets (+0x08 table index, +0x18/+0x1C radii, +0x24 alpha, +0x28/+0x2C scale, +0x30 colour), the 0x20-byte table entry UV fields, the alpha clamp and byte-swapped colour, and the vertex/colour/UV cursor writes with their strides in retail's order (audit clean); register allocation and float scheduling differ |
| `rel/rel_1f96fc.cpp` | `fn_1_1F96FC` | 616 | 89.4 | refcounted handle bookkeeping: same calls (fn_8012E2EC with the fn_80093924 callback, fn_800A66FC, fn_800282F4, fn_800F7BCC twice, fn_8012AF7C, fn_800590E4 releases, the object's +0x1C callback), pool offsets (+0x08/+0x10/+0x14), handle fields (+4 count, +8/+0xA s16 keys, +0xC payload) and the scene table chain (+0x10 holder, +0x44 index array, +0x34 scene); register allocation and the count load/store scheduling differ (audit: displacements only, no missing call or slot) |
| `ig/igA_468dc.cpp` | `fn_800468DC` | 172 | 88.8 | string intern: table lookup, then the pool block, the copy and the map insert; the pool takes a segment and a chunk (four out-words), the code keeps them in locals and the schedule around the branches differs |

| `ig/igA_4679C.cpp` | `fn_8004679C`, `fn_8004683C`, `fn_80046898` | 320 total | 76.2 | string-table constructor (map, pool root at 0x4000, owner pool), segment-list clear and teardown; same calls and offsets, register allocation and schedule differ || `ig/igA_8006BBC0.cpp` | `fn_8006BBC0`, `fn_8006BC20`, `fn_8006BC70`, `fn_8006BD54`, `fn_8006BDC0` | 644 total | 74.6 | string-pool segment: init from the owner pool's vtable +0xB4, first free chunk at the block end (two 16-bit tags per chunk), chunk take, string release and teardown; reconstructed from the disassembly, equivalent control flow with different register allocation |
| `ig/igA_8006BE68.cpp` | `fn_8006BE68`, `fn_8006BF54`, `fn_8006BF98` | 640 total | 41.7 | string-pool chunk search, merge and free over the backward-tag list; the logic follows the disassembly (largest-chunk cache at +0x1C, coalescing both neighbours) but mwcc's register allocation and branch layout differ throughout |
| `ig/igArena_1abd0.cpp` | `fn_8001ABD0` | 624 | 97.4 | igArenaMemoryPool constructor (slot 0x13C): same calls, offsets, header words and frame; the `_48` default value is loaded from `lbl_801E63D8` late (retail loads the two words around the `_18` store) and `this`/the flags base take r30/r31 swapped |

### Matrix-stack state unit (task card 23)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_800E327C.cpp` | `fn_800E327C` | 92 | 69.1 | stack capacity getter: same +0x450/+0x454/+0x458 selection and +0xC loads; mwcc rechecks `index >= 2` in the default block and lays the case blocks out in a different order |
| `ig/igA_800E327C.cpp` | `fn_800E32D8` | 352 | 89.8 | push-duplicate: same count/capacity grow through `fn_800282F4` and the `fn_800A6E3C` copy to `data[count]`; switch dispatch and the r30/r31 allocation in two cases differ (audit: the 0xA compare) |
| `ig/igA_800E327C.cpp` | `fn_800E3438` | 188 | 99.6 | position/normal load: same 12-element gather, `GXLoadPosMtxImm`, `PSMTXInverse` test and transposed normal load; one store scheduled differently |
| `ig/igA_800E327C.cpp` | `fn_800E34F4` | 264 | 53.7 | matrix transpose plus row average: same transpose, third-row `(row2-row3)*0.5` and the zero test on `m[15]` selecting `fn_80192CD8` id 0/1; mwcc unrolls the transpose loop where retail keeps a ctr-indexed loop (53 vs 66 instructions) |
| `ig/igA_800E327C.cpp` | `fn_800E35FC`, `fn_800E3608` | 12 each | 60.0 | byte at `base+offset+0x503` store/load; mwcc folds 0x503 into the index register (`addi`+`stbx`/`lbzx`) where retail adds base+offset and uses the displacement (`stb`/`lbz` 0x503) |
| `ig/igA_800E327C.cpp` | `fn_800E3614` | 268 | 89.4 | pop: same count decrement, copy of the new top to a stack temporary and the case-0 `fn_800E34F4` reload, dirty bits 0x400/0x40; switch dispatch/register allocation differ |
| `ig/igA_800E327C.cpp` | `fn_800E3978` | 548 | 80.0 | push matrix: same lazy `fn_800E3720` identity load behind `lbl_8023B4D0/D1`, grow-or-replace-top through `fn_800A6E3C`, dirty bits 0x400/0x40; dispatch differs and mwcc elides the count reload in the count==0 branch (132 vs 137 instructions) |
| `ig/igA_800E327C.cpp` | `fn_800E3B9C`, `fn_800E3C54` | 184 each | 84.6 | same `fn_8013ED60`/`fn_8013EE54` calls, case-0 `fn_800E34F4` reload and dirty bits 0x400/0x40; switch dispatch/register allocation differ |
| `ig/igA_800E327C.cpp` | `fn_800E3D0C` | 180 | 84.2 | copy top matrix: same stack selection and `fn_800A6E3C` copy; switch dispatch/register allocation differ |
| `ig/igA_800E327C.cpp` | `fn_800E3EF4` | 284 | 76.6 | same virtual calls (slots 0x30C x3 with 0/1/2, 0x2D4 with 640x480 and 0.0f/1.0f, 0x2E0, 0x36C, 0x350) and `fn_800E43A8`, dirty set to -1; vtable-load register and float-argument schedule differ (69 vs 71 instructions) |
| `ig/igA_800E327C.cpp` | `fn_800E4010` | 120 | 93.2 | same `fn_800DF858`, virtual slot 0x36C call, 16 `fn_800E9928` calls and `fn_800B33CC`; schedule around the virtual call differs |
| `ig/igA_800E1F50.cpp` | `fn_800E1F50` | 96 | 57.0 | entry direction copy: same +48 vec3 through the +0x4E8 list (168-byte stride), negated when the +96 type word is zero; index arithmetic and load schedule differ |
| `ig/igA_800E1F50.cpp` | `fn_800E1FBC` | 44 | 62.1 | entry attenuation vec3 copy from +84; same loads and stores, schedule differs |
| `ig/igA_800E1F50.cpp` | `fn_800E2000` | 52 | 44.5 | light v5 setter plus dirty 0x100: same four stores and light-pointer reloads; retail keeps two source loads ahead of the stores, GC/2.7 one |
| `ig/igA_800E1F50.cpp` | `fn_800E2034` | 40 | 37.9 | light v5 getter: same four loads/stores through a hoisted light pointer; register allocation and schedule differ |
| `ig/igA_800E1F50.cpp` | `fn_800E205C` | 3632 | 70.2 | GX light setup (dirty 0x100): same slot allocation through `fn_800E5598`, per-type (0/1/2) diffuse/specular `GXInitLight*` calls traced in the asm, colour clamps and TEV stage setup; switch dispatch trees and register allocation differ (837 vs 908 instructions; audit 8: aligned cmpwi constants from dispatch order, the +0x234 light-object base fold) |
| `ig/igA_800E1F50.cpp` | `fn_800E2EE4`, `fn_800E2F4C`, `fn_800E2FB4`, `fn_800E301C` | 64 each | 73.6 | light vec4 setters plus dirty 0x200: same stores and light-pointer reloads; source-load schedule differs as in `fn_800E2000` |
| `ig/igA_800E1F50.cpp` | `fn_800E2F24`, `fn_800E2F8C`, `fn_800E2FF4`, `fn_800E305C` | 40 each | 98.8 | light vec4 getters: same loads through a hoisted light pointer and stores; retail loads the four floats in reverse into f3..f0, one word of schedule |
| `ig/igA_800E1F50.cpp` | `fn_800E30A8` | 216 | 67.4 | light-state bulk setter: same four vec4 stores (args r5/r4/r7/r6 to +4/+20/+36/+52) plus the f1 float at +68 and dirty 0x200; load/store schedule differs |
| `ig/igA_800E1F50.cpp` | `fn_800E31D4` | 168 | 83.1 | stack grow dispatch: same +0x450/+0x454/+0x458 selection and `fn_800281F0(stack, count, 64)` when count reaches the +8 count; mwcc folds the index<10 test into an unsigned compare (audit: cmpwi 0xa vs 0x0), as in the `igA_800E327C` rows |
| `rel/rel_22d2fc.cpp` | `fn_1_22D2FC` | 464 | 38.8 | manager list walk into the holder's slot array with id dedupe, ref inc/dec and vcall +0x74 per slot; same calls in the same order (audit clean); ours is 468 B vs retail 464 B (not investigated); word-mask proxy 45/116, not objdiff |
| `rel/rel_22d2fc.cpp` | `fn_1_22D534` | 172 | 9.3 | startup: fn_1_22BFC0 and fn_1_22BAE0 gated on the +0x24 mask-4 bit, two fn_801361E0 registrations; ours has two extra instructions from global address reloads (180 B vs 172 B); word-mask proxy 4/43, not objdiff |
| `rel/rel_22d2fc.cpp` | `fn_1_22D5E0` | 204 | 33.3 | same size; fn_8005A5AC gate, then slot-drain loop fn_8005A8B4 -> fn_80091E38 -> fn_8005B9F8 with release of res; register choice and ordering differ (audit clean); word-mask proxy 17/51, not objdiff |
| `rel/rel_22d2fc.cpp` | `fn_1_X0022D6AC` | 476 | 6.3 | per-object dispatch: fn_8005A5AC gate, addref/release of p8 and p28, fn_8003D81C branch into fn_80112E94 or fn_8012DD04 loops over self->f1C; calls and refcount order audited clean, but ours is 448 B vs retail 476 B and the branch layout was not investigated; word-mask proxy 7/112, not objdiff |

### Havok animation channel unit (task card 251)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `auto/tu_2aaa98.cpp` | `fn_1_2AAA98` | 456 | 83.9 | resync + per-sample broadcast: same fn_1_2AA8D8/fn_1_2AA8E0 pair, fn_1_264330/fn_1_265CB8 debug-print no-op, fabsf/floor/ceil wrap and slot-0x30 call, then fn_1_2AB768; mwcc colours t/1.0f as f31/f30 swapped, keeps the loop counters in r27/r29 instead of r28/r29, and drops the frsp after fabs; retail also pre-initialises one word of the slot-0x30 return buffer |
| `auto/tu_2aaa98.cpp` | `fn_1_2AAC60` | 112 | 85.7 | same +0x70 null test and fn_1_27B270/fn_1_27B204/fn_1_27B30C probe returning `+0x4 != 0`; retail's non-zero test is the `(x \| -x) >> 31` idiom (source form not reproduced) and the null case branches to the shared epilogue instead of an early return |
| `auto/tu_2aaa98.cpp` | `fn_1_2AADA4` | 272 | 96.3 | resolver factory: same kind switch (0 -> 0x28 NaiveResolver vtable lbl_1_data_37C24, 1 -> 0x38, 2 -> 0x44, 3 -> 0x34), +0x4 size store and per-kind constructor, then fn_1_2AAD44; only the r30/r31 colouring of self and the allocation temporary differs |
| `rel/rel_272cc.cpp` | `fn_1_27318` | 248 | 83.9 | append-entry: same index/count/type gates (type 0..26), 16-byte copy into the entry, value and type stores, count bump, sink call gated by +0x08 and +0x88 with type sent as 0 when +0x89 is set, then fn_1_2A288(self+0x3A0); GC/2.7 keeps the arguments in other callee-saved registers and orders the type test as beq/blt/bgt, same accepted set |
| `rel/rel_272cc.cpp` | `fn_1_27410` | 200 | 95.4 | flag setter: same sink, +0x88 and nonzero-a gating, per-entry fn_1_2C680 call (type word 0 when b is nonzero, value word from +0x10) and the +0x88/+0x89 stores; the slot, entry-offset and b values sit in r29/r30/r31 in a different permutation |

## Port-only replacements

Only the port (`port/`) uses these. Where a decompiled unit exists too
(`src/ig/ig_8001b618.cpp`), `REPLACED` in `port/tools/gen_port.py` leaves it
out of the port.

| File | Symbol | Reason |
|---|---|---|
| `port/src/arena_host.cpp` | `fn_8001B618` | the 0xBEC-byte igArena allocator core (slot 0x160) is a plain memory allocator; the port maps it to host `malloc`/`realloc`/`free` with the same `(pool, ptr, size, align)` interface and emulates the short arena block header that `igArenaMemoryPool::getMemorySize` reads |
| `rel/equiv_1b99c0.cpp` and 1 more unit | `fn_1_1B99C0`, `fn_1_1BA044` | 208 each | n/a | global boot-object destructor: three base vtable stores at +8, the +4 buffer freed through the allocator selected by the +0xC kind (0/1/2), +4 and +0 cleared, then the final free and the global slot cleared; instructions identical to retail apart from symbols (redundant null re-tests included), generated from 1b99c0.tpl |

### Hot race/HUD/progression units (2026-12-12, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_0542bc.cpp` | `fn_1_542BC` | 4360 | 46.0 | replay/ghost state serialiser: all 29 inlined bit writes (same field offsets and conditions, including the two float-compare bits and the two `mfcr` tests), then the same fn_1_360E0/fn_1_AA38/fn_1_55778/fn_1_28194/fn_1_556F4/fn_1_55648/fn_1_2EDA4/fn_1_553C4/fn_1_C0804 call sequence with the same widths, constants and vector block; mwcc schedules the bit writes differently and the prologue saves LR through r12 because retail's 0xA0 frame is 16-byte aligned |
| `rel/equiv_f49b0.cpp` | `fn_1_F49B0` | 3440 | 96.0 | HUD meter/bar update: same resource-manager calls with the seven retail name symbols, same field offsets, refcount sequences (count +4, name header -8) and virtual teardown at slot 0x2C; one name-handle release folds the header base register (same effective addresses) |
| `rel/equiv_81ec4.cpp` | `fn_1_81EC4` | 1876 | 81.3 | progression notification update: same four token-list walks, the 0x2C-stride entry fields, the 0x44-byte command descriptor and the fn_1_27180/f_1_121C4 dispatch; mwcc emits `lwzx` where retail used displaced `lwz` for the entry fields and pairs one `li` differently |
| `rel/equiv_a9fc4.cpp` | `fn_1_A9FC4` | 172 | 65.8 | 0x14-record pool constructor: same allocator vtable slot 0x1C calls and field stores; one `li` pairs differently |
| `rel/equiv_a9fc4.cpp` | `fn_1_AA070` | 180 | 99.1 | record pool release: same ring walk `(pos + 1) % cap`, slot-0x2C release and fn_80006E00 on a positive count; register choice differs |
| `rel/equiv_a9fc4.cpp` | `fn_1_AA124` | 200 | 99.8 | animation CSV loader: same two rodata names, fn_1_13A2DC/fn_1_6EE4/fn_1_179630/slot-0x2C chain; one schedule difference |
| `rel/equiv_a9fc4.cpp` | `fn_1_AA1EC` | 360 | 81.8 | lazy animation table creation plus fn_1_6DD8 registration; same slots 0x1C, same 0xCC stride and name buffer; register allocation differs |
| `rel/equiv_a9fc4.cpp` | `fn_1_AA354` | 1748 | 56.3 | animation entry fill: same fn_1_1798B0 field order (+3,+2,+1,+6,+5,+4,+7), sqrtf Newton-Raphson normalisation, cos/sin quaternion, optional +0xA5/+0xAC/+0xB0/+0xB4/+0xB8 fields, 0xBC handle release and fn_1_AAAC0 sub-entry marking; mwcc pairs the four quaternion stores into `psq_st` and schedules the float blocks differently, and the FPR-save prologue differs |
| `rel/equiv_a9fc4.cpp` | `fn_1_AAA28` | 152 | 63.1 | animation event callback: same fn_1_69100 and per-entry `strcmp` loop over the 0xCC table setting +0xA4; register allocation differs |

### Hot HUD/audio units, second batch (2026-12-12, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_ea9ac.cpp` | `fn_1_EA9AC` | 216 | 81.7 | crystal HUD drawable creation: same fn_1_68E30 handle, +0x108 flag, fn_800AAE38 matrix, fn_1_6C3A8 and the "items/crystal" test through lbl_1_data_135F0; register allocation differs |
| `rel/equiv_ea9ac.cpp` | `fn_1_EAA84` | 488 | 68.9 | constructor: same base init, two vtable bases (lbl_1_data_138F8/138C0), owned handle at +0x5C, the full +0xE4..+0x158 parameter block, fn_1_E56D0 text child, slot-0x10 call and the +0x98 allocator slot 0x1C; mwcc loads the rodata floats directly instead of through the retail address registers |
| `rel/equiv_ea9ac.cpp` | `fn_1_EAC6C` | 364 | 80.9 | destructor: same vtable restores, +0xE4/+0x60 child releases, handle release at +0x5C and fn_1_EFC8C; one store to +0x5C is kept differently |
| `rel/equiv_ea9ac.cpp` | `fn_1_EADD8` | 956 | 74.6 | name-to-field callback: same strcmp chain over lbl_1_data_13528 at the same offsets, same +0xE8 modes, child virtual calls at slots 0xC and the fn_1_EA394/EA3EC/EA52C field writers; register allocation differs |
| `rel/equiv_fb228.cpp` | `fn_1_FB228` | 108 | 68.0 | CSV registration: same fn_1_136A10(lbl_1_bss_730+0x54, 1) and fn_1_6DD8 with lbl_1_data_14C60; register choice differs |
| `rel/equiv_fb228.cpp` | `fn_1_FB294` | 940 | 99.4 | item parameter load: the same 0x26 sequential fn_1_1798B0 reads into +0x4..+0x94, radians for the five angle fields; one schedule difference |
| `rel/equiv_fb228.cpp` | `fn_1_FB640` | 340 | 81.4 | row-name dispatch: same lbl_1_data_14C78 offsets, field writers and the two child slot-0xC forwards; register allocation differs |
| `rel/equiv_fb228.cpp` | `fn_1_FB794` | 96 | 99.2 | update forwarder: slot 0x10 on both children; register choice differs |
| `rel/equiv_fb228.cpp` | `fn_1_FB7F4` | 92 | 90.4 | show forwarder: slot 0x14 on both children then fn_1_FB850(self, 0) |
| `rel/equiv_fb228.cpp` | `fn_1_FB850` | 100 | 92.8 | visibility setter: byte +0x6C and slot-0x2C calls on both children |
| `rel/equiv_105acc.cpp` | `fn_1_105ACC` | 216 | 90.6 | handle-array release: same allocator call, descending loop with the element slot-8 call and slot-0x2C releases; register allocation differs |
| `rel/equiv_105acc.cpp` | `fn_1_105BA4` | 140 | 87.4 | destructor: same vtable base lbl_1_data_15CA0, +0x4 handle release and fn_80006E00; register choice differs |
| `rel/equiv_105acc.cpp` | `fn_1_105C30` | 244 | 94.7 | second handle-array release plus the +0x2F4 object teardown (fn_1_13AE44 then slot 0x2C); register allocation differs |
| `rel/equiv_105acc.cpp` | `fn_1_105D24` | 116 | 93.1 | bank search: same +0x2B4 guard, fn_80077A34 over +0x2AC with fn_1_104B20 and the (result - base) / 4 index |
| `rel/equiv_105acc.cpp` | `fn_1_105E38` | 372 | 63.8 | parameter name rebuild: same five lbl_1_data_15888 offsets, 0xA0 buffer format, fn_1_213748 with fn_1_214DD0 and the +0x2D8 handle swap; register allocation and scheduling differ |
| `rel/equiv_105acc.cpp` | `fn_1_105FAC` | 72 | 100.0 | entry name format: fn_1_13A2DC(buf, size, lbl_1_data_15C94, lbl_1_data_15C24[index], a, b), returns 1 |
| `rel/equiv_105acc.cpp` | `fn_1_105FF4` | 148 | 81.2 | CSV registration: same allocator call, +0x2F9 byte clear, fn_1_6DD8 with lbl_1_data_15B34 and +0x2A0 from lbl_1_bss_730+0x80; register choice differs |
| `rel/equiv_105acc.cpp` | `fn_1_1060B0` | 208 | 90.9 | third handle-array release with fn_1_106A44 on each element; register allocation differs |

### Hot audio fade unit (2026-12-12, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_1061fc.cpp` | `fn_1_1061FC` | 116 | 100.0 | sound handle destructor: same vtable base lbl_1_data_15D40, +0x8 id guard with fn_1_103308 and fn_80006E00; register choice differs; matches |
| `rel/equiv_1061fc.cpp` | `fn_1_106270` | 436 | 99.5 | per-frame fade: same +0x8 id creation through fn_1_1031B8, +0xC rate accumulation against the manager clock at +0x20, state at +0x1C (2/3/4/5/6/1) and fn_1_1032D0/fn_1_103308 calls; register allocation differs |
### Hot REL units (2026-12-12, n1-rel)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_1d6508.cpp` | `fn_1_1D6508` | 672 | 97.3 | list rebuild and node walk: same calls (fn_1_1DA200 around every step, fn_8005C2D4 source, fn_800590E4 releases, fn_1_1D8044 index, fn_8005BE88 per entry), refcount protocol (+4 count, freed when count & 0x1FF == 0), list layout (+8 count, +0x10 array), the +0x60 source field and node offsets (+0x1C/+0x28 lists, +0x2C/+0x30/+0x34 range); register allocation and the merged branch bodies differ (audit clean) |
| `rel/rel_1770b4.cpp` | `fn_1_1770B4` | 716 | 72.2 | ring-buffer read: same memcpy calls, stream +0x94 with buffer (+4 data, +8 size) and +8 read/+0xC write cursors, the min(size-read, n) wrap split and the (read+n)%size advance inlined four times (4, 2, 4, then the 4-byte value read); the inlined copies schedule differently (audit: one aligned li) |
| `rel/rel_217aa0.cpp` | `fn_1_217AA0` | 856 | 79.2 | effect/sound parameter update: same calls (fn_800AD8E4 vector, fn_80082228 angle), sqrtf from fake_tgmath inlined twice like retail, the arg0 +0x3C/+0x40 clamp and +0x10*+0x14*+0x08->0x10 ratio, the 63.5 spherical pair, the +0x30..+0x38 / arg1 +0x4C..+0x5C projection with the 343.0 ratio, and the [0,4] clamp; the branchy duplicated clamp compares schedule differently (audit: aligned lfs/lwz/addi offsets) |
| `rel/equiv_25acf4.cpp` and 1 more unit | `fn_1_25ACF4`, `fn_1_2A184C` | 176 each | 71.6 | ordered-tree lookup/insert: same calls, tree/node offsets and r5/r6 flags; mwcc schedules the walk differently, generated from 25acf4.tpl |
| `rel/equiv_14fe04.cpp` and 1 more unit | `fn_1_14FE04`, `fn_1_1628C4` | 168 each | 61.7 | vtable-slot-0x1C factory: same deep +0x4C clear, owner/class-table stores and +0x10 publish; only the two `li` loads are scheduled in the other order, generated from 14fe04.tpl |
| `rel/equiv_2a0d80.cpp` and 1 more unit | `fn_1_2A0D80`, `fn_1_2A0E08` | 136 each | 76.9 | word-vector grow: same alloc/copy/free calls, 4-byte alignment and signed count test; mwcc schedules the capacity multiply and the stores differently, generated from 2a0d80.tpl |

### Hot HUD container units (2026-12-12, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_e4ac0.cpp` | `fn_1_E4AC0` | 904 | 78.5 | HUD container teardown: child release at +0x338 through vtable slots 0x8 and 0x2C, the 0x1A-word and 0x14-record table clears, then twelve handle releases at +0x570..+0x10; register allocation and the loop offsets differ |
| `rel/equiv_e4ac0.cpp` | `fn_1_E4E48` | 1500 | 66.6 | HUD text builder: the position/lap/time string switch over the 0xB64-byte lbl_1_data_127D0 blob, handle at +0x494 and two fn_1_6DD8 text elements with fn_1_136A10; retail compiles the two switches as jump tables (jumptable_1_data_1329C/132B8), mwcc here as compare chains |
| `rel/equiv_e4ac0.cpp` | `fn_1_E5424` | 380 | 99.2 | HUD layout parser: fn_1_6EE4 list, the 0x35-entry lbl_1_data_12B28 table matched by fn_8003D81C, start/end fields at +4/+8; one schedule difference |
| `rel/equiv_e4ac0.cpp` | `fn_1_E55F0` | 224 | 90.1 | HUD refresh: fn_1_E73F4/fn_1_E7760, the +0x550 handle at +0x14 validated by fn_8005A5AC against lbl_1_bss_4A4EC and freed through fn_1_198818, then the element scan setting +0x590 on the lbl_1_data_132D8 name |
| `rel/equiv_e56d0.cpp` | `fn_1_E56D0` | 5456 | 77.7 | HUD element factory: 58 name branches over lbl_1_data_127D0, each creating the child through the manager vtable slot 0x1C and finishing it through fn_1_ED4FC/EE5E8/EFBC4 etc. (every vtable base, field offset and store width taken from the disassembly, byte fields included), then appending to +0x14 and incrementing +0x334; register allocation and shared-tail layout differ |

### Hot speedometer HUD unit (2026-12-12, w2-e2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_10cb94.cpp` | `fn_1_10CB94` | 1644 | 63.3 | speedometer quad setup: handle at +0, the fn_800CC6E4 child, vtable slots 0x54/0x1D0/0x200/0x210 on the render system, four unk68 corner calls with the 0x15F40/0x15F4C UV constants and four 0xBC UV writes; mwcc folds the int-to-float scale conversion (retail keeps the 2^52 magic) and pairs the scale li differently |
| `rel/equiv_10cb94.cpp` | `fn_1_10D200` | 356 | 66.5 | blink update: timer at +8 minus the lbl_1_bss_84C0 chain, the E78 +0x5DC8/+0x5DD0 gate, toggle at +4 selecting the two lbl_1_rodata_15EE0 periods and the render-system slot 0x64/0x2AC/0x2A4/0x58/0x5C/0x2A8 sequence; register choice differs |
| `rel/equiv_10cb94.cpp` | `fn_1_10D364` | 188 | 77.4 | lap time format: +0x1A4 seconds split by 60 into fn_1_13A2DC, or the 0x1E4 string with fn_1_9F9C(base+0xC4, base+0x1EC) |
| `rel/equiv_10cb94.cpp` | `fn_1_10D420` | 176 | 78.9 | best time format: +0x1A0 value into the 0x208 string, same else path |
| `rel/equiv_10cb94.cpp` | `fn_1_10D4D0` | 176 | 78.9 | speed format: +0x19C value into the 0x208 string, same else path |

### Hot Level data / scene object unit (2026-12-12, n1-rel)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_184314.cpp` | `fn_1_184314` | 1012 | 77.7 | 64-bit timestamp/delta accumulator: same virtual slots 0x5C/0xF8, `fn_8005A5AC` with `lbl_80242298`, the +0x50 owner's +0x18/+0x1C/+0x20 list chain, the +0x40 negation, `__div2i` by 100, `__cvt_sll_flt`/`__cvt_dbl_usll` and the -1.0f reset; mwcc emits a shorter signed 64x32 multiply and colours the temporaries differently (audit clean) |
| `rel/rel_205430.cpp` | `fn_1_205430` | 788 | 85.7 | per-frame effect update: same fn_800AD8E4 vector difference, the lbl_80239590/+0x34/+0x44 element chain, the +0x18 index / last-entry / +0x14 fallback getter, the 22500/2500/400 hysteresis on +0x108, the +0x38 list walks (fn_1_205E50 vs fn_1_205744), the +0x4D drain loop with fn_1_2058D0 and the 0.0f reset; mwcc loads the threshold array with `lfsu`+displaced `lfs` where retail uses three plain `lfs` and pairs the counter `li`s differently (audit: those two) |
| `rel/rel_185d38.cpp` | `fn_1_185D38` | 792 | 91.2 | effect emitter: same 64-bit key compare against lbl_1_bss_49D50 (payload +0x48 or entry +0xE0), fn_800A6EFC position accumulation in lbl_1_bss_49DB8, the +0x50..+0x58 push/pop, fn_800FD42C/fn_800FD4C4 around fn_1_184BC8 (or the +0x118 payload when +0x158), and the +0x38->+0x20 pending-list flush with the two s16 indices into +0x44, the +0x1C callback and fn_800F7BCC; one aligned load pairs differently (audit: a -4 displacement) |
| `rel/rel_1d75b0.cpp` | `fn_1_1D75B0` | 660 | 69.2 | visibility search: same fn_8005A5AC validations against lbl_1_bss_53290/lbl_1_bss_53260, the +0x1C index-then-scan for +0x20, the +0x3C lazy handle (fn_1_1DA200, +0x40 refcount ++/--, fn_1_1D7844, the count & 0x1FF fn_800590E4 release), the {+0,+8,+4} point and {1,0,0} minimum into fn_1_2BA3D4 and the +0x28 child walk; retail's 16-byte-aligned dynamic frame (stwux) is not reproduced, so the prologue/epilogue save/restore words differ, and its fourth vector float is an uninitialised f31 (mine stores 0.0f, the callee's use of it is unverified) |
| `rel/rel_214a84.cpp` | `fn_1_214A84` | 660 | 63.3 | recursive scene-tree scale update: same +0x1C*+0x20 scale, parent*scale, 0.0001 threshold on |+0x10-new| (mwcc's sign-bit-clear fabsf inline at three levels, the fn_1_214D18 call at the fourth), the count-cached four-level descent with the +0x18 vectors, fn_1_E9428 at level 3, fn_1_214D4C/fn_1_214D3C at level 4 and fn_1_E9374 for its children's recursion; the level-4/5 block schedules differently, so several aligned lfs operands pair differently (audit: retail-only effective displacements) |

### GX vertex-array setup unit (2026-12-15, fac-free4)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
### GX material unit (2026-12-15, card 12)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_800E61A4.cpp` | `fn_800E6308` | 1036 | 86.5 | texture-slot assignment: same leading-enable count, kept/new slot masks, the 20-slot free search with GXInitTexObjCI (wrap tables lbl_80212D24, mipmap bool, slot as tlut) + fn_80190FB4, stamp-bump overflow reassign loop and the two fn_80190F18 map loops through lbl_8023B750; register allocation differs (audit: one lwzx-vs-lwz 0x88 access) |
| `ig/igA_800E61A4.cpp` | `fn_800E6714` | 4468 | 84.4 | GX material setup: same Tev op/in tables off lbl_80212A50, ind-mode switch with the 0x18-byte fn_80191738 copy, the three coord-gen passes (matrix copy/identity, row patches, PSMTXScale/Trans/Concat, GXLoadTexMtxImm/Nrm and GXSetTexCoordGen2 argument sets per genMode 0/1/2/3/5/6/7), ind-stage and TevOrder loops, tail stage and empty-material fallbacks; GXSetTexCoordGen2 li constants pair differently across the switch cases (audit: 6, all in fn_800E6714) |
Merge note (card 53): this branch and origin/main both implemented
0x801CA0F4..0x801CB2DC as Equivalent (branch: `ig/igA_801CA0F4.cpp`,
main: `cri/cri_801ca0f4.cpp`). The main CRI unit is kept (rounded
averages `(a+b+1)>>1`, higher fuzzy scores) and the branch duplicate is
dropped so each symbol is defined once; see the
"CRI MPS/GC conversion kernels" rows below. The branch gate fix stands:
the `--non-matching` link was broken on the base branch pre-existing
that unit -- `igArena_1abd0` defined `lbl_801E63D8`/`lbl_801EEC38`
(now `extern`, owned by the auto rodata/data units) and
`rel/equiv_10cb94.cpp` defined `fn_1_10AD5C` (now only declared; it
belongs to `auto/tu_10ad5c.cpp`).
### CRI DCT/GC unit (2026-12-15, task_7e2e3734803e)

Unit `ig/igMeta_801AFBAC.cpp` (0x801AFBAC..0x801B0964, CRI DCT codec) stays
`Equivalent` because of `fn_801B00B0`; `fn_801AFE60`, `fn_801AFF88`,
`fn_801B008C`, `fn_801B0438`, `fn_801B045C` and `fn_801B06BC` match byte for
byte (100%) and are not listed.

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_801AFBAC.cpp` | `fn_801AFBAC` | 692 | 26.5 | 8x8x8 matrix product twice (second result stored transposed) with the same k-ascending fmadd accumulation; retail fully unrolls with two accumulators per pair, scalar triple loop here |
| `ig/igMeta_801AFBAC.cpp` | `fn_801AFE88` | 256 | 60.6 | builds the DCT matrix (row scale sqrt(2)/4 then 0.5, `cos(i*(pi/8)*(j+0.5))`) plus its transpose and stores the version-string pointer at +0x400; retail uses the 2^52 int-to-double magic and unrolled stores, mwcc folds conversions differently |
| `ig/igMeta_801AFBAC.cpp` | `fn_801AFF9C` | 240 | 42.9 | 64-byte index shuffle through the divmod-by-8 permutation (including the retail >=256 trap loop); helper spells out the compiler's divmod sequence in scalar form, pair loop restructured |
| `ig/igMeta_801AFBAC.cpp` | `fn_801B00B0` | 904 | 3.3 | six-channel two-stage paired transform: constants sqrt(2)/2.6131260/1.0823922/0.7653668 from `lbl_8022D7C8` appear as float literals, ps_merge store order and the striding second-stage loads reproduced lane by lane, ps_sel +/-0.5 bias and GQR7 s16 quantization as a saturating truncating cast; scalar loop code cannot reproduce the paired-single instruction stream |
| `ig/igMeta_801AFBAC.cpp` | `fn_801B046C` | 592 | 29.4 | zeroes `lbl_80279D88`, rebuilds the matrix, then for each of 64 rows pushes the diagonal `1/table[v]` vector through `fn_801AFE60` and scatters floats into the shuffled row; retail unrolls by 4 (build) and 2 (scatter), loops here |
| `ig/igMeta_801AFBAC.cpp` | `fn_801B06E4` | 260 | 44.9 | scatters the 64 doubles at `lbl_80279B88` to floats at shuffled indices; retail pairs two index conversions per iteration |
| `ig/igMeta_801AFBAC.cpp` | `fn_801B07E8` | 380 | 29.1 | publishes the version-string pointer to `lbl_80279B80`, fills `lbl_80279B88` with the `lbl_801EB850` outer product in 16-entry blocks, then calls `fn_801B046C`; retail unrolls the 8 constant loads/multiplies per lane |
### CRI MPS copy block (2026-12-15, card 24)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `cri/cri_801bce54.cpp` | `fn_801BCE54` | 636 | 10.4 | six-plane copy/add: retail uses `lfd`/`stfd` chunk copies and paired-single saturating adds with `dcbz` cache ops (and tests the sign bit of a left-shifted flags word per plane); plain byte-copy loops and s16 residual adds clamped to 0..255 reproduce the copies/adds without the cache ops |
| `cri/cri_801bce54.cpp` | `fn_801BD0D0` | 392 | 28.4 | same init-hook call (+0x290/+0x308), table loads (lbl_8027F920/lbl_8027F940 indexed by the +0x19C count and rectangle low bits), context stores (+0xCC+0x18/0x20/0x24/0x28) and step calls (audit score 2, one aligned `addi`); register allocation and scheduling differ throughout |
| `cri/cri_801bce54.cpp` | `fn_801BD258` | 216 | 85.4 | two fn_801BD0D0 setups (+0x234/+0x2C0, +0x244/+0x2E4), plane-table fixups from +0x264, fn_801BCA5C tail call; same calls and displacements, aligned `addi` pairing differs (audit 8) |
| `cri/cri_801bce54.cpp` | `fn_801BD330`, `fn_801BD3E4` | 180, 180 | 89.7 | one fn_801BD0D0 setup, plane fixups, fn_801BCE54 tail call; same calls/displacements, one aligned `addi` pairs differently (audit 2 each) |
| `cri/cri_801bce54.cpp` | `fn_801BD498` | 380 | 15.1 | six-plane scatter copy: retail uses paired-single loads/stores (two unrolled-by-alignment variants); plain loops store the same 8x8 s16 block per plane, clamped to bytes, at the same strides |
| `cri/cri_801bce54.cpp` | `fn_801BD614` | 196 | 31.0 | direct init-hook call (+0x290/+0x308, geometry +0x264, caller's r7 forwarded), plane fixups, fn_801BD498 call with the +0x40 word; same calls/displacements (audit 12, aligned-pairing artifacts), register allocation differs (retail keeps self/planes/geometry in r30/r31/r29) |
### CRI MPS/GC conversion kernels (2026-12-15, card 36)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `cri/cri_801ca0f4.cpp` | `fn_801CA0F4` | 556 | 17.8 | rounded 2x2 average `(a[k]+a[k+1]+b[k]+b[k+1]+2)>>2` over 16 stride rows into the dst scatter (two 8-byte halves, +0x40 apart, +0x80 after every eighth row; audit 29, the difference is retail's unrolled `lbz` offsets and `rlwinm`/`rlwimi` packing vs the byte loop; no calls or data symbols on either side) |
| `cri/cri_801ca0f4.cpp` | `fn_801CA320` | 1136 | 6.5 | rounded neighbour average `(s[k]+s[k+1]+1)>>1` (the SWAR `(a&b)+(((a^b)&0xFEFEFEFE)>>1)+((a^b)&0x01010101)` per word): retail's `src&3` dispatch only picks load widths, the byte semantics are case-invariant; audit 36 is the missing unrolled word displacements |
| `cri/cri_801ca0f4.cpp` | `fn_801CA790` | 1216 | 9.1 | rounded two-source average `(a[k]+b[k]+1)>>1` under the same dst scatter and `src&3` alignment dispatch; retail unrolls four SWAR averages per row (audit 52, word displacements only, no calls/symbols differ) |
| `cri/cri_801ca0f4.cpp` | `fn_801CAC50` | 1632 | 7.6 | plain 16x16 byte copy under the same dst scatter, dispatched on `src&7` via jumptable_8022E498 with the retail effective-stride masking preserved (case 0 `&~7`, case 4 `&~3`, cases 2/6 `&~1`, odd cases unmasked); retail's five alignment variants are `lfd`/`stw`-unrolled or word-realigning loops (audit 127, displacements only) |
| `cri/cri_801ca0f4.cpp` | `fn_801CB2B0` | 44 | 94.4 | copies the four words at `lbl_801EBC48` (all zero in retail .rodata) to ctx+0x34..0x43; same loads/stores (audit clean), mwcc swaps the first two load registers/schedule |
### CRI slot/init block (2026-12-16, card 72)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `cri/cri_801b7d3c.cpp` | `fn_801B7D3C` | 232 | 53.2 | publishes self, checks slot state +0x188==2, fn_801CB2EC, HID2-guarded invalidate of 0x400 bytes, marks state 1; retail merges the two fn_801B57D4 error exits into one call site and unrolls the dcbi loop (audit 12, scheduling/`li` ordering only, same constants) |
| `cri/cri_801b7d3c.cpp` | `fn_801B7E38` | 616 | 64.5 | slot initialiser: same stores, sub-block wiring and calls (fn_801DE254 copy, fn_801B58E8, fn_801B3CC0, fn_801B06BC, four fn_801B7C0C, fn_801B7BF8); register allocation/scheduling of the self+offset computations differs (audit 38, aligned `addi` only, no call/symbol/displacement differs) |
| `cri/cri_801b7d3c.cpp` | `fn_801B80A0` | 268 | 51.0 | finds the first pool slot with state 1, zeroes 0x400 bytes under the HID2 guard (retail dcbi+dcbz_l), fn_801B7E38, stamps fn_801CB2F0 at +0x1300; retail unrolls the cache loop by 32 (audit 6) |
| `cri/cri_801b7d3c.cpp` | `fn_801B81AC` | 128 | 44.4 | fn_801CB2F8 plus HID2-guarded invalidate of 0xB60 bytes at the pool pointer; retail inlines/unrolls the invalidate loop (audit 3) |
| `cri/cri_801b7d3c.cpp` | `fn_801B822C` | 884 | 46.1 | build validation (832/0x2000 checks are dead in retail too and folded here, 0x5A5A5A5A magic, fn_801B57D4 trap-or-return), HID2 read kept in asm (audit's HID2 token is a dtk-text false positive, encodings match), fn_801DE318 alloc, guarded 0xB60 zeroing as memset, 16-byte config copy, table fills (0x180 zeros, 0..255, 0x180 0xFF) and slot marking; retail unrolls the byte fills and the by-8 slot loop (audit 82, displacements/call-pairing of the folded dead checks only) |
| `cri/cri_801b7d3c.cpp` | `fn_801B85A0` | 304 | 30.1 | rounded 2x2 average `(a[k]+a[k+1]+b[k]+b[k+1]+2)>>2`, 8 rows of 8 bytes to a linear dst; retail packs bytes with `rlwinm`/`rlwimi` (audit 16, load offsets and packing only, no calls/symbols) |
| `cri/cri_801b7d3c.cpp` | `fn_801B86D0` | 1004 | 6.7 | rounded neighbour average `(s[k]+s[k+1]+1)>>1` (retail SWAR per word) over 8x8, dispatched on `src&3` for load widths only; plain byte loop is case-invariant (audit 25, missing unrolled word displacements) |
| `cri/cri_801b7d3c.cpp` | `fn_801B8ABC` | 816 | 12.5 | rounded two-source average `(a[k]+b[k]+1)>>1` over 8x8, dispatched on `src&3` for load widths only (both sources shifted together); plain byte loop (audit 28, displacements only) |
| `cri/cri_801b7d3c.cpp` | `fn_801B8DEC` | 1104 | 3.8 | plain 8x8 byte copy dispatched on `src&7` via jumptable_8022D878, with the retail cases 2/6 stride masking `&~1` preserved; retail's five variants are `lfd`/`stfd`-unrolled or word-realigning loops (audit 34, load/store widths and displacements only) |
| `cri/cri_801b7d3c.cpp` | `fn_801B9268` | 712 | 31.1 | fills the 128-word table at lbl_8027E2C8 (64 fixed quantizer constants, then 0x50200x16, 0x50102x16, 0x40101x32); retail hoists every constant into callee-saved registers and unrolls the runs (audit 151, displacements/register allocation only, same values and stores) |
| `cri/cri_801b7d3c.cpp` | `fn_801B9530` | 1132 | 13.7 | fills the 0x400-byte table at lbl_8027E4C8 with shrinking runs (256x0x02, 256x0x12, 256x0x22, 128x0x33, 64x0x44, 32x0x55, 16x0x66, 8x0x77, 4x0x88, 2x0x99, 0xAA, 0xBA); retail unrolls each run 32 stores per iteration, GC/2.7 keeps the pointer-walk loops (audit 270, displacements only, same bytes in the same order) |

### Slot manager unit igMeta_800F61A8 (2026-12-15, card 13)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_800F61A8.cpp` | `fn_800F61D0` | 156 | 47.1 | entry reset walk, pending/deferred counts cleared, fn_800F758C, pool cursor cleared; loop counter materialised as a byte offset (addi 4) where retail keeps both index and offset; same calls and accesses (audit: that addi) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F626C` | 216 | 92.5 | lazy lbl_8023EC04 list append and the fn_800627B4 "simpleLightManagementState" s8 fetch/store on the ref +0x3C; the li 7 / li 0 argument loads are scheduled in the opposite order (audit: that li pair) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6344` | 200 | 87.5 | linear find in lbl_8023EC04, fn_800288A4 removal, release-and-null the list at count 0, fn_80058A3C; same calls and accesses, register allocation differs (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F640C` | 88 | 95.5 | release lbl_8023EC00 if set, then null it; same calls and accesses, register allocation differs (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6464` | 336 | 91.3 | gated by lbl_802157C0 and the lbl_802392B8 meta check, fn_8005695C test, +0x1A byte, lazy lbl_8023EC00, linear find, fn_8005B9F8 append, then fn_800F65B4(mgr, ref) per lbl_8023EC04 entry; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F65B4` | 900 | 83.8 | offsets-table grow at +0x44/+0x48, fn_80123AE8 count or +0x38-object vtable +0x50/+0x70 count (min 1), both parallel lists resized, per-item wrapper from fn_800F7CBC(fn_8005A8B4(mgr)) assigned into +0x14/+0x1C/+0x24 and both lists with the retail addRef/release order spelled out; two aligned addi constants pair differently (audit: those addi) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6938` | 520 | 60.6 | assign +0x38/+0x34 with addRef/release, manager vtable +0x50 call, both lists released and zeroed with counts cleared, +0xC zeroed, then fn_800F65B4(mgr, ref) per lbl_8023EC00 entry; same calls and accesses, the two clear loops are fused (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6B40` | 464 | 66.0 | pending (+0x18) indices resolved through the +0x10 entries and their indexed/last/default values into the out list, deferred (+0x2C) prefix copied first when +0x3C is set, changed values only (+0x24 updated), both counts reset via the fn_800282F4 resize-if-needed pattern; one aligned addi differs (audit: that addi) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6D38` | 632 | 71.9 | out list rebuilt from the +0x1C pending indices (index into +0x20, value into out, +0x28 cleared when unchanged), counts set, then +0x1C/+0x20 swapped through counted temporaries and +0x08 cleared; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F6FB0` | 792 | 70.3 | key at ref +0x10, deferred append when +0x3C==1, else sorted find in +0x24 or insert via fn_80087A38/fn_800286D8 into +0x24/+0x28, wrapper +0x10 assigned and vtable +0x74 called, entry append (with +0x18 mark when the flag is set) and fn_800F7BCC; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F72C8` | 708 | 74.8 | mode-1 pool path (fn_8012E2EC growth, wrapper +0x10 assign, vtable +0x74 with ref +0x14==0, deferred append) or sorted find then pop: +0x1C callback on the last value (only when it is the ref, in the flagged path), count decrement, +0x18 reset at equality, fn_800F7BCC; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F758C` | 196 | 71.2 | per sorted key, the entry's wrapper (+0x14) has its +0x10 released and nulled, index from the lbl_80239530 meta word at +8 through +0x44; +0x24/+0x28 counts cleared; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F7650` | 388 | 77.0 | null key returns 0; sorted find in +0x24, lazy lbl_80239530 meta ensure (fn_80091F80), entry value by the indexed/last/default rule, returns its +0x14 byte; one aligned li (-1 vs 0) differs (audit: that li) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F77D4` | 168 | 75.9 | index = ref s16 at +0xA plus +0x44[ref s16 at +8], append the ref to that entry (resize-if-needed) and fn_800F7BCC; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F787C` | 160 | 74.6 | same index as fn_800F77D4, +0x1C callback on the last value with manager +0x30, count decrement, fn_800F7BCC; same calls and accesses (audit clean) |
| `ig/igMeta_800F61A8.cpp` | `fn_800F791C` | 152 | 73.2 | index = +0x44[ref word at +8] (retail reads the full word here, unlike the s16 pair in fn_800F77D4/fn_800F787C), then the same callback/pop/fn_800F7BCC; same calls and accesses (audit clean) |
| `sdk/gx/GXDisplayList.c` | `GXBeginDisplayList` | 200 | - | 2003 drop differs from the dolsdk2004 source (0xCC vs 0xC8); same algorithm and state fields, ported from dolsdk2004 |
| `sdk/gx/GXDisplayList.c` | `GXEndDisplayList` | 212 | - | 2003 drop differs from the dolsdk2004 source (0xC4 vs 0xD4); same algorithm, ported from dolsdk2004 |
| `sdk/gx/GXDisplayList.c` | `GXCallDisplayList` | 112 | - | same algorithm, different code words from the dolsdk2004 source |
| `sdk/gx/GXTransform.c` | `GXSetProjection` | 180 | - | 2003 drop GXTransform.o differs from the dolsdk2004 source; behaviour ported from dolsdk2004 |
| `sdk/gx/GXTransform.c` | `GXSetProjectionv` | 192 | - | 2003 drop differs (0x9C vs 0xC0); same projection state update |
| `sdk/gx/GXTransform.c` | `GXLoadPosMtxImm` | 80 | - | retail uses paired-single stores; C FIFO writes reproduce the same data |
| `sdk/gx/GXTransform.c` | `GXLoadNrmMtxImm` | 80 | - | retail uses paired-single stores; C FIFO writes reproduce the same data |
| `sdk/gx/GXTransform.c` | `GXLoadTexMtxImm` | 180 | - | retail uses paired-single stores; C FIFO writes reproduce the same data |
| `sdk/gx/GXTransform.c` | `GXSetViewportJitter` | 260 | - | 2003 drop inlines __GXSetViewport; C version writes the same XF register |
| `sdk/gx/GXTransform.c` | `GXSetViewport` | 36 | - | wrapper calling GXSetViewportJitter(..., 1); was mislabelled GXGetViewportv |
| `sdk/gx/GXTransform.c` | `GXSetScissor` | 144 | - | same SU scissor registers, different schedule |
| `sdk/gx/GXTransform.c` | `GXSetScissorBoxOffset` | 64 | - | same offset register, different schedule |

### CRI bitstream/sample decoder (2026-12-15, card 34)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `cri/cri_801bd824.cpp` | `fn_801BD824` | 17560 | 7.1 | zeroes 32 doubles at state+0x1C, generic table decode (negative-peek, short-table 11/13/14/15/16/17-bit and big-table paths at stream+0x10..0x28), then loops on the top peek byte through the retail jump table: 86 blocks emitting 1-2 samples (entry offsets from the +0x2C table, constant multipliers 3/5/7/9 x +0x24, per-sample sign, retail lbzu entry advances) or re-decoding (bytes 0-3, 32-39; bytes 4-7 use the big-table 0x40 path only), bytes 128-191 consume 2 bits and finish; sample = (float)((sign ? -1 : 1) * (((q*coef)>>4 - 1) \| 1)) * scale[idx] into +0x1C (the retail 2^52 int-to-double magic), stream words/bitpos stored back to stream+0/4/8/0xC, returns last index negated unless it equals the first; table-driven loop here instead of the 256-case switch (audit 138: only unroll-form displacements — retail lbz/lbzu entry offsets and addi-accumulated stream-pointer offsets vs the loop's indexed forms, plus 9 aligned pairing artifacts; verified bitwise vs a PPC-subset emulator of the retail asm on 300+ random inputs covering 172 peek bytes / 74 blocks and all initial decode paths) |
| `cri/cri_801c1cbc.cpp` | `fn_801C1CBC` | 16944 | 59.0 | CRI bitstream/Huffman decoder: leading nibble decode, then a 256-way peek dispatch (retail jumptable_8022DC98) whose 86 bodies emit one or two coefficients `floatTable[idx] * (float)((((scale*factor)*byteTable[idx])>>4 - 1)|1)` (negated per opcode sign) at cursor-read signed-byte indices, consume 2-8 bits (opcodes 128..191 finish after 2 bits), with variable-bit preambles for opcodes 0..7 and 32..39 decoding cursor offset/value/sign/bits from the peeked word and halfword/word tables; same field accesses and float stores, the helpers are expanded per body as in retail (always_inline, 4114 vs 4236 insns), register allocation and load order differ (audit 101: the lwz 0x34..0x158 series is the audit's linear addi-chain accumulation across the 86 bodies, lbzu cursor advances are lbz+addi here, and the few aligned li/addi constants pair across bodies whose layout order differs); verified against a Python model of the retail asm on a host harness (all 256 opcodes forced plus random seeds, identical arena/return) |
### Engine ordering pass igA_80129570 (2026-12-16, card 192)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_80129570.cpp` | `fn_80129570` | 80 | 95.2 | table comparator; GC/2.7 materialises the global as `lis; addi; lwz` where retail folds it to `lis; lwz`, and schedules the two index loads in the other order (audit clean) |
| `ig/igA_80129570.cpp` | `fn_801295C0` | 60 | 93.8 | same global addressing and index order as `fn_80129570`; the `divw 12` is identical (audit clean) |
| `ig/igA_80129570.cpp` | `fn_801295FC` | 108 | 100.0 | index delta first, float tie-break; same instructions, only register numbers differ (audit clean) |
| `ig/igA_80129570.cpp` | `fn_80129668` | 212 | 98.1 | releases the +0x64/+0x20 list entries and clears it; four bytes shorter, register allocation only (audit clean) |
| `ig/igA_80129570.cpp` | `fn_8012973C` | 44 | 100.0 | forwards self->_08->_0C to fn_800F6B40; same 11 instructions with other registers (audit clean) |
| `ig/igA_80129570.cpp` | `fn_80129768` | 1344 | 94.6 | dependency walk over the package graph; retail reloads the list pointer at each guarded access (18 more instructions), every aligned instruction has the same operands (audit clean) |
| `ig/igA_80129570.cpp` | `fn_80129CA8` | 1032 | 93.0 | quicksort partition; the same guarded swaps and pivot scans, retail repeats list loads (18 more instructions), operands align (audit clean) |
| `ig/igA_80129570.cpp` | `fn_8012A0B0` | 156 | 100.0 | two-element sort path; same instructions, other registers (audit clean) |
| `ig/igA_80129570.cpp` | `fn_8012A14C` | 288 | 97.3 | insertion sort; the swap is written as an explicit `slot[-1]` pair so the retail `stw -4(base)` shape is reproduced (audit clean) |
| `ig/igA_80129570.cpp` | `fn_8012A26C` | 332 | 94.3 | five vtable calls plus two list appends; same call slots (0x74/0x78) and accesses (audit clean) |
| `ig/igA_80129570.cpp` | `fn_8012A3B8` | 2468 | 95.9 | the ordering pass itself; one aligned `lwz` pairs retail's list capacity (+0xC) with ours (+0x8) after alignment drift, every struct offset was re-checked against the draft and the frame is 16 bytes larger (audit 617/643) |
| `ig/igA_80129570.cpp` | `fn_8012AD5C` | 184 | 100.0 | appends _24 and _28 to the +0x08 list; same instructions, other registers (audit clean) |

Fuzzy is the audit-normalised instruction ratio (aligned matching instructions over
the retail count, registers renamed), not a raw objdiff word score: these functions
differ almost entirely in register allocation, which makes the literal word score
near zero even for identical instruction sequences.
| `rel/auto/tu_294610.cpp` | `fn_1_294668` | 304 | 59.6 | same calls, field offsets and flag tests (audit clean), but GC/2.7 schedules the u32->f32 conversion and the point store differently and is 12 bytes shorter |
| `rel/auto/tu_294610.cpp` | `fn_1_294798` | 1732 | 44.2 | m2c transliteration of the grid march; audit clean apart from literal-pool offsets and one aligned `addi` (the +0x14 subobject pointer), 455 vs 433 instructions from register allocation and loop scheduling |
| `rel/auto/tu_294e8c.cpp` | `fn_1_294E8C`, `fn_1_294E94`, `fn_1_294E9C`, `fn_1_294EA4`, `fn_1_294EAC` | 8 each | n/a | these are compiler-generated this-adjusting vtable thunks in retail (`addi r3,r3,-0x14; b target`); mwcc 2.7 never emits a sibling call from C (tried void/int returns, -O3/-O4/-O4,p), so ours keep a stack frame (0x24 each) |
| `rel/auto/tu_294e8c.cpp` | `fn_1_294EB4` | 320 | 82.6 | same base init, vptr pair (`lbl_1_data_36C0C` then `lbl_1_data_36BCC`), transform copy through fn_1_294FF4 and +0x1D0 clear; audit clean apart from the negative save-area slots it cannot attribute to the stack, 70 vs 80 instructions |
| `rel/auto/tu_294e8c.cpp` | `fn_1_294FF4` | 172 | 43.8 | same math and stores (audit clean): retail keeps the centre in a stack array (stores it to r1+0x10 and never writes it back), ours keeps it in registers and writes it through the centre pointer; the w slots hold an uninitialised FPR in retail, a defined 0 here |
| `ig/igA_800E99E0.cpp` | `fn_800E99E0` | 276 | 89.1 | stream setup: same early-out on +0x0C, flag init (+0x1C from the descriptor, +0x14 size, dirty +0x30), the `(flags>>20)&3` -> `|= 2` fixup, fn_8005A6D8(self,19,4) data alloc, fn_800D8D14 +0x4C base, the owner vtable +0xC4 stream alloc when bit 22/23 is set, the count*36 advance, the 12-byte step-back for flag 2 and the +0xE8 virtual call; mwcc colours self/descriptor the other way round (r30/r31 vs r31/r27) and schedules the argument loads differently (audit clean) |
| `ig/igA_800E99E0.cpp` | `fn_800E9DDC` | 112 | 89.9 | handle setter: dirty, the four bytes of the packed colour in little-endian order and fn_800AF294(bytes,0) into data->+0x08[index]; only the byte-extract/store scheduling differs (audit clean) |
| `ig/igA_800E99E0.cpp` | `fn_800E9EA0` | 68 | 81.2 | handle getter: fn_800AF394(bytes,0,data->+0x08[index]) then fn_800AF294(bytes,1); mwcc schedules the `li r4,0` before the ptrs load, retail after (audit clean) |
| `ig/igA_800E99E0.cpp` | `fn_800E9EE4` | 56 | 85.4 | unpack handle i through fn_800AE3C0(v,0,data->+0x08[index]); only the prologue/load scheduling differs (audit clean) |
| `ig/igA_800E99E0.cpp` | `fn_800E9F98` | 832 | 83.0 | attribute descriptor fill: same 9-way type switch (positions, stream normal/colour with the 36/12 stride rule, 4-byte handles, texcoord rows, two matrix bases with their component counts, and the two interleaved components with their 0 fallback), same +0x0C default count and +0x18 clear; mwcc rotates the four live registers (self/desc/selector/index: retail r28/r29/r30/r31, ours r29/r30/r28/r31) so most instructions pair differently (audit clean) |
| `ig/igA_800E99E0.cpp` | `fn_800EA2E4` | 332 | 98.2 | dirty flush: same meta +0x58 call, the seven range tests (pos, stream with the *3 for bit 22, handles, the two matrix bases with their nibble counts, the texcoord pointer loop and the +0x3C range) each followed by DCStoreRangeNoSync with the same length, then PPCSync/fn_8018E7D8 and dirty=0; mwcc puts self in r30 and the meta word in r31 (retail r31/r30), one mullw operand order differs (audit clean) |

### Engine render-state unit (2026-12-16)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_800E4B5C.cpp` | `fn_800E4B5C` | 48 | 25.0 | dst-alpha setter: same two field stores and `GXSetDstAlpha` call; mwcc truncates the enable into r0 before the stores, retail stores first and truncates into r3 |
| `ig/igA_800E4B5C.cpp` | `fn_800E4BC8` | 352 | 12.5 | meta-field binding constructor: same base-ctor call, three getMeta + find-by-name sequences and addRef/release copies; register allocation (self/arg/name base) and the name-base hoist differ |
| `ig/igA_800E4B5C.cpp` | `fn_800E4D28` | 516 | 90.7 | point-size/texture setup: same GX calls, point-size conversion, flag test and field stores; slots of the 0x188 object's long vtable go through a raw slot view, retail loads the vptr into r12 |
| `ig/igA_800E4B5C.cpp` | `fn_800E4F2C` | 288 | 91.7 | teardown twin of `fn_800E4D28`: same calls and stores; the same vtable-view vptr difference |
| `ig/igA_800E4B5C.cpp` | `fn_800E50CC` | 36 | 77.8 | point-size setter: same stores and `stfsx`; retail stores the size before loading the scale constant, mwcc loads the constant first |
| `ig/igA_800E4B5C.cpp` | `fn_800E50F0` | 220 | 89.1 | handle assignment plus two-way dispatch: same addRef/release and fallback call; the slot 0x54 virtual loads the vptr into a scratch register first |
| `ig/igA_800E4B5C.cpp` | `fn_800E51CC` | 60 | 33.3 | mode/flag predicate with the same bit extracts after the MSB-numbered `extrwi` fix; branch polarity and the mode register differ |
| `ig/igA_800E4B5C.cpp` | `fn_800E5250` | 72 | 88.9 | vtable-slot forwarder: same `rlwinm.` flag test and virtual/fallback pair; the prologue schedules the handle load after the LR store |
| `ig/igA_800E4B5C.cpp` | `fn_800E5328` | 72 | 88.9 | vtable-slot forwarder: same shape as `fn_800E5250`, same prologue scheduling difference |
| `ig/igA_800E4B5C.cpp` | `fn_800E5370` | 72 | 88.9 | vtable-slot forwarder with a second forwarded argument (retail keeps it in r5); same prologue scheduling difference |
| `ig/igA_800E4B5C.cpp` | `fn_800E540C` | 104 | 92.3 | vector getter: same branch on the handle flag, virtual call or default float pair; only the prologue schedule differs |
| `ig/igA_800E4B5C.cpp` | `fn_800E5474` | 92 | 78.3 | vector getter returning the default table: same branch and calls; mwcc keeps the handle in r6 where retail uses r7, plus the prologue schedule |
| `ig/igA_800B4F90.cpp` | `fn_800B4F90` | 15408 | 23.75 | primitive renderer: same fn_80007024/fn_800A6E3C/fn_800A8D9C chunked-quad conversion (0x98 opcode, GXBegin per quad), same indexed/sequential GXBegin(mode,+0x550,count) push, stream getters with slot-0x58 calls, slot-0x340 calls and lbl_8023A278[2] bump, fn_8005A8B4 grow + fn_800B4188/fn_800B4284 skinning, and the same FIFO store order/sizes (float, colour stw-equivalent, byte/halfword fallbacks by the <0xFF ref+0xC test); retail's per-format switch bodies (22 cases x2) and paired-single bone transforms are collapsed to bit-driven group emission and scalar M*v, so loop increments and psq_l loads differ (audit score 18, no call/symbol/vtable diffs) |

### Scene registration unit igMeta_800FE7FC (2026-12-16, card 63)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_800FE7FC.cpp` | `fn_800FE7FC` | 56 | 99.3 | forwards arg0 to arg1's vtable +0x88 slot; same call and slot, register scheduling differs (audit clean) |
| `ig/igMeta_800FE7FC.cpp` | `fn_800FE834` | 236 | 48.2 | last entry value's +0xC matrix (identity matrix when empty) through host vtable +0x5C into fn_801167A4(arg, host, mat, mgr, pair) with retail's r7:r8 pair forwarding spelled out; mgr +0x44 load scheduling differs (audit 2) |
| `ig/igMeta_800FE7FC.cpp` | `fn_800FE920` | 108 | 98.0 | fn_800FE118(arg1,arg0) result copied by fn_800A6E3C to arg1+lbl_8024091C offset, then fn_800FE6E4(tmp,arg1,arg0) returned; same calls/accesses (audit clean) |
| `ig/igMeta_800FE7FC.cpp` | `fn_800FE98C` | 252 | 73.7 | host vtable +0x5C pair forwarded to arg vtable +0x90 as (lo,hi,lo) per retail registers, entry last-value matrix or identity copied to arg+lbl_80240924 offset, then fn_800FE834; mgr +0x44 load scheduling differs (audit 1) |
| `ig/igMeta_800FE7FC.cpp` | `fn_800FEA88` | 280 | 77.5 | arg vtable +0x80 call, per +0x1C list item: fn_80114EC4, pool +0x48 wrapper with vtable +0x74(item+lbl_80240924 offset, index), fn_800F77D4/fn_800FE98C/fn_800F787C registration cycle; same calls/accesses (audit clean) |
| `ig/igMeta_800FE7FC.cpp` | `fn_800FEBA0` | 412 | 81.7 | entry last-value matrix (or lbl_802399F0) through fn_800A67F4/fn_800F9738, pool +0x48 wrapper addRef/release into arg +0x3C, matrix to wrapper +0xC from host +0x64, fn_801362B8 result mapped 2-or-0; aligned li scheduling differs (audit 3) |
| `ig/igMeta_800FED3C` | `fn_800FED3C` | 508 | 61.1 | per ref in arg +0x20 list: slot from s16 pair through mgr +0x44, entry +0x18 marked when negative, append + fn_800F7BCC; optional fn_800F6D10/fn_8002878C flush on arg +0x24 byte, fn_801362B8, reverse pop with +0x1C callback only when last==ref and +0x18 reset at equality; retail walks the list by pointer (audit 4: pointer-walk addi/loads) |
| `ig/igMeta_800FEF38` | `fn_800FEF38` | 456 | 54.0 | same shape as fn_800FED3C without the +0x18 marking/reset, and the reverse-pop +0x1C callback fires unconditionally on the last value; retail walks the list by pointer (audit 4: pointer-walk addi/loads) |
| `ig/igMeta_800FF100` | `fn_800FF100` | 1044 | 80.1 | gated on arg +0x24 byte and +0x14 bit 0x20; lbl_802397C0 entry count selects the pool +0x58/+0x5C rebuild through fn_800936D8, fn_8005BAB8/fn_800281F0/fn_8004B244 sizing, fn_8009C258 and per-element matrix copies, or the lbl_802397E0 entry-value byte test with pool +0x48 wrapper; fn_8012AF7C then unregistering in both arms; same calls/accesses (audit clean) |
| `ig/igMeta_800FF514` | `fn_800FF514` | 800 | 81.9 | per arg +0x20 node gated by fn_801252BC: fn_801252A8 object gets fn_80125294 source through identity+entry matrix (vtable +0x74), node elements registered, mode +0x38 0/1 fn_80136080 dispatch, reverse unregister when +0x28 byte clear; outer reverse pass when set; one aligned cmpwi differs (audit 2) |
| `ig/igMeta_800FF834` | `fn_800FF834` | 76 | 98.9 | fn_800FE118(arg1,arg0) discarded into fn_800FE6E4(tmp,arg0,arg1) and returned; swapped argument order vs fn_800FE920 preserved; same calls (audit clean) |
| `ig/igMeta_800FF880` | `fn_800FF880` | 372 | 92.7 | fn_8012B714(host +0x44, mgr), entry-value matrix combined with host +0xA4 into a local matrix, per arg +0x1C item fn_800AD8E4 through lbl_802394EC offset stored at +0x74.. and fn_800AD880 through lbl_802394FC offset at +0x80.. when mode +0xC is 0 or 2; same calls/accesses (audit clean) |
| `ig/igMeta_800FF9F4` | `fn_800FF9F4` | 176 | 76.7 | fn_8012973C(host +0x44, mgr), fn_80105698 state: 0 flushes arg +0x20 list through fn_8002878C, 1/4 return 0, else fn_801362B8 mapped 2-or-0; aligned li scheduling differs (audit 3) |
| `ig/igMeta_800FFAA4` | `fn_800FFAA4` | 180 | 87.4 | fn_800F6FB0(mgr, ref, 0) per arg +0x20 ref, fn_801362B8 discarded, fn_800F72C8(mgr, ref, 0) in reverse; same calls/accesses (audit clean) |
| `ig/igMeta_800FFB58` | `fn_800FFB58` | 280 | 78.7 | arg +0x34 floats transformed by fn_800AD8E4 with entry-value matrix +0xC, squared length (zz left in f2 as fn_801173DC's second float arg) gate, then fn_80136080 mapped 2-or-0; aligned li scheduling differs (audit 3) |

### DOL frustum-cull unit igA_8010D00C (2026-12-15, fac-free2)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_8010D00C.cpp` | `fn_8010D054` | 612 | 59.8 | eight box corners transformed by the +0x1DC matrix basis rows with the same fold order per corner; mwcc schedules the paired loads/stores and colours the float temporaries differently (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010D2B8` | 3040 | 16.2 | clip-plane classification: all-negative-w early-out, per-corner six-bit sign masks accumulated OR/AND over the eight corners, and the lbl_80218260-scaled retry returning 5; same constants and returns 1/2/3/5, but mwcc's register allocation for the unrolled sign-bit extractions differs throughout (audit: one aligned li) |
| `ig/igA_8010D00C.cpp` | `fn_8010DE98` | 404 | 88.0 | meta-slot entry lookup through +0x44/+0x10 with the index/last/fallback picker, +0x21C/+0x220 cache check refreshing via fn_8010D00C, corner transform and classify; register allocation and scheduling differ (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010E02C` | 380 | 91.3 | modes 1/5 swap the lbl_8023F720 dispatch object into the +0x1C holder with addRef/release both ways and dispatch through the +0x10 table, mode 3 dispatches directly; only scheduling of the return-value setup differs (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010E1A8` | 256 | 77.6 | flag 0x200 gate, virtual slot 0x4C answer equal to lbl_80239928 selecting the +0x0C object or the reset +0x1D8 box rebuilt by fn_800B106C, then fn_8010DE98/fn_8010E02C; defined before its callees so mwcc cannot inline them (retail calls), register allocation differs (audit clean) |
| `ig/igMeta_80136080.cpp` | `fn_80136080` | 204 | 92.2 | handler dispatch: flag byte at +8 gates the handler at +0xC (0/meta-match falls through to the +0x1C table dispatch indexed by obj+0x18, other non-2 returns 0, 2 goes through the lbl_80240A60 meta check to fn_801362B8 mapped 2->2 else 0); same 51 instructions, GC/2.7 schedules the entry `mr r29,r3`/`mr r30,r4` before the flag load where retail loads the flag first (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010D054` | 612 | 14.9 | 8 box corners = matrix * (min + extent axes), same operations in a different schedule (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010D2B8` | 3040 | 31.3 | frustum outcode test (w-behind, OR/AND of 6 sign bits, scaled inner test), loop-free; retail round-trips each sign through the stack (audit: only an aligned li constant differs) |
| `ig/igA_8010D00C.cpp` | `fn_8010DE98` | 404 | 88.0 | selector lookups, matrix refresh, box extent, fn_8010D054 + fn_8010D2B8; same calls and accesses (audit clean) |
| `ig/igA_8010D00C.cpp` | `fn_8010E02C` | 380 | 63.6 | dispatch on visibility 1/3/5 with the +0x1C reference swap; same calls (audit: only an aligned li constant differs from branch layout) |
| `ig/igA_8010D00C.cpp` | `fn_8010E1A8` | 256 | 0 | box from child (getMeta match) or float_max reset + fn_800B106C, then DE98/E02C or direct dispatch; same calls (audit: only an aligned li constant differs from branch layout) |
| `auto/tu_0846cc.cpp` | `fn_1_846CC` | 308 | 95.6 | same fn_1_84000 calls, row stride 0xF and switch arms; register allocation/scheduling differ |
| `auto/tu_0846cc.cpp` | `fn_1_84800` | 600 | 93.1 | same nested-switch counting and fn_1_84000 calls; register allocation/scheduling differ |
| `auto/tu_0846cc.cpp` | `fn_1_84A58` | 52 | 95.4 | same fn_1_84000(self+8, index*2) zero test; return-value conversion scheduling differs |
| `auto/tu_0846cc.cpp` | `fn_1_84A8C` | 56 | 95.7 | same fn_1_84000(self+8, index*2+1) zero test; return-value conversion scheduling differs |
| `auto/tu_0846cc.cpp` | `fn_1_84BD0` | 72 | 99.4 | same fn_1_840F4 calls on +8 then +4 and sum; register allocation differs |
| `auto/tu_084c80.cpp` | `fn_1_84C98` | 108 | 99.6 | same slot-0x2C call on the +0 object with the +8 table, fn_80006E00 gate; register scheduling differs |
| `auto/tu_084c80.cpp` | `fn_1_84D6C` | 52 | 65.8 | same byte select (index*0xF-1 plus both pointer values) and 0xFF-to-0 map; GC/2.7 folds the -1 into the lbz displacement instead of retail subi+lbzx |
| `auto/tu_084c80.cpp` | `fn_1_84DA0` | 100 | 80.4 | same 0xF-scan for the smallest non-zero byte and return index+1; table word reloaded in the loop, register allocation differs |
| `auto/tu_084c80.cpp` | `fn_1_84E04` | 148 | 78.9 | same fn_1_84800(progress, i+1, mapped byte) per cell; table word reloaded per iteration, register allocation differs |
| `auto/tu_084c80.cpp` | `fn_1_84E98` | 72 | 97.8 | same first-non-0xFF scan over the 0xF row; row recomputation hoisted |
| `auto/tu_084c80.cpp` | `fn_1_84EE0` | 576 | 90.0 | same CSV load (fn_1_6EE4/fn_1_179780/fn_1_179B38), 0xFF fill, 0x2C-stride name search and slot-0x20 allocation; register allocation/scheduling differ |
| `auto/tu_085150.cpp` | `fn_1_85150` | 84 | 99.5 | same slot-0x1C call with 0x28 and fn_1_858A4(result, self) fallback; register allocation differs |
| `auto/tu_085204.cpp` | `fn_1_8526C` | 896 | 69.2 | same CSV load, four mode-string compares at F020+0x2C..0x48, per-record stores and float columns; GC/2.7 keeps a record pointer instead of retail's separate byte offsets, register allocation/scheduling differ |
| `auto/tu_0e7bf0.cpp` | `fn_1_E7BF0` | 572 | 88.3 | same flow: list walk with the slot-0x34 test (`fn_1_20900`, `fn_1_E8644` on a positive high word), element loop with the slot-0x20 call and the `fn_8003D81C` check, PVS string table and refcount release; stack layout differs (retail dead 8-byte slot, buffer offsets), register allocation r24-r31 differs, and the format-string `addi` is scheduled before the element `addi` |
| `ig/igA_8012AE14.cpp` | `fn_8012AF7C` | 1220 | 85.3 | same calls and accesses (audit clean): fast path to the holder vector, pooled-entry allocation/reuse, squared-distance store and the deferred/+0x18/+0x1C routing; GC/2.7 rematerialises the lbl_80241C50 lazy-global bases and colours the callee-saved set differently |
| `ig/igA_8012AE14.cpp` | `fn_8012B440` | 460 | 98.1 | same calls and accesses (audit clean): meta-offset entry append with refcount assign, or the 1/2/many list append; only the callee-saved colouring is rotated (r28/r30 and r29/r30 swaps) |
| `ig/igA_8012AE14.cpp` | `fn_8012B60C` | 264 | 88.2 | same calls and accesses (audit clean): lazy lbl_80241FB8 meta, scene-table last element into entry+0x14, fn_800F6D38, then fn_8012B440; retail's cntlzw/extrwi last-element test and lazy-global materialisation differ |
| `ig/igA_8012AE14.cpp` | `fn_8012B714` | 220 | 82.8 | same calls and accesses (audit clean): scene-table last element (lbl_80239590 used directly) pushed onto owner+0x24's vector, then the source +0x1C vector appended; retail reloads the holder base for the second call and uses the cntlzw/extrwi last-element test, arg registers are swapped |
| `ig/igA_8012AE14.cpp` | `fn_8012B8F8` | 484 | 88.5 | same calls and accesses (audit clean): deferred-group end copies the first +0x1C element's +0x14/+0x18, routes the deferred entry by +0x71/+0x72 and releases it; register allocation and block layout differ (ours is 5 instructions shorter) |
| `cri/cri_801bd824.cpp` | `fn_801BD824` | 17560 | 7.1 | MPEG-1 style block decoder (run/level VLC to dequantised floats): retail jumps through a 256-entry table (jumptable_8022D898) to 86 hand-unrolled one/two-coefficient handlers; ours expresses them as a generated `kFast[256]` parameter table (bits, zig-zag offsets, multiplier 2*level+1, sign, loop/exit) plus one loop, with the generic long-code decoder and escape code shared by the first symbol and handlers 0x00..0x07/0x20..0x27 (audit differences are the unrolled copies and retail's stfd zero-fill); bitstream words read bytewise |
| `rel/rel_14283c.cpp` | `fn_1_14283C` | 248 | 100.0 | zlib 1.1.3 inflate_blocks_free with inflate_blocks_reset inlined; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_142934` | 116 | 100.0 | zlib 1.1.3 inflate_codes_new; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_1429A8` | 2364 | 100.0 | zlib 1.1.3 inflate_codes; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_1432E4` | 52 | 100.0 | zlib 1.1.3 inflate_codes_free; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_143318` | 1132 | 100.0 | zlib 1.1.3 inflate_fast; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_143784` | 128 | 100.0 | zlib 1.1.3 inflateEnd; byte-identical |
| `rel/rel_14283c.cpp` | `fn_1_143804` | 476 | 92.3 | zlib 1.1.3 inflateInit_ (inflateInit2_ with w=15); inflateEnd is inlined as in retail and inflate_blocks_free stays a call (`#pragma dont_inline`, as retail), the remaining delta is the `mode = nowrap ? 7 : 0` ternary: retail branches, mwcc here folds it branchless (0x1E8 vs 0x1DC) |
| `rel/rel_14283c.cpp` | `fn_1_1439E0` | 1472 | 100.0 | zlib 1.1.3 inflate; five message-pointer `addi` offsets differ by 0x54 because the unit's string data is placed later in the linked data section than retail's (99.99) |
| `rel/rel_14283c.cpp` | `fn_1_143FA0` | 1212 | 95.1 | zlib 1.1.3 huft_build with BMAX 15 (retail's c[15]/u[15] bounds confirm it); same instruction shapes and stack layout, register allocation differs (0x4C0 vs 0x4BC) |
| `cri/cri_801bb2c0.cpp` | `fn_801BB2C0` | 180 | 88.2 | fills lbl_8027F388 (0x1106/0x1205/0x1A05/0x105, 0x803x4, 0x202x8, 0xA01x16; the cmpwi-guarded last run is unconditional retail-side); same stores/displacements, constant load order differs (audit 18) |
| `cri/cri_801bb2c0.cpp` | `fn_801BB374` | 956 | 42.2 | fills lbl_8027F408 (128 entries) and lbl_8027F3C8 (32): 0x240 run with 0x23B/0x22B slots, decreasing-base `v\|0xB`, `v\|0xA` pairs, masked 8-entry groups (0xF0 down) and the 0x90/0x80 tails; every entry verified against a simulation of the retail stores (audit 194, aligned li/sth scheduling and store displacements only, no call/symbol differences) |
| `cri/cri_801bb2c0.cpp` | `fn_801BB730` | 964 | 44.5 | same skeleton for lbl_8027F548/lbl_8027F508 with the alternate masks (0xA80B pairs, 0x880A/0xA809 groups, 0xA808 tail); entries verified against retail-store simulation (audit 74, displacements/scheduling only) |
| `cri/cri_801bb2c0.cpp` | `fn_801BBAF4` | 1468 | 48.8 | fills lbl_8027F6C8 (256 entries: 0x240 runs, 0x440D/0x40C pairs from 0x210, 0x440C/0x40B pairs, 0x440A/0x409 groups from 0xF0, 0x4409/0x408 tails) and lbl_8027F648 (64); entries verified against retail-store simulation (audit 274, aligned li/sth scheduling and store displacements only) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC0B0` | 556 | 54.1 | runs the thirteen table builders in order, writes the 22-entry pointer table at lbl_8027E2C8+0x1600, then (arg non-null) copies the table heads via fn_801DE254 and rewrites the leading pointers into the arg block; same calls, displacements and copy sizes, register allocation differs (audit 67) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC2DC` | 32 | 24.3 | always returns 0: retail computes the signed-lt idiom on (0x5B0, 0x5B0) by xor/srawi/and/subf/srwi; ours folds to `return 0` (audit 3) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC2FC` | 124 | 26.1 | q = arg1 / word[self+0x1D8]; out = (divisor*8 + q*8*halfC, divisor*16 + q*16*halfE) from geom+0xC/+0xE; same loads/stores, ours uses hardware divw where retail calls software div (differs only on the divisor-0 / INT_MIN trap edges; audit 4) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC378` | 80 | 93.0 | signed byte pair at self + arg1*2 + 0x1344 scaled by geom halves into out (same formula as BC2FC); same loads/stores, register allocation differs (audit clean) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC3C8` | 128 | 60.9 | zeroes self+0x314, replays the hook at self+0x2A8 publishing counters end-limit+1..end-1 in self+0x308, restores self+0x308; same calls and offsets, register allocation differs (audit clean) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC448` | 1420 | 5.2 | plane copies: group 1 four rows of two 8-byte chunks (stride stepC*16, halves stepC*8 apart, step = halfC/8 signed-div idiom), group 2 sixteen 16-byte rows (stride stepE*8); retail uses lfd/stfd chunks with dcbz on the aligned path, plain byte copies here (audit 4, float load/store displacements only) |
| `cri/cri_801bb2c0.cpp` | `fn_801BC9D4` | 136 | 0.0 | countdown loop (entry decrement first, so count 1 runs zero passes): hook at self+0x290(counter - self+0x308, stack out, self+0x234, self+0x244, forwarded r7) then fn_801BC448; same calls/displacements, one aligned addi pairing differs (audit 4) |
| `cri/cri_801bb2c0.cpp` | `fn_801BCA5C` | 1016 | 7.6 | six planes from table+4 {dst,stride}: dst u8[k] = clamp((srcA8[k] + srcB8[k] + 1 + 2*srcC16[k]) >> 1) (srcC16 only when the per-plane left-shifted flags sign bit is set), sources advance 8/half-plane (srcC 0x80/plane always); retail's paired-single qr4/qr5 loads, adds and aligned/misaligned unrolled variants vs the byte loops (audit 63) |

### Boot state step fn_1_12A0 (2026-12-15, card 54)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_12a0.cpp` | `fn_1_12A0` | 4324 | 92.0 | boot state switch on mgr+0x60 (cases 0..15): same calls, arguments, vtable +0x1C/+0x2C slots and field offsets per case, next-state words queued from lbl_1_data_488; only register colouring (arg0/e78 swapped vs retail) and five hoisted `dat+off` name-address addis differ (audit 1081/1087 insns) |

### Hot race-HUD voice-cue unit (2026-12-15, card 58)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_5d6c8.cpp` | `fn_1_5D6C8` | 8688 | 40.1 | per-frame HUD voice-cue driver: delta/clamped-speed widgets at +0xC38/+0xC4C, the +0x968..+0xCE0 enable widgets, mode-id cues fn_1_1035B0 and one-shots fn_1_1031B8/fn_1_103380/fn_1_1032D0/fn_1_103308 on lbl_1_data_B318 names, group-4 lap cues timed by the +0x10/+0xC counter, and the tail overtake scan over the lbl_1_bss_14254 list (fn_1_E340/fn_1_1F9D8 begin/end, lap diff vs 0.02/0.01, angle vs 2.1); the character->voice and character->group switches are factored into outlined helpers where retail inlines a jump table at every site, enable conditions are single combined expressions, and the unsigned int->float 2^52 magic folds differently (audit 42, aligned li/addi/lbz pairing artifacts only; no call, symbol, vtable or displacement differences) |

### Slot-reference owner unit igMeta_800FCF50 (2026-12-16, card 60)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_800FCF50.cpp` | `fn_800FD04C` | 76 | 99.6 | fn_800A6E3C(self+0x64, arg) then fn_800A82D4(local, self+0xA4, arg); one-word schedule difference (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD168` | 708 | 69.9 | assign +0x3C, then factory replacements for +0x24/+0x20 (null case) or wrapped objects with the retail igRef addRef/release transfer spelled out; fn_800FD098(self, _24, _20) when changed; register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD42C` | 152 | 94.7 | pool grow, vtable +0x74(arg, index), fn_800F77D4; the pool-alloc sequence is a shared inline helper (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD4F4` | 504 | 70.9 | two lazy-meta vtable +0x5C calls on the entry defaults (or fn_800FD42C in the null case, inlined by GC/2.7 where retail calls it), optional vtable +0x74, v0x05C pair stored into the +0x150 ref, entry append and fn_800F7BCC; register allocation differs (audit: one aligned addi) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD6EC` | 120 | 97.5 | append the (first, second) pair to the +0xF0 array with 8-byte elements; schedule difference only (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD764` | 220 | 78.5 | fn_800FD4C4, optional vtable +0x78, entry callback/pop and fn_800F7BCC, fn_80136150; register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD854` | 88 | 90.9 | strcmp of the two +8 name pointers with the lbl_801FC674 empty-string fallback; schedule difference only (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD8AC` | 336 | 80.1 | named-map insert: fn_80028924 find, else fn_800289FC + fn_800286D8 into +0x104/+0x108 with a fn_8011D55C value, then fn_8005B9F8; igRef stack temporaries spelled out, register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FD9FC` | 436 | 89.2 | named-map pop: release the popped stack top, fn_800288A4 removal and null the slot, parallel +0x104/+0x108 removal when the stack empties, key not released on the not-found path (as retail); register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FDBB0` | 304 | 72.5 | key built through fn_8005A8B4(self), empty name (+0xC == 0) or not-found returns null after releasing the key, else the stack top; register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FDCE0` | 188 | 80.8 | bit test over the _20 words for each _1C value, fn_80136080 result 1 returns 0 / 2 returns 2; the word index is spelled words[i >> 5] where retail computes the byte offset ((i >> 3) & ~3) (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FDD9C` | 116 | 92.1 | flag bit 0x20 early-out, paired v0x05C result passed as the (ignored) extra register arguments of fn_80119898 (its asm reads only r3), tail fn_800FF100 (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FDE10` | 152 | 94.0 | same paired v0x05C into fn_8011A52C (only r3 read), fn_800F77D4 before and fn_800F787C after the fn_800FF100 tail (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FDEA8` | 624 | 85.1 | entry default through fn_800AD8E4, frsqrte-Newton sqrt (lbl_801E7B58/60 constants), distance bands at +0x58/+0x5C into fn_8011BF54 modes 0-3, tail fn_800FF100; the switch checks case 1 first and the lbl_80239590 global load is folded into the lwz offset (audit: those two) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FE118` | 1484 | 72.9 | mode dispatch (0 / 1-8 / 9-16 / 17+) over the three pools with prototype copy via fn_800A67F4 or vtable +0x74, registration and the +0x64 assignment shared as helpers; register allocation differs (audit clean) |
| `ig/igMeta_800FCF50.cpp` | `fn_800FE6E4` | 280 | 64.4 | same mode dispatch as fn_800FE118, entry callback/pop and fn_800F7BCC, returns 2 only when fn_801362B8(owner) is 2; cmpwi check order and register allocation differ (audit: that cmpwi pair) |

### HUD widget pulse and element state machine (2026-12-16, card 64)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/equiv_eb5ac.cpp` | `fn_1_EB5AC` | 944 | 76.2 | HUD widget pulse: same calls (fn_1_EC524 flag test, fn_1_1031B8 event, fn_800AAE38/fn_1_6C3A8 orientation, fn_1_6C4B4/fn_800A70F4 scale), field offsets (+0xE4/+0x60 draw pick, +0xEC timer, +0xF0 toggle, +0x150 cooldown), 3000 ms cooldown and flag clears at +0x1D8, and the <= 0 reset compare; mwcc colours self/draw and schedules the int-to-float dt and clamp-arithmetic differently (audit clean) |
| `rel/equiv_eb5ac.cpp` | `fn_1_EB95C` | 968 | 92.7 | HUD element position state machine: same calls (fn_1_4EDC8 lookup, fn_1_EC3D4 active test, fn_800AD840 lerp between the +0x108/+0x128 vectors with the +0x100 progress, fn_1_ED0E8 publish), +0x2C vtable visibility on self and the +0xF4 child, all six state transitions and timer compares; only float register choices in the subtract/fmadds sequences differ (audit clean) |

### igSimpleUserInfo matrix fill igMeta_80127EA0 (2026-12-16, card 67)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_80127EA0.cpp` | `fn_80127EA0` | 624 | 96.5 | igSimpleUserInfo vslot-0x4C matrix fill: count from vslot 0x54, per-index copy or source*dst[parent] (entry +0xC), second multiply into dst2[entry +0x10] through the +0x14 cursor, and the mapping-object path (stamp from vslot 0x5C on arg1, refresh via vslot 0x90, then replace/premultiply/postmultiply/keep-translation by entry type 2/0/1/3 into a stack temporary); same instructions, calls and offsets, GC/2.7 colours self/parameters into different registers and adds one move in the vslot-0x90 argument setup (157 vs 156 insns; audit's lone `lwz 0x80` is its linear env tracking across the exclusive branches -- retail reuses r15 as the plain-path offset, the path-B load itself is disp 0) |
| `runtime/MSL_C/printf_fmt.c` | `double2hex_8007A72C` | 824 | 80.1 | same %a formatting logic (__num2dec INF/NAN checks, hex digit loop, exponent via long2str); retail pools the INF/NAN strings in .rodata (@stringBase0, lis/addi per use) and copies exp_format by value into the long2str call, ours keeps the strings in .sdata2 (SDA21 refs, -str readonly split TU) and passes &exp_format to the pointer-shaped long2str (audit: stringBase0 references) |
| `runtime/MSL_C/printf_fmt.c` | `fn_8007B464` | 364 | 84.5 | heapsort (build-heap then root/last extraction, cmp via bctrl, byte-wise element swap): same control flow and calls, register allocation differs (base/size/cmp saved to r25-r27 vs retail r29-r31) and the sift-site swap loop schedules as stbu vs retail stb+addi (audit: two aligned addi) |

### Vertex buffer allocation igA_800B8DA0 (2026-12-16, card 69)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igA_800B8DA0.cpp` | `fn_800B8DA0` | 668 | 79.4 | vertex-buffer allocation: same calls (fn_8018EB64, the flags & 0x2F0 rejection with the lbl_8023A29D/E byte pair, pool vtable slot +0xB8 allocation, DCFlushRange(buf, aligned), fn_800282F4 grow by 0x1C, fn_80192ACC commit), field offsets (+0x448 index, +0x444/+0xC table, +0x554 format flags, +0x42C/+0x34 kind, +0x6AC mode, +0x550 byte) and the 0x1C entry stores; mwcc colours self/table/channels and schedules the flag walk differently (audit clean). fn_800B903C in the same unit matches at 100%, so it has no row |
### Shader-processor unit igMeta_80126C10 (2026-12-16, card 75)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_80126C10.cpp` | `fn_80126C2C` | 660 | 91.7 | push/check/pop walk over the arg2 +0x24 lists with the +0x2C bitset test, fn_800282F4 grow, fn_800F7BCC per push/pop, fn_801362B8/fn_80136080 ==2 checks and the +0x1C entry callback on a matching last value; same instructions and calls throughout, register allocation differs (retail spills the pushed ref to the stack, _savegpr_16 vs _savegpr_15, and computes the last-index offset as (count-1)<<2; audit clean). fn_80126C10 (28 B) matches at 100 % |
| `ig/igA_800EBBF0.cpp` | `fn_800EBBF0` | 932 | 91.8 | +0xFC matrix copies and +0xFD vector pushes with the vtable +0x50/+0x54/+0x58/+0x5C/+0x60/+0x68 calls in retail order; 2 instructions shorter (retail cntlzw/extrwi count test and lwzx items[count-1] vs cmplwi and folded lwz -4) and self/arg1 held in swapped r30/r31 (audit clean) |
| `sdk/gx/GXInit.c` | `__GXInitGX` | 2244 | 95.5 | same call sequence and arguments as the 2004 SDK minus the default texture-object block; retail has three `b .+4` no-ops before each of the two init loops (GXSetArray 9..24 with `ble`, GXSetVtxAttrFmtv 0..7) and passes the loop counter with `mr` where ours emits `addi r3,r29,0`, so the rest of the function is offset by 8-12 bytes; sdata2 literals (clear/black/white) are owned but referenced as `@n` locals. 5 compile iterations (u32/enum counters, `< 0x19`, K&R prototypes) did not move it |
| `sdk/gx/GXLightImm.c` | `GXLoadLightObjImm` | 124 | 72.1 | cntlzw light id and XF address identical; retail uses the upstream PushLight psq_l/psq_st paired loads/stores and zero/colour GPR staging, ours pushes the same 16 FIFO words in the same order with scalar GX_WRITE_U32/F32 stores (2001 sequential-write form); same calls and FIFO word sequence (audit: 31/43 insns aligned, psq vs scalar stores only) |
| `rel/rel_4ed20.cpp` | `fn_1_4ED20` | 168 | 84.0 | minimum squared distance from a point to the four 0x14-stride array entries at +0x20 (following element+0 then +8, vector at +0xC); same 42 instructions including the by-value Vec3 copy/frsp sequence, but GC/2.7 rotates the FP register allocation for pos/differences, folds the slot load to `lwz 0x20` instead of `lwzx`, and schedules the prologue `li`/`stwu` differently (audit: the aligned li) |
| `ig/igA_80100904.cpp` | `fn_80100904` | 68 | 99.4 | same 17 instructions and length: retail materialises the last-element byte offset in r0 (`subi r0,r3,8; add r3,r4,r0`), GC/2.7 folds it into the scaled-index register (`addi r3,r3,-8; add r3,r4,r3`); the count is re-read in the array branch like retail (audit clean) |
| `ig/igMeta_8012DC28.cpp` | `fn_8012DC28` | 72 | 99.4 | set one bit in the bitmap at owner+0x20 (limit +8, bits +0x10), guarded by limit==0 / word index <0 / >= limit; same 18 instructions, schedule and size as retail, only the mask/load destinations swap registers (GC/2.7: slw r0,r3,r0 + lwzx r3; retail: slw r3,r3,r0 + lwzx r0); declaration/operand order, named bit/word-index variables, struct-field access and -O4,p/-O3/-O4,s tried, all canonicalise to the same allocation (audit clean) |

### Handle flag getter and counter check (2026-12-16, card 118)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_6c468.cpp` | `fn_1_6C478` | 60 | 97.0 | returns whether the object's two 64-bit counters at +0xD8/+0xE0 sum to the handle's saved word at +0x44 (bool return; the low-word `addc` consumes entry carry exactly as retail); same instructions, MWCC rotates saved/counter-high registers r4/r5/r6 (audit clean) |
| `rel/rel_101df8.cpp` | `fn_1_101DF8` | 940 | 60.6 | HUD target lookup: same vtable+0x2C call, fn_1_4EDD8/fn_1_4EDC8 pair, mask-0x40 list walk with the fn_1_1B804 end sentinel and filter inner walk, frsqrte/Newton normalise and dot test, ldict.dct resolution through fn_1_9F9C (empty key at lbl_1_data_1584C otherwise) and the fn_8003D81C-gated fn_1_EDD8C/fn_1_ED0E8 submit; retail materialises the target/pos/dir Vec3s (and copy temps) on the stack and keeps only f31 callee-saved, ours keeps the diff in f29-f31 (audit clean) |
| `rel/rel_4ede8.cpp` | `fn_1_4EDF8` | 604 | 54.5 | four-slot init: the same fill_slot pair per slot (+0x1C/+0x20, +0x24/+0x28) at self+i*0x14; retail unrolls the eight stores with its own scheduling and materialises the slot addresses, ours loops over a static helper (audit: two extra non-stack lwz base loads, same stores) |
| `rel/rel_4ede8.cpp` | `fn_1_4F054` | 280 | 80.5 | event push into the 0x80 ring: AC/head/tail guard, fn_1_6C160 direct-call path, B0 cap 0xF, list scan for the first unused node; retail has no NULL check on the scan result, kept as-is (register choice and branch layout differ) |
| `rel/rel_4ede8.cpp` | `fn_1_4F16C` | 144 | 76.4 | flag the first unflagged node whose key matches arg1: retail walks the list with fn_1_4D9D8/fn_1_4D9CC iterator calls in a different loop shape, so the call sequence differs (audit: one aligned call differs); same result on every path |
| `rel/rel_4ede8.cpp` | `fn_1_4F2AC` | 388 | 85.1 | battle state 12/13 check: four-slot sum, killpoint vs lifelost cue; cue names are literal strings because lbl_1_data_ABD0/ABE4 are not in symbols_rel.txt (audit: those two data refs and one cmpwi register); same branches |
| `ig/igA_801173DC.cpp` | `fn_801173DC` | 832 | 99.2 | LOD level pick by squared distance: binary search in +0x20, +0x1C object array ref swap, +0x40 bias re-squaring; fn_8011771C (reset) matches, the only differences are the FPR names in the inlined frsqrte square root (retail x=f4/half=f3/three=f2, GC/2.7 x=f2/half=f4/three=f3), same instructions otherwise |
| `sdk/gx/GXPerf.c` | `GXSetGPMetric` | 2120 | 100 | .text byte-identical to retail (2496/2496 B for the unit); the switch jump tables live in retail .data at 0x8022CC98/0x8022CCF4 outside the carve, so the object cannot link as a full match |
| `sdk/gx/GXPerf.c` | `GXClearGPMetric` | 16 | 100 | same unit: .text byte-identical, jump-table data placement keeps it equivalent |
| `sdk/gx/GXPerf.c` | `GXReadPixMetric` | 312 | 100 | same unit: .text byte-identical (volatile PE register reads), no separate match entry |
| `sdk/gx/GXPerf.c` | `GXClearPixMetric` | 48 | 100 | same unit: .text byte-identical |
| `sdk/gx/GXAttrVLim.c` | `__GXCalculateVLim` | 292 | 92.9 | vertex-size sum over vcdLo/vcdHi with the three .sdata size tables; same loads and tables, retail loads vatA[0] bit 9 (normal count, x3 multiplier) later and compares signed (cmpwi), mwcc here schedules the extract earlier and compares unsigned (audit clean) |
| `rel/equiv_08df38.cpp` | `fn_1_8DF38` | 64 | 92.2 | flag set/clear of the drift-slide entry (0x494/0x495, 0x498 timer); same stores, only the instruction scheduling of the flag select differs (audit clean) |
| `rel/equiv_08df38.cpp` | `fn_1_8E03C` | 748 | 57.7 | state-entry setup: up-vector projection with frsqrte-free sqrtf normalise, acos of the clamped dot, sign flip by the +0x30 axis, then fn_1_9297C/91224/90DCC; mwcc orders the vector temporaries and fused multiply-adds differently and drops the dead w copies |
| `rel/equiv_08df38.cpp` | `fn_1_8E328` | 220 | 89.5 | state entry: fn_1_2319B8 + 37C78/8B78C with the lbl_1_bss_68C50 vec4 copies; stack frame/prologue differ (audit clean) |
| `rel/equiv_08df38.cpp` | `fn_1_8E43C` | 308 | 82.0 | state entry reset of the 0x434..0x495 fields with the fn_1_8B78C/37C78 vec4 copies; instruction scheduling only |
| `rel/equiv_08df38.cpp` | `fn_1_8E570` | 328 | 93.0 | tick: fn_1_9339C + rodata_180 gate and the quadratic kick passed in f1 to fn_1_92038; scheduling only |
| `rel/equiv_08df38.cpp` | `fn_1_8E6B8` | 1820 | 77.3 | two-state (3 vs other) per-frame hop tick: impulse accumulation into collision +0x80..0x88, speed limit, fn_1_8C9C8 transitions; same calls and offsets, mwcc schedules vector temporaries differently |
| `rel/equiv_08df38.cpp` | `fn_1_8EDD4` | 636 | 68.7 | slide tick: steer-threshold state switch, fn_1_232BAC ground probe; same calls and offsets, scheduling/register allocation differs |
| `rel/equiv_08df38.cpp` | `fn_1_8F050` | 2372 | 70.3 | slide-lean tick: lean integration, acos-based slope angle clamp, hysteresis clamps, kick quadratic into fn_1_92038, impulse push; same calls and offsets, scheduling differs |
| `rel/rel_8de90.cpp` | `fn_1_8DE90` | 132 | 100 | kart physics travel clamp: identical code; the 0.0f literal would add an 8-byte .rodata next to the shared lbl_1_rodata_14AD0 |
| `rel/rel_99df4.cpp` | `fn_1_99EA0` | 720 | 97.8 | scale of a 0x350-byte block by a 0x13C table entry: the straight-line products and the 12-step loop match GC/2.7 word for word, except the two loop-setup `li`s (`li r0,12`, `li r3,0`): retail places them one statement later (after the `lfs` of field 0x138), GC/2.7 hoists them one statement earlier; no source order tried moved them (the other three functions of the unit match) |
| `sdk/ax/AXOut.c` | `__AXOutInit` | 832 | 90.6 | buffer-clear loops are unrolled to 80 word stores per iteration with the same stores and bounds as retail, but retail keeps the __AXOutBuffer base in r31 (frame 32, one saved reg) and loops on a copy in r4, while MWCC keeps the base in r30 (frame 16, two saved regs); same DCFlushRange/AIInitDMA/AIStartDMA sequence (audit clean) |
| `sdk/gx/GXTexture.c` | `__SetSURegs` | 184 | 17.1 | same 47 instructions and semantics (SU/TS scale from tImage0, bias from tMode0, RAS writes, bpSentNot clear); only register allocation and one `lis` schedule differ: retail reuses r6 for tMode0 and colours the SU/TS address temporaries r9/r10, GC/1.2.5n colours r9/r10/r11 and hoists the FIFO `lis`; flags, compiler versions 1.0-1.2.5n and a permuter run (stalled at 595) did not close it |
| `rel/auto/tu_17e398.cpp` | `fn_1_17E398` | 584 | 98.4 | extern-global load: retail folds `lis`+`lwz` into `lwz r4, lbl_80239590@l(r3)`, GC/2.7 always emits `lis; addi; lwz` (no source shape or flag changed it, W0.4); every other instruction is the same (matrix copy, calls, key store), only the register allocation downstream of the fold differs |
| `auto/tu_184708.cpp` | `fn_1_184708` | 492 | 56.8 | submit a 4-float vector (arg +0xEC/+0xF0/+0xF4 and the +0xB0 weight, or 1.0f x3) to the object at arg0 +0x28 -> +0x20 -> +0x10[arg +0x54] -> +0x20 -> +0x10[0], through vtable +0x74, or +0x80 then +0x78 when the +0x34 flag is set; same calls and accesses, stack slots of the four vector temporaries differ |
| `auto/tu_184708.cpp` | `fn_1_1848F4` | 724 | 84.1 | four-level scene-graph search: at each level an entry is tested against target, else against lbl_802408D8 and its +0x1C children walked; the deepest level also iterates fn_1_E9428/fn_1_E9190 nodes, testing fn_1_E9364 groups and recursing through fn_1_E9350 children; returns the first hit; same calls and accesses, loop rotation differs |
| `auto/tu_184708.cpp` | `fn_1_184BC8` | 4280 | 73.4 | per-frame scene-object update: 64-bit time interpolation against arg2 +0x40/+0x44 and +0x100/+0x104, +0xA8 64-bit clamp, +0x170 fixed-point scale into entry +0x40/+0x44, MSL __div2i/__cvt_sll_flt interval blend through fn_1_185C94, vtable +0x5C/+0x74/+0x78/+0xEC calls, reference-counted +0x20 link fields, matrix submission via fn_800A66FC/fn_800A68D8/fn_800A70F4/fn_800FD42C and the +0x38 pending-list flush with fn_800F7BCC; same calls, constants and displacements, register allocation and block layout differ |
| `auto/tu_184708.cpp` | `fn_1_185CC0` | 120 | 97.5 | push an 8-byte pair onto self's +0xF0 vector: grow through fn_800282F4(o, count + 1, 8) when full, then store the two words at items[count]; same instructions, only the register allocation differs |
| `rel/rel_637f0.cpp` | `fn_1_637F0` | 500 | 32.9 | reads an n-bit little-endian bit field at +0xC from the +4 data pointer (bounds-checked against +0x10) and maps it linearly into [lo, hi]; retail assembles the field byte-by-byte in a 4-byte stack buffer with an aligned fast path and byte-swaps the word, this reads the same bits directly (all callers pass 8 or 16 bits) |
| `rel/rel_637f0.cpp` | `fn_1_639E4` | 1416 | 60.9 | sample initialiser: mode-dependent flags from cfg+0x3E0, orientation vector normalised through the inline frsqrte sqrtf, basis matrix via fn_1_61AB4, dot product at +0x80, fn_1_C2838 on +0x88, then the +0xB0..+0xDC field copies; same calls and offsets, retail re-reads cfg+0x3E0 per test and copies the vector words through the stack |
| `rel/rel_63fac.cpp` | `fn_1_63FAC` | 348 | 91.2 | constructor: base fn_1_530B8 with the eighth word argument forced to 5, vtable words at +4/+0x30, igObject at +0x1BC, fields from the global race settings; same calls and offsets, one extra addi materialising the 0.0f pool address (audit clean) |

### Slot manager unit igMeta_800F79B4 (2026-12-16, card 196)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `ig/igMeta_800F79B4.cpp` | `fn_800F7A50` | 188 | 77.9 | index = ref s16 at +0xA plus +0x44[ref s16 at +8], mark +0x18 when unset, append the ref (resize-if-needed) and fn_800F7BCC; same calls and accesses, register allocation differs (audit clean) |
| `ig/igMeta_800F79B4.cpp` | `fn_800F7BCC` | 224 | 99.0 | append the index to the +0x18 and +0x1C pending lists once each (+0x20/+0x28 flags), then set the +0x08 dirty byte; same calls and accesses, the first append's array/count registers are swapped (audit clean) |
| `cri/cri_801e3f30.cpp` | `fn_801E3F60` | 184 | 87.1 | same handle/state stores and calls; mwcc colours the player pointer and the cached handle to swapped callee-saved registers and folds the final `!= 1` with a different boolean idiom |
| `cri/cri_801e3f30.cpp` | `fn_801E40C0` | 224 | 80.3 | same global gate, hook calls and 8-entry server loop; the loop index and base pointer get swapped registers and the `!= 1` result uses a different boolean idiom |
| `cri/cri_801e3f30.cpp` | `fn_801E41A0` | 144 | 94.1 | same handle check and release; the +0x58 handle address is materialised where retail uses the member displacement |
| `cri/cri_801e3f30.cpp` | `fn_801E4290` | 244 | 86.6 | same two paths around fn_801DF2C4/fn_801DF2A4/handle release and fn_801E40C0; register allocation differs |
| `cri/cri_801e3f30.cpp` | `fn_801E4384` | 192 | 87.2 | same token save, handle release and fn_801DF2A4 restore; register allocation differs |
| `cri/cri_801e3f30.cpp` | `fn_801E4444` | 728 | 86.6 | same player state machine (cases 1/2, error strings, stream starts, sub-handle calls); schedule and register allocation differ |
| `cri/cri_801e3f30.cpp` | `fn_801E471C` | 400 | 62.0 | same vtable-driven handle release and CRI refcount drop; mwcc collapses the repeated validity chains into direct branches where retail materialises each result |
| `cri/cri_801e3f30.cpp` | `fn_801E48AC` | 296 | 53.7 | same guarded release and fn_801D18A8 call with the +0xC0 sub-block; validity chains collapsed as above |
| `cri/cri_801e3f30.cpp` | `fn_801E49D4` | 140 | 69.3 | same guarded vtable slot 0x24 call on the handle; validity chain collapsed |
| `cri/cri_801e3f30.cpp` | `fn_801E4A60` | 160 | 74.1 | same guarded vtable slot 0x1C call returning its result; validity chain collapsed |
| `cri/cri_801e3f30.cpp` | `fn_801E4B00` | 140 | 70.4 | same guarded vtable slot 0x18 call; validity chain collapsed |
| `cri/cri_801e3f30.cpp` | `fn_801E4B8C` | 144 | 63.1 | same guarded vtable slot 0x14 call with the +0xC argument; validity chain collapsed |
| `cri/cri_801e3f30.cpp` | `fn_801E4C1C` | 1060 | 44.7 | YUV 4:2:0 to RGB; retail unrolls with paired-single loads and table lookups, the C is a plain scalar loop over the same planes, masks and `stwu` row stores |
| `cri/cri_801e3f30.cpp` | `fn_801E5040` | 680 | 43.4 | same converter with the packed-output masks; scalar loop vs retail's unrolled paired-single form (one `lwzu` is a split load+update) |
| `cri/cri_801e3f30.cpp` | `fn_801E52E8` | 268 | 68.3 | same five 256-entry plane tables from the coefficient block; constant load order and register allocation differ |
| `cri/cri_801e3f30.cpp` | `fn_801E53F4` | 552 | 57.9 | same coefficient scaling into three float planes; retail processes the block with paired singles |
| `cri/cri_801e3f30.cpp` | `fn_801E561C` | 628 | 52.6 | same clamped Y/U/V packing into four byte planes; retail unrolls with paired singles |

### Havok serialisation units (2026-12-16, card 209)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/auto/tu_239bf8.cpp` | `fn_1_239BF8` | 268 | 51.1 | destructor chain: same vtable stores, fn_1_23A420 on the +0x1C array, fn_1_2A6B1C(self, 1), fn_1_2321F8 on the +8 subobject and the finaliser; retail re-tests this after every store (inlined base destructors), ours collapses the always-true tests (audit: those redundant li/addi) |
| `rel/auto/tu_239bf8.cpp` | `fn_1_239D04` | 52 | 79.2 | copies the 8-byte Vec2 to a temporary and forwards it; retail copies it as two word loads then two word stores, ours interleaves the int and float copies (audit: that lwz 0x4) |
| `rel/auto/tu_239bf8.cpp` | `fn_1_239D38` | 1100 | 91.6 | array walk with the type-selected 3-component vector lengths, [min,max] gate, fractional-position normalisation through floor/ceil and the +0x28 vtable callback; same calls, offsets and constants, mwcc contracts the squares into fmadds and allocates registers differently (audit: literal-pool offsets only) |
| `rel/auto/tu_23a1c8.cpp` | `fn_1_23A1C8` | 600 | 87.9 | 4-byte array insert: overflow abort, capacity doubling capped at 0x3FFFFFFF from fn_1_236CD0, prefix/n/new/suffix copy and fn_1_236D24 of the old block, or the in-place tail shift with the value re-pointed inside the range; audit clean, register allocation and the branch layout differ |
| `rel/auto/tu_23a480.cpp` | `fn_1_23A480` | 116 | 54.1 | clears the 0x2C-byte element array by running the three vtable teardown stores backwards and resetting the size; retail's counted bdnz loop (and its repeated null tests per store) is not reproduced by our simpler pointer loop (audit: the element store) |

### Rain/shell boot unit auto/tu_0121c4 (2026-12-16, card 207)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `auto/tu_0121c4.cpp` | `fn_1_121E4` | 488 | 96.7 | same 122 instructions; only the 0x466C/0x4668 lazy-init stores pick the other register for the 1/0 constants (same values, same order) |
| `auto/tu_0121c4.cpp` | `fn_1_123CC` | 416 | 73.1 | same calls, vtable slots and loop; the while-loop vtable load goes through a temp register before r12, and the index/item pair is allocated r28/r29 swapped (audit clean, register choice only) |
| `auto/tu_0121c4.cpp` | `fn_1_1256C` | 640 | 49.4 | same calls and stores; the 0x3C-stride parameter walk is written through the 8-byte header view (retail base is params-8), so mwcc fuses the last store with the pointer bump (stfsu) and schedules the li/addi argument loads differently (audit: li/addi scheduling only) |
| `auto/tu_0121c4.cpp` | `fn_1_127EC` | 132 | 51.5 | same 15 field stores; retail loads each float once from its own rodata symbol, GC/2.7 reloads from the pooled literal block because the extern constants cannot be cached across the stores |
| `auto/tu_014870.cpp` | `fn_1_14870` | 124 | 90.0 | same vtable pair at +4 (lbl_1_data_2270 then lbl_1_data_2260), ready byte, fn_1_14AC0 defaults and two fn_1_14934 row loads; register allocation around the vtable stores differs |
| `auto/tu_014ac0.cpp` | `fn_1_14AC0` | 64 | 54.1 | same four float stores from lbl_1_rodata_13E00..13E0C; GC/2.7 folds the constant bases into the lfs displacements and schedules the loads differently |

### Race object helpers 0x61268..0x61AB4 (2026-12-16, card 330)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_061268.cpp` | `fn_1_612E0` | 172 | 70 | switch on byte +0xC mapped to 0x1A/0x1B/0x14; same results, mwcc emits a different table/branch layout (audit 29/43 insns) |
| `rel/rel_061268.cpp` | `fn_1_6138C` | 140 | 95 | static initializer of lbl_1_bss_13AE8; same stores and __register_global_object call, address-add order differs |
| `rel/rel_061418.cpp` | `fn_1_61418` | 488 | 85 | object constructor; retail copies the three 2500.0f words through stack slots, ours stores floats directly (audit 111/122 insns) |
| `rel/rel_0616a4.cpp` | `fn_1_61774` | 832 | 60 | per-frame integrator: same calls and float math; retail frame holds dead struct copies and the _savefpr psq prologue, register colouring differs |
| `ig/igA_80132688.cpp` | `fn_80132688` | 168 | 90 | same calls and accesses (audit clean): quaternion key copy / fn_800AB260 / fn_800AB678 by +0x4A; only register colouring differs |
| `ig/igA_80132688.cpp` | `fn_80132730` | 460 | 90 | same calls and accesses (audit clean): cursor search of the s64 time vector, 18-bit-shifted float fraction; carry-chain 64-bit compares scheduled differently |
| `ig/igA_80132688.cpp` | `fn_801328FC` | 184 | 90 | same calls and accesses (audit clean): uniform-track index = t/step, fmod fraction; register colouring differs |
| `ig/igA_80132688.cpp` | `fn_801329B4` | 1180 | 60 | same calls and vtable slots; retail inlines the locate step, ours is the same logic via the LOCATE macro with a different block layout (audit: only li/ok-flag noise) |
| `ig/igA_80132688.cpp` | `fn_80132E50` | 112 | 90 | same calls and accesses (audit clean): start time + first key via vtable +0xD4 |
| `ig/igA_80132688.cpp` | `fn_80132EC0` | 128 | 90 | same calls and accesses (audit clean): start time + vtable +0x70 length + duration |
| `ig/igA_80132688.cpp` | `fn_80132F40` | 52 | 95 | same calls and accesses (audit clean): forward to vtable +0x64 with &cursor |
| `ig/igA_80132688.cpp` | `fn_80132F74` | 1312 | 60 | same calls and vtable slots (+0x9C vec3 snap, fn_801322E4 + fn_80132688 blend); LOCATE macro block layout differs from retail's inlined copy |
| `ig/igA_80132688.cpp` | `fn_80133494` | 52 | 95 | same calls and accesses (audit clean): forward to vtable +0x5C with &cursor |
| `ig/igA_80132688.cpp` | `fn_801334C8` | 1324 | 60 | same calls and vtable slots (+0xA8 vec4 snap, fn_80132688 blend); LOCATE macro block layout differs |
| `ig/igA_80132688.cpp` | `fn_801339F4` | 128 | 90 | same calls and accesses (audit clean): pose vec3 == lbl_80239B10 and +0x3C/+0x40/+0x44 zero |

### CRI MPS MPEG decoder block fn_801B34B8..fn_801B4E7C (2026-12-16, card 333)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `cri/cri_801b34b8.cpp` | `fn_801B34B8`, `fn_801B39EC` | 312, 348 | 19.4, 7.4 | block add/clip and intra reconstruction as plain loops; retail unrolls the 8-element rows and pipelines `lha`/`lbzx`/`stb` |
| `cri/cri_801b34b8.cpp` | `fn_801B35F0` | 572 | 64.7 | motion-compensation dispatch: same callback at +0x290, same table index maths and context stores; register colouring and scheduling differ |
| `cri/cri_801b34b8.cpp` | `fn_801B382C`, `fn_801B38B0`, `fn_801B3910`, `fn_801B3970` | 132, 96, 96, 124 | 74.3, 76.7, 76.7, 72.1 | same calls and arguments; frame setup and `addi` order differ |
| `cri/cri_801b34b8.cpp` | `fn_801B3B84`, `fn_801B3C80`, `fn_801B3CC0`, `fn_801B3C60` | 220, 64, 140, 32 | 29.7, 87.4, 75.4, 99.1 | field stores in another order; `3C60`/`3C80` swap the two `li` arms of `mode ? 4 : -1`; `3B84` leaves r7 (callback arg 5) uninitialised in retail, 0 here |
| `cri/cri_801b34b8.cpp` | `fn_801B3D4C`, `fn_801B40F4`, `fn_801B48D0`, `fn_801B4708` | 936, 1556, 1452, 412 | 65.6, 66.1, 64.2, 61.0 | bit reader kept in a local struct: same peeks, skips, VLC tables, callbacks and stream calls; retail special-cases `pos == 31` / `pos == 27` in single skips and keeps the reader in r28..r31, ours uses the generic refill |
| `ig/igA_4606c.cpp` | `fn_8004606C` | 192 | 99.3 | retail releases the string temporary through `addi r4,r4,-8` and reads the count at +4 (the header pointer is a separate register value); GC/2.7 folds the -8 into the load offsets (`lwz -4(r4)`, `lwz -8(r4)`), one instruction shorter; the loop index and the bool take r29/r30 swapped; the same behaviour (strcmp == 0 returns the element, the temporary is released before the test) |
| `rel/rel_214034.cpp` | `fn_1_214034` | 144 | 75.0 | same calls, offsets and bit tests (retail's `rlwinm. r0,r3,29,31,31` is reproduced); vcall loads the vptr into r4 where retail uses r12 (plain indirect call through the vtable slot, GC/2.7 picks r4), and the `flags & ~8` mask is computed before the branch instead of in the join block; 9 of 36 words differ, the rest is register choice and scheduling (W0.4) |
| `rel/rel_205744.cpp` | `fn_1_205744` | 396 | 74.2 | particle age step (twin body of fn_1_205E50): same active/fade branches, free-list relink at +0x40, +0x24/+0x18/+0x1C/+0x20 object updates and the velocity integration with the half-dt acceleration; mwcc schedules the float loads differently |
| `rel/rel_205744.cpp` | `fn_1_2058D0` | 260 | 96.9 | emitter spawn step: free-list-empty test, oldest active recycle when +0x4C is clear, fn_1_2059D4 then relink into the +0x38 list; only register/branch layout differs |
| `rel/rel_205744.cpp` | `fn_1_2059D4` | 1148 | 73.4 | particle randomiser: four vtable-0x2C random calls scaled by lbl_1_rodata_1762C/17628/17630, position/velocity/colour setup from the emitter ranges with fn_1_13A4BC wobble terms; float scheduling and the dead stack vector differ |
| `rel/rel_205744.cpp` | `fn_1_205E50` | 392 | 76.6 | particle age step, same body as fn_1_205744 (shared static helper); float scheduling differs |
| `rel/rel_205744.cpp` | `fn_1_205FD8` | 544 | 86.8 | batch collection over the active list in three modes (+0x8C element chain with fn_800AD8E4, +0x7C offset add, plain) appending the object to the +0x4C/+0x50 batch; one loop-end addi differs (audit: that one) |
| `rel/rel_205744.cpp` | `fn_1_2061F8` | 416 | 87.9 | timed emitter update: vtable 0x5C microsecond clock /1000000 to seconds, lbl_1_data_2DBE8 frame reset of the 5BE20/5BE24 counters, +0xFC/+0x114 delta clamp, vtable 0xAC then 0x84 calls; register allocation differs |
| `rel/rel_205744.cpp` | `fn_1_206398` | 56 | 99.3 | forwarder: calls other->vtable[0x88](self); trivial register difference |
| `rel/rel_2064b0.cpp` | `fn_1_206508` | 40 | 73.0 | stores the three squared thresholds into lbl_1_data_2DBD8; mwcc folds the base into the stfs displacement where retail keeps a separate addi base (audit: that one) |

### Scene object pair fn_1_184068 / fn_1_18419C (2026-12-16, card 331)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_184068.cpp` | `fn_1_18419C` | 376 | n/a | 64-bit accumulator over the +0x48 groups (0xF8 virtual called twice on the update path, `acc < f()` then `acc = f()`): same 171 words as retail; retail keeps acc in r28:r29 and the index in r31 while GC/2.7 colours them r29:r30 and r28, and the null-element join and the `fn_8005A5AC` branch sense differ (instruction-level diff ratio 67 %, not an objdiff score) |
| `rel/equiv_8afa0.cpp` | `fn_1_8AFA0` | 740 | 75.2 | constructor: same calls, kind select 6/7/8, world body-list swap-erase; retail stwux stack realignment prologue and register allocation differ |
| `rel/equiv_8afa0.cpp` | `fn_1_8B284` | 32 | 99.0 | element reset callback; stores scheduled the same, only reloc/reg order may differ |
| `rel/equiv_8afa0.cpp` | `fn_1_8B2A4` | 144 | 98.0 | deleting destructor; same call order |
| `rel/equiv_8afa0.cpp` | `fn_1_8B334` | 1112 | 87.0 | placement: same calls and offsets; retail f31 spill, stwux realignment and FP scheduling not reproduced |
| `rel/equiv_8afa0.cpp` | `fn_1_8B78C` | 68 | 98.0 | quaternion store then fn_1_8B7D0 |
| `rel/equiv_8afa0.cpp` | `fn_1_8B7D0` | 336 | 95.0 | normalise: sqrtf expands to the frsqrte Newton sequence; retail stores a stale f0 at +0x8C, ours copies +0x7C |
| `rel/equiv_8afa0.cpp` | `fn_1_8B920` | 168 | 96.0 | matrix store; call-argument address setup order differs |
| `rel/equiv_8afa0.cpp` | `fn_1_8B9C8` | 312 | 93.0 | basis vectors: same fn_1_2F1D44 calls; stack temporaries laid out differently, no stwux realignment |
| `rel/equiv_8afa0.cpp` | `fn_1_8BB00` | 376 | 92.0 | push along forward axis: same calls; stwux realignment and temporary order differ |

### MIX pan and init sdk/mix/mix.c (2026-12-16, card 377)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `sdk/mix/mix.c` | `__MIXSetPan` | 188 | 51.7 | pan/span to per-channel l/r/f/b (and l1/r1 under DPL2) from the MIX pan tables; same reads, branches and stores, behaviour identical, but addressing differs: retail keeps one table base in a register and folds the displacement into lha/lwz, ours hoists a base per branch and emits addi+lwzx on the int pan table, so register allocation and the instruction count (176 vs 188 B) differ |
| `ig/igA_8010013C.cpp` | `fn_8010013C` | 296 | 94.1 | same 74 instructions and call order; GC/2.7 permutes the registers of the list, manager and argument (retail r28/r31/r29) and schedules the self/argument copies before the list and manager loads |
| `ig/igA_8010013C.cpp` | `fn_80100264` | 276 | 96.3 | same 69 instructions and call order; the two object registers and the saved manager pointer are numbered differently (retail keeps the first object in r29 and the manager pointer in r30) |
| `rel/rel_132c8.cpp` | `fn_1_132C8` | 624 | 92.8 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13538` | 120 | 71.8 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_135B0` | 212 | 96.7 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_136B8` | 156 | 96.5 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13754` | 220 | 88.7 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_138C8` | 268 | 98.6 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_139D4` | 128 | 81.2 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13A54` | 132 | 98.2 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13B38` | 84 | 85.0 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13B8C` | 276 | 85.7 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13CA0` | 152 | 83.1 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_132c8.cpp` | `fn_1_13D38` | 340 | 81.7 | same calls, offsets and branches in retail order (name/texture table loader and 4-viewport camera set); register allocation and constant/loop-counter scheduling differ (audit clean or only reordered immediates) |
| `rel/rel_228b0c.cpp` | `fn_1_228B0C` | 488 | 90.0 | vvSmartParticleArray instantiate: new, base ctor, five zeroed handles, array init via fn_80007024, read of the class-size word, array/handle destruction; one instruction shorter (small-immediate argument setup differs; audit: aligned li) |
| `rel/rel_228d1c.cpp` | `vvSmartParticleArray_getMetaObject` | 340 | 90.0 | meta registration through fn_80057240 with the same eight arguments and slot +0x378; retail copies the handle through an extra temporary (4 extra instructions: refcount inc/dec pair) |
| `rel/rel_229220.cpp` | `vvTexturedParticleArray_getMetaObject` | 340 | 90.0 | same as the smart variant with slot +0x398, size 0x58 |
| `ig/igA_800281F0.cpp` | `fn_800281F0` | 260 | 95.8 | realloc of the list storage; same calls and arguments, register allocation of the pool/size temporaries differs and the copy-length min is scheduled differently |
| `ig/igA_800281F0.cpp` | `fn_8002836C` | 184 | 96.8 | array insert; same calls; the early-out branches compile to `ble; b exit` in retail vs a direct conditional branch |
| `ig/igA_800281F0.cpp` | `fn_800284A4` | 132 | 96.7 | array remove; retail emits `blt; b exit` for the last range test, a direct branch here |
| `ig/igA_800281F0.cpp` | `fn_80028654` | 132 | 92.6 | linear search from start index; retail loads the data pointer into r7 before copying arg 6, list/count registers differ |
| `ig/igA_800281F0.cpp` | `fn_800286D8` | 180 | 92.2 | 4-byte insert; early-out branch shape and register numbering of the moved block differ |
| `ig/igA_800281F0.cpp` | `fn_80028808` | 156 | 97.2 | 4-byte range remove; retail `blt; b exit` branch shape for the index test |
| `ig/igA_800281F0.cpp` | `fn_800288A4` | 128 | 96.6 | 4-byte remove; retail `blt; b exit` branch shape for the index test |
| `ig/igA_800281F0.cpp` | `fn_800289FC` | 216 | 92.6 | binary search returning the insertion index; same loop, final compare/return register allocation differs |
| `rel/rel_214d18.cpp` | `fn_1_214D18` | 36 | 15.6 | out-of-line float |x| called by fn_1_214A84 at level 4; retail stores the float, read-modify-writes its first (big-endian) byte with a zero sign bit (rlwimi) and reloads it, 9 instructions, which depends on GameCube byte order; equivalent `fabsf(x)` (single `fabs f1,f1` + blr) clears the same sign bit, endian-neutral for the little-endian port |
| `rel/rel_1f5768.cpp` | `fn_1_1F5768` | 280 | 64.3 | per-frame effect update: owner vtable +0x5C signed 64-bit clock / 1000000 scaled by 0.001f, stamp at +0x20 set when negative, dt = max(0, now - stamp) through the same fcmpo/ble/b shape, fn_1_1F5004 per entry of the +0x2C list (+0x24 count reloaded each pass) with the owner block at +0xA4, stamp store, fn_801362B8 tail; same calls, slots, offsets and the lbl_1_bss_59A58 early return (audit clean); register colouring differs (retail self/ctl/list/index in r30/r29/r28/r27, ours r27/r28/r29/r30) and the vtable load goes through r4 where retail loads r12 from r3 |
| `rel/rel_17f258.cpp` | `fn_1_17F258` | 148 | 93.0 | callback over holder +0x20 vector: fn_1_185D38(item, arg) per entry with the count re-read each pass, then the 64-bit lbl_1_bss_49D50 increment; same 37 instructions and both relocations as retail, prologue schedule differs (retail li r30 / mr r28 / mr r29 / mr r31,r30; GC/2.7 mr / mr / li r30 / li r31), for and while source shapes give the same codegen (W0.4) |
| `auto/tu_106f9c.cpp` | `fn_1_106F9C` | 112 | 94.8 | flag sweep over the twelve slot pointers at +4 (mode word +0x54 == 2 early return, bit 0x2 set / 0x4 clear on the slot flag word, target +0x18 bit 0x8 clear, then clear bit 0x2); same branches and bdnz loop, but GC/2.7 does not reload the slot flag word before the store (retail reloads 8(r7), 27 vs 28 instructions) and assigns slot/target to r6/r7 instead of r7/r6 (audit clean) |
| `rel/rel_17d038.cpp` | `fn_1_17D038` | 628 | 87.9 | 1 instruction longer (0x278 vs 0x274): retail folds the `lbl_80239590` address into the load (`lis r3; lwz r4,lbl@l(r3)`), GC/2.7 keeps `lis; addi; lwz`; the rest is register choice and schedule of the same lookups (two-level pointer walk, 16-float copy, fallback calls). A void-pointer or integer global did not remove the `addi` (card 406) |
| `ig/igA_800ECE48.cpp` | `fn_800ECFA0` | 340 | 81.3 | backwards search over track groups: same list walks, same meta-id compare and key/owner selection; GC/2.7 keeps the found flag and meta base in different registers than retail's r0/r28 |
| `ig/igA_800ECE48.cpp` | `fn_800ED0F4` | 268 | 76.9 | detach an entry from its tracks: same do/while backwards walk and state-3 marks; retail counts down with `bdnz`, GC/2.7 emits its own counter/pointer pair |
| `ig/igA_800ECE48.cpp` | `fn_800ED200` | 2744 | 68.4 | player update: same field accesses, refcount releases and call sequence, 18-bit scaled ticks and the nearest-key search through fn_80130E4C; the 64-bit compares and the loop counters are allocated and scheduled differently |
| `ig/igA_800ECE48.cpp` | `fn_800EDCB8` | 1316 | 84.9 | tick/blend: same vtable slots and matrix writes; the evaluator calls go through function-pointer casts whose argument-register setup differs from retail |
| `ig/igA_800ECE48.cpp` | `fn_800EE1E4` | 116 | 92.8 | matrix split wrapper: same slot 0x50 call, fn_800AAAA8 and fn_800A6EFC; GC/2.7 loads the vtable into r6 and moves the argument registers later than retail's r12 load |
| `ig/igA_800ECE48.cpp` | `fn_800EE258` | 84 | 99.5 | same wrapper without the translation read; only the vtable temp register differs (retail r12, GC/2.7 r5) |
| `ig/igA_800ECE48.cpp` | `fn_800EE2AC` | 124 | 86.8 | six-argument variant through slot 0x54: same call and outputs; GC/2.7 schedules the argument moves after the vtable load |
| `rel/rel_106454.cpp` | `fn_1_106454` | 188 | 94.5 | timed sound-event track step: same float timer add, `>=` key test, record event call (fn_1_1031B8 with posA/posB/0/f/rec->f) and index/deactivate tail as retail (audit clean); MWCC shares the record address between the key load and the event load, so the `add r5,r3,r0` moves above the compare (`lfsx` retail, `add`+`lfs` ours; same 47 instructions) |
| `rel/rel_213bbc.cpp` | `fn_1_213BBC` | 164 | 96.1 | copies the 4x4 float matrix into self+0x0C..0x48 in row order 0, -row 2, 1, 3, then flags |= 1 at +0x08; same 41 instructions and same flag update, but retail interleaves its lfs/stfs differently (straight-line, element-major, row-grouped and loop orderings tried, none reproduced the schedule; audit clean) |

### Hand unit rel_2354c8 (2026-12-17, card 409)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_2354c8.cpp` | `fn_1_2354C8` | 448 | 56.2 | owner update: stamp delta (int difference as double plus float difference) into the vtable+0x20 call, child fn_1_235688 loop and the flag+0x28 pass that adds the negated global vector scaled by each child's +0x1B0 factor; same calls and offsets, products rounded to single through volatile temporaries (no fmadds) as retail does. Not matching: retail uses a 16-byte aligned dynamic frame (stwux prologue, _savegpr_29/_restgpr_29, r29/r30 loop counters, extra stack-slot stores of the Vec3 products) and ours a fixed frame; 112 retail vs 91 ours insns (audit flags the frame-relative stack slot accesses) |
| `rel/rel_2354c8.cpp` | `fn_1_235688` | 384 | 84.9 | child transform copy (+0x60..+0x6C into +0x40 and +0x50), squared-length normalise with the frsqrte Newton (three double steps and the rounded root through a stack slot), and the +0x10 fallback at length <= 0.001; same calls (fn_1_8B9C8, fn_1_8B7D0), offsets and constants, audit clean; the length lives in f2 where retail uses f4 and the x/y/z loads are scheduled differently, which the fuzzy score reflects |
| `auto/tu_07da38.cpp` | `fn_1_7DA38` | 60 | 96.5 | same ten-entry scan from self+0x28 down by 4 with the bge-to-zero early exit; retail keeps the offset in r4 and the result in r7, GC/2.7 picks r6/r7 for the offset and result, so the loads and compares land in different registers (same 15 instructions) |
| `auto/tu_07da38.cpp` | `fn_1_7DAB8` | 448 | 99.5 | per-frame dispatch on self+0x34: same factory calls, counter bump, clamp path and tail store; the single difference is the `(index == 3)` byte store, retail emits `srwi r0,r0,5` where GC/2.7 emits the equivalent `rlwinm r0,r0,27,24,31` (no source form found that changes it) |
| `rel/rel_1694f8.cpp` | `fn_1_169540` | 244 | 93.4 | rate-limited move of the counter at self+0x14 toward the clamped distance (a - self+0x10, max 50), singleton (lbl_1_bss_49064) store of a/b, and virtual slots 0x1C/0x20 on the object at singleton+0x10 (its +4 object X, whose vptr sits at X+4); retail keeps the X+4 vtable temp in r12 (lwz r12,4(r3); lwz r12,28(r12)), GC/2.7 puts it in r4/r5 (4 words differ, 57 of 61 instructions identical; audit clean)
| `rel/rel_2180d8.cpp` | `fn_1_218184` | 380 | 74.3 | VV message hook: same flag tests on +0x0C and the sub-object byte, tag 4/2/3 posts through fn_1_216C1C, state dispatch on +0x24, +0x18 bit result; the scaled value is the same chain of float ops, but mwcc keeps the scaled-value constant and operands in other FPRs (f0-f3 swaps) and some r3/r4 choices differ; frame is now 0xC40 as retail (three Command-sized Msg locals), 28 bytes shorter |
| `rel/rel_216e4c.cpp` | `fn_1_216E4C` | 200 | 98.0 | AX FX reverb update: same calls (fn_80194AE0, AXRegisterAuxACallback with AXFXReverbHiCallbackDpl2 or NULL, fn_1_213C84), +0x08 bit 0x10 gate, +0x60 index into the 0x14-byte rows at lbl_1_rodata_17798, +0x310 registration flag and the +0x2FC..+0x30C copy; mwcc issues the row[1] load before row[0] (retail the reverse), the only difference (audit clean) |
| `rel/rel_216e4c.cpp` | `fn_1_216F14` | 144 | 67.6 | AX FX reverb init: same calls (fn_80193C8C with fn_1_216DEC/fn_1_216E0C, AXFXReverbHiInitDpl2, AXRegisterAuxACallback(0, 0)), +0x2F8 byte, the five float fields and the +0x310 clear, returns 1; retail takes the two constant addresses with separate lis/addi pairs and keeps the zero/one floats in f1/f0 with a different store order, ours shares one lis (35 insns vs 36) (audit clean) |
| `rel/rel_2dd7c.cpp` | `fn_1_2DF48` | 2704 | 54.1 | manager update: list run/destroy, kart gather (mask 4), pairwise kart push with the lbl_1_bss_9680 impulse; same control flow and calls (audit: only the stack frame differs, retail copies the zeroed 8-pointer array from lbl_1_rodata_1417C at sp+0xC0 and uses a 0xC4 frame, ours 0x70) |

### Vtable dispatch, flag-gated setup and refcount release (2026-12-17, card 426)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_1fa2e0.cpp` | `fn_1_1FA2E0` | 180 | 80.1 | unless the byte at +0x54 is set, slots 0x9C, 0x98 (result kept) and 0x64 (args 0xC, 0) on self; then slot 0xA0 with the arg and g_5A1E4; returns r31 (uninitialised on the flag-set path, as retail); same calls and constants (audit clean apart from li order and the vtable load register) |
| `rel/rel_1fa2e0.cpp` | `fn_1_1FA394` | 80 | 89.8 | returns 0 when g_5A1E8 == 1, else slot 0x94 of arg2 called with (arg2, arg1); same calls and flag test; MWCC loads the vtable before the argument moves where retail moves first (audit clean) |
| `rel/rel_1fa2e0.cpp` | `fn_1_1FA3E4` | 124 | 85.7 | one-shot setup: fn_80100948(0) result kept in a volatile local (spilled to the stack as retail does at 0x8(r1)), fn_801361BC with the word at 59E04 and fn_1_1FA394, fn_8004E1C0, g_5A1E4 = fn_800A22E0(), then the word+4 ref drop with fn_800590E4 on zero low 23 bits; same calls and constants (audit clean), MWCC picks other registers for the lis/addi pairs |
| `auto/tu_201024.cpp` | `fn_1_20105C` | 196 | ~91 (instruction-sequence estimate, objdiff not run) | VV effect accumulator: same 64-bit tick call (slot 0x5C), `__div2i`/`__cvt_sll_flt`, 0.001f scale, +0x28 accumulator store and slot 0x8C call with the clamped delta; retail clamps with `fcmpo f1(0.0f),f0(delta)` + `ble` on a delta held in f0, ours holds delta in f1 and emits `cror` plus an extra `b` (one instruction longer, 200 vs 196 bytes); audit clean on calls and constants |

### HUD element functions 0xEDCC4..0xEE394 (2026-12-17, card 425)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_edcc4.cpp` | `fn_1_EDCC4` | 200 | 89.8 | element refresh: calls fn_1_ED2F0, then the shared tail (object +0x8C fields, fn_1_1E4830, fn_80147C6C, renderer vslot +0x90 or +0x78); same calls and slots, 8 bytes longer (renderer load order and register choice differ) |
| `rel/rel_edcc4.cpp` | `fn_1_EDD8C` | 348 | 91.7 | set name: strcmp against the stored name, isalpha test on the first byte, `HUD_%s` via fn_1_13A2DC, fn_80082340, fn_1_9FF4 ("ldict.dct") lookup, strncpy 0x32, refresh tail; same 87 insns, the two `li` arguments of the renderer call are in swapped registers |
| `rel/rel_edcc4.cpp` | `fn_1_EDEE8` | 340 | 60.6 | fade-alpha update from the global HUD state (+0x181 enable byte, 0.5 default fade level, fade source u32 at +8 of the 84C0 chain): fade arithmetic (divide by 255, minus 0.001*fade*level, clamp at 0, *255, pack alpha into both pair words) is the retail sequence; code shape differs (70 vs 85 insns), so this is not a bit match and the fade math is checked by listing only |
| `rel/rel_edcc4.cpp` | `fn_1_EE03C` | 260 | 92.2 | set object at +0x8C: refcount increment on the new object, decrement on the old one with the 0x7FFFFF mask and fn_800590E4 on zero, then refresh; 67 insns against 65, the refcount ops are scheduled differently |
| `rel/rel_edcc4.cpp` | `fn_1_EE140` | 240 | 88.0 | set colour pair (+0x90/+0x94) with change test, then refresh; 62 insns against 60, the compare and store order differ |
| `rel/rel_edcc4.cpp` | `fn_1_EE230` | 356 | 79.2 | set RGBA floats (+0x48..+0x57) and pack to one word (four 255-scaled bytes OR-ed as r, g<<8, b<<16, a<<24) with change test and refresh; 91 insns against 89, the packing and byte order are scheduled differently |
| `rel/rel_2610dc.cpp` | `fn_1_2610DC` | 236 | 58.7 | Havok cell ctor: base ctor fn_1_239B08, vtable 35F0C, invA/invB = 1.0 / a and 1.0 / b, two ceil(0.0) cell/frac splits into x24/fx28 and z2C/fz30, flag34 = 1; retail re-tests the stored value after each store and schedules the frsub/ceil pairs differently, ours keeps the same stores and constants (audit clean) |
| `rel/rel_2610dc.cpp` | `fn_1_2611C8` | 224 | 52.4 | Havok cell dtor: vtable chain 35F0C/341F0/33EE0/33EC4/33E84 then fn_1_2A6B1C(self, 1), optional fn_1_2321F8 on +8, final vtable 3CF0, fn_1_236F64(self, p04, 0x11) when flag > 0; retail keeps the flag test in CR0 across the calls while MWCC reloads it, same calls and stores (audit clean) |
| `rel/rel_2610dc.cpp` | `fn_1_2612A8` | 476 | 82.2 | Havok cell position update: dx/dz from the cell and fraction deltas against invA/invB, fn_1_2AA8D8 / fn_1_2AA8E0 group walk, flags18 & 0x40 items through fn_1_2929A4 with the v1C(e, 0, 1) callback on a hit, then x24/fx28 and z2C/fz30 stores; same control flow, retail's register allocation and the lfsu/lfs choice differ (audit clean) |
| `rel/equiv_5185c.cpp` | `fn_1_5185C` | 240 | 70.3 | node constructor: owner vtable +0x1C allocation (0x48, then 0xC child), fn_1_8AEF4(self,1,1,0), fn_1_B5940 child init and the same zeroed field offsets; mwcc materialises the zero stores in a different order and keeps extra register moves (66 vs 60 insns) |
| `rel/equiv_5185c.cpp` | `fn_1_5194C` | 124 | 99.4 | node release: fn_1_B5954(child,-1), owner vtable +0x2C release of the child and then of the node, fn_1_8AF68 on +0x4; only the register choice and scheduling differ (same 31 insns) |
| `rel/equiv_5185c.cpp` | `fn_1_519C8` | 328 | 55.8 | per-frame gauge update: cur/max ratio, fn_1_94320 gating, the signed counter step (int-to-float, equal to retail's magic-double conversion) over 1000.0, the min clamp, the 0.4 lerp via fmadds (C a*b+c, no fused multiply-add) and the mode 5/6, 1/13 and default branches; mwcc schedules the float compares and reloads differently |
| `rel/rel_213c98.cpp` | `fn_1_213CB0` | 100 | ~89 | clamp to [-1, 1] at +0x20 with NaN passing to the upper bound (fuzzy is an approximate difflib ratio, objdiff needs a TTY): same constants (shared rodata 176F8/176FC via volatile externs), same compare order and branch targets; MWCC keeps the result in f1 where retail uses f0 and reloads the upper bound in the taken branch (audit clean) |
| `rel/rel_21a684.cpp` | `fn_1_21A684` | 216 | 91.0 | save/restore of two shared globals and the flag word around fn_801362B8; same calls and operations (audit clean), GC/2.7 register choice and instruction order differ from retail |
| `rel/rel_21a684.cpp` | `fn_1_21A75C` | 336 | 75.3 | same calls, globals and refcount release (audit clean); extern float and table loads fold differently (GC/2.7 emits `lis; addi; lfs` where retail folds the low half, char-array externs tested with no change) and the schedule differs |
| `rel/rel_21a684.cpp` | `fn_1_21A8AC` | 44 | 95.5 | same five float stores and counter bump; register-only difference, retail keeps the state base in r4, GC/2.7 uses another register |
| `rel/rel_21a684.cpp` | `fn_1_21A8D8` | 56 | 99.3 | same vtable slot-36 call with (second, first) arguments; not byte-identical, remaining difference is in register and instruction order of the call setup (not diffed further) |
| `rel/rel_21a684.cpp` | `fn_1_21A910` | 188 | 82.3 | same constants, fn_1_218DF4 gate and fn_801361E0 call; GC/2.7 loads each rodata float with `lis; addi; lfs` where retail folds the low half, 212 B against 188 B (tested char-array externs, no change) |
| `rel/rel_21a684.cpp` | `fn_1_21A9CC` | 396 | 77.8 | same update, two list pushes and callback; GC/2.7 keeps values in callee-saved registers across fn_801362B8 where retail reloads them, 388 B against 396 B (8 B short, diff not closed in this card) |
| `rel/equiv_ec244.cpp` | `fn_1_EC244` | 400 | 78.2 | HUD vector builder: same fn_1_4EDC8 lookup, fn_1_59F14 record (+0x20/+0x24/+0x28) scaled by 1.5, +0x58..0x60 offsets, fn_1_E84B4 transform, +0x30..0x38 origin subtract and +0x3C/+0x40 divide; retail also loads +0x2C into dead stack spills, which are not reproduced; mwcc orders the float temporaries differently (audit: one dead-load difference) |
| `rel/equiv_ec244.cpp` | `fn_1_EC524` | 240 | 55.0 | (state, page) visibility table: same branch tree and (b-3)<=1 subfc/subfze test as retail; the a 5..12 rows are compared as || chains where retail uses the same chain with a different compare order and li ordering (audit: li/cmpwi slots differ, same results) |
| `rel/equiv_ec244.cpp` | `fn_1_EC614` | 244 | 55.7 | same table as fn_1_EC524 with the state read from +0xE8 of the first argument; same differences in branch layout and li ordering |
| `rel/equiv_038b10.cpp` | `fn_1_38B10` | 612 | 30.2 | per-frame state dispatch on lbl_28B0+0x60 (retail jump-table cases 11/3/14/7, same calls and arguments: fn_1_3F620, fn_1_3ADDC, fn_1_3FEF4+fn_1_38DC4, fn_1_4EAF4+fn_1_38DC4+fn_1_9550), then the 1x10476C threshold checks and the rel_26ec8-style iterator walk with vtable slots 0x10/0x14; retail frame and register allocation differ (audit clean, fuzzy from objdiff) |
| `rel/equiv_038b10.cpp` | `fn_1_38D74` | 80 | 58.3 | latches the 3-float vector into lbl_1_bss_B83C once, gated by the flag lbl_1_bss_B838; same branch and stores, MWCC register and scheduling choice differs (audit clean) |
| `rel/equiv_038b10.cpp` | `fn_1_38DC4` | 176 | 82.7 | when the flag is set: vtable slot 0x14 query on lbl_1_bss_730+0x98 with argument 3, fn_1_13A2DC into a 0x20 buffer, fn_1_1031B8 with the latched vector and rodata 142B8/142BC, then clears the flag; same calls, frame layout differs (audit clean) |
| `rel/equiv_038b10.cpp` | `fn_1_38E74` | 868 | 75.9 | builds the 0x94-byte parameter block (rodata constants, lbl_1_data_3D20 table entries, fn_1_38D74 callback), reads the record through fn_1_6EE4, fn_1_1796E8, fn_1_179734 and the 19 fn_1_179780/fn_1_1798B0 reads when the kinds are 0x11 and 3, releases through vtable slot 0x2C, then fn_8005A8B4 and fn_1_1F6E48 on the block; retail's dead intermediate stores are not reproduced and the frame-constant li order differs (audit: remaining diffs are li immediates only) |
| `rel/equiv_038b10.cpp` | `fn_1_391D8` | 64 | 100.0 | byte-exact in the non-matching build (objdiff 100.0): fn_1_1F6EE4 on the argument, then the byte store at self+0x160; it stays in this Equivalent unit because the unit defines its whole carve, so it can be promoted to a matched unit later |
| `rel/rel_1073c.cpp` | `fn_1_1073C` | 1060 | 0.0 | viewport split (modes 1-4) building 1-4 sub-view objects via fn_1_1EA6D4/fn_1_ADDB8 with refcount release; same calls and rect values, GC/2.7 folds the lbl_1_bss_730 load into lis/lwz where retail does addi+lwz (audit: one lwz 0x0 difference); ADDB8 third arg always 0 (retail leaves r5 stale in some arms) |
| `rel/rel_1073c.cpp` | `fn_1_10B60` | 56 | 0.0 | calls vtable +0x6C of the object at lbl_1_bss_58FB8 (audit clean) |
| `rel/rel_1073c.cpp` | `fn_1_10BC8` | 644 | 0.0 | track igb load: igb path lookup, swaps the first matching list item for a fresh node sharing its +0x14 sub-object, then allocates the +8 box and registers it (audit clean) |
| `rel/rel_1073c.cpp` | `fn_1_10E4C` | 756 | 0.0 | scene render-state init: six state objects through vtable slots 0x74/0x78/0x80 and fn_8005B9F8, then fn_80112E94 and ordered releases (audit clean) |
| `auto/tu_10d5b0.cpp` | `fn_1_10D5B0` | 1196 | 99.0 | HUD pop-up constructor: same calls, vtable slots and refcount handling; the six engine handles are stack smart pointers as in retail |
| `auto/tu_10d5b0.cpp` | `fn_1_10DA5C` | 416 | 82.6 | destructor: same member releases and vtable restores; retail inlines Ref dtors with an address-of-member non-null test that C folds away |
| `auto/tu_10d5b0.cpp` | `fn_1_10DC18` | 624 | 87.8 | event handler for size/player: same switch remap and vector stores; scheduling differs |
| `auto/tu_10d5b0.cpp` | `fn_1_10DE88` | 976 | 93.5 | state selector (hot): same condition chain and table row lookup; branch layout and register allocation differ |
| `auto/tu_10d5b0.cpp` | `fn_1_10E258` | 80 | 89.1 | vec4 setter; same stores and conditional fn_1_EC9BC call |
| `auto/tu_10d5b0.cpp` | `fn_1_10E2A8` | 680 | 71.1 | six-state timer (hot): same fallthrough state chain, vtable +0x2C/+0x28 calls; float compare scheduling differs |
| `auto/tu_10d5b0.cpp` | `fn_1_10E550` | 136 | 77.0 | state start: same stores and vtable +0x28 call; scheduling differs |
| `rel/equiv_9f92c.cpp` | `fn_1_9F92C` | 460 | 51.4 | same loads, field offsets, float tests and min/max clamp of obj+0x40; retail keeps a dead 0x30-byte frame (stack copies of the position vector and two 1.0f slots, never read), which forces mwcc's dynamic-alignment prologue, and fuses the dot product differently; the copies are not reproduced |
| `rel/equiv_9f92c.cpp` | `fn_1_9FAF8` | 400 | 89.3 | same fn_1_197F88/fn_1_1978E4 calls, fn_1_80334 best-lap call and offsets; the 0.8 * self+0x2C threshold is computed once and the compare/branch shape differs |
| `rel/equiv_9f92c.cpp` | `fn_1_9FC88` | 328 | 95.4 | same two-phase exchange sort (+0x18 ascending, then rank pass over +0x15/+0x14/+0x38); the first copy loop folds the offset into `lwz 8(rN)` where retail uses `addi`+`lwzx`, and the i/rank registers are swapped |
| `rel/rel_a99c.cpp` | `fn_1_AA38` | 876 | 99 | sign-magnitude bit writer (magnitude bits with byte-aligned fast path, then sign bit); one instruction fewer and the byte RMW address is formed differently; behaviour identical |
| `rel/rel_a99c.cpp` | `fn_1_ADA4` | 4724 | 95 | serializer of the 0x48-byte settings record into a bit stream (15 inlined bit-writers then fn_1_80D60(i) 6-bit entries); ours 1204 insns vs retail 1231, byte RMW address formed differently; behaviour identical |
| `rel/rel_e7ea4.cpp` | `fn_1_E7EA4` | 796 | 85.5 | HUD slot table rebuild: clears kind ids, walks the slot list through fn_1_E340/fn_1_1F9D8, fills slot/id/value arrays, min/max, per-kind pick (audit clean); register allocation and loop shapes differ |
| `rel/rel_e7ea4.cpp` | `fn_1_E81D0` | 104 | 72.3 | row/column lookup in the 3-word table at +0x3A4; same branches, retail folds the row offset into one lwz displacement (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E82DC` | 472 | 99.5 | colour table init (36 stores to lbl_1_bss_3AEC8) and index switch; rodata float constants come from another unit (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E84B4` | 400 | 67.3 | world-to-screen projection with two fn_800AD8E4 calls and |x|,|y|>=1 reject; int-to-float conversion sequences differ (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E8644` | 484 | 79.5 | HUD widget toggle: three name+id child lookups inlined, vtable+0x2C call and fn_1_10F990; string table lbl_1_data_127D0 offsets 0xBB4/0xBC0/0x244 (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E8828` | 292 | 85.1 | per-slot value by mode (lbl_1_bss_28B0 +0x180 == 4, switch on +0x184); switch layout differs (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E894C` | 72 | 94.4 | value of the slot found by fn_1_E8BF0; id taken as second argument (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E89E4` | 204 | 98.8 | sum of slot values sharing the group of slot id; register naming only (audit clean) |
| `rel/rel_e7ea4.cpp` | `fn_1_E8AB0` | 320 | 97.3 | is-max test (group sum when lbl_1_bss_28B0+0x18C set); register naming only (audit clean) |
| `rel/rel_013ed8.cpp` | `fn_1_13ED8` | 684 | 35.1 | segment query: widens start/end xyz to w=1 4-vectors, f1>0 selects fn_1_233D10 (after a dead normalised end-start direction) else fn_1_232BAC on world (*lbl_1_bss_60E68+0x74) with r5 passed through, on hit copies world +0x30..+0x38 to out; retail keeps dead Vec4 copies on the stack (f30/f31 saved, 0xD0 frame) and widens through frsp, ours drops them (audit differences are only the frame save offsets) |
| `rel/rel_c150.cpp` | `fn_1_C6A8` | 5084 | n/a | race-setup bit-stream reader: same 17 field reads in the same order and widths (3,5,5,4,5,4,6,5,10,1,32,6,5,5,5,1,1 plus the per-slot 6-bit list into fn_1_80D70), same stores into +0x48..+0x88, queue push and manager-state-7 reset; retail's inlined bit copier has an extra byte-aligned fast path for the 10- and 32-bit reads that the shared low-bit-first helper replaces (headless worker: score not measured) |
| `rel/rel_c150.cpp` | `fn_1_C1C0` | 1256 | n/a | scene-switch bit-stream handler: 6-bit magnitude plus sign bit into +8, queue push, then the 0..7 dispatch (cases 0,1,3,5,6,7) with the same call sequences; the inlined 6-bit bit copier is the shared helper and the switch builds its own jump table (headless worker: score not measured) |
| `rel/rel_c150.cpp` | `fn_1_C150` | 112 | n/a | one-bit flag reader into +5 plus queue push; audit_equiv clean, listed because the unit is Equivalent (headless worker: score not measured) |
| `rel/rel_73cc.cpp` | `fn_1_73CC` | 732 | 21.9 (word-equal) | pump: post-load loop and switch compare order differs (audit 169/183 insns aligned, cmpwi 9/2 and li 3/0 and 1/4 swapped), plus register choice and registration loop shape; behaviour equivalent (word-equal count is not objdiff fuzzy) |
| `rel/rel_73cc.cpp` | `fn_1_76A8` | 408 | 32.4 (word-equal) | rc_set/fn_1_440C setup: MWCC register choice and scheduling differ from retail; audit clean (word-equal count is not objdiff fuzzy) |
| `rel/rel_73cc.cpp` | `fn_1_7840` | 460 | 29.6 (word-equal) | payload resolve: MWCC register choice and scheduling differ from retail; audit clean (word-equal count is not objdiff fuzzy) |
| `rel/rel_8d54.cpp` | `fn_1_8D54` | 56 | n/a | range test on `lbl_1_data_1B38` (returns 1 for 0, negative or >= 3, else 0): same loads, compares and results, but GC/2.7 folds the negative and >= 3 tests into a branchless subfc/adde sequence where retail branches (14 of 15 insns aligned) |
| `rel/rel_8d54.cpp` | `fn_1_8D8C` | 132 | n/a | same range flag, then `fn_1_136A10(*(lbl_1_bss_730+0x54), flag)` and the vtable+0x1C call with the argument, result returned unchanged; the flag uses a different branch layout (33 of 34 insns aligned) |
| `rel/rel_8d54.cpp` | `fn_1_8E10` | 132 | n/a | as `fn_1_8D8C` with vtable+0x2C and the same flag; same branch-layout difference (33 of 34 insns aligned) |
| `rel/rel_8d54.cpp` | `fn_1_8E94` | 256 | n/a | three-table node lookup: `fn_1_9140` flag, byte enable per table, count from `lbl_1_data_1B2C`, `strcmp` against +0 or +4 by flag, returns the node or NULL; same calls and order, but GC/2.7 saves r22-r31 (`_savegpr_22`) where retail saves r21-r31, so the registers and prologue differ |
| `rel/rel_6abc.cpp` | `fn_1_6ABC` | 288 | 98.6 | boot step: pool lookup of key +0xBF4, pumps the boot manager (fn_1_86EC states 1/2, 3 on exit) until fn_1_13CBFC returns nonzero, then the 0xB4 vtable call with +0xBE8, fn_1_13E134(obj,1) and fn_1_13B6EC(pool,0,key); same calls and order, audit 72/73 insns (retail schedules the state-1 `li r3` before the branch and keeps self in r26; ours reloads self+4 per call, same register-normalised instructions) |

### Owner smoke-callback unit (2026-12-17, card 444)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_1dc1d0.cpp` | `fn_1_1DC1D0` | 356 | 99.4 | owner callback dispatch: same 89 instructions and the same vtable slot 0x88 call with the node flag set and cleared; GC/2.7 swaps r3/r4 in the callback argument setup and loads the vtable through r6 where retail uses r12 (audit clean) |
| `rel/rel_1dc1d0.cpp` | `fn_1_1DC334` | 104 | 90.3 | retail materialises the `lbl_1_bss_54288` address once into r5/r6 and the function address into r4/r5 before reloading the handle; GC/2.7 routes both addresses through r3 and adds one `addi`, 27 instead of 26 instructions (W1-R1) |
| `rel/rel_1dc1d0.cpp` | `fn_1_1DC39C` | 732 | 55.7 | the two smoke-emitter blocks (`carsmoke.png`, `carsmokeb.png`) have the same calls and immediates in the same order; retail references the file-name strings in `.data` (`lbl_1_data_28590`/`285A8`) and ours uses `.rodata` literals (audit flags it). Retail is 183 instructions with a 0x10 frame and lr save, GC/2.7 is 161 with `_savegpr`; the 22-instruction gap is not analysed |
| `rel/rel_12ba4.cpp` | `fn_1_12BCC` | 80 | ~63 (estimate) | static initializer: clears the global at `lbl_1_bss_4684` and calls `__register_global_object(&global, fn_1_7A0C, lbl_1_bss_4678)`; the `.ctors` word is emitted with `__declspec(section ".ctors")` as in rel_19858c.cpp. Retail also has a store to +4 behind an unconditional `b` that can never run (dead code), which the audit flags; mwcc emits the zero store as `stwu` and drops the dead block, so behaviour is identical (fuzzy estimated from mnemonics, objdiff not run) |
| `rel/rel_fba4.cpp` | `fn_1_FBA4` | 100 | 84.0 | name split: strchr for `_`, one more `_` search, fn_1_22D004 lookup on lbl_1_bss_60990, byte +0x1C = 1 on -1; same 25 instructions and relocations, MWCC picks r3 for the global in the -1 branch (retail r4; local, alias and direct forms all give r3), and the fuzzy figure is an instruction-count estimate (objdiff needs a TTY here) (audit clean) |
| `rel/rel_6fe4.cpp` | `fn_1_6FE4` | 284 | 93.8 | track-first entry comparator: same strstr("gfx/track") flags, type-9 ordering, strcmp tail and _savegpr_28/_restgpr_28 frame as retail; retail keeps the entry pointers in r29 (a) and r28 (b) and copies a before the type load, ours swaps them to r28/r29 (audit clean) |
| `rel/rel_7b6c.cpp` | `fn_1_7B6C` | 260 | 83.0 | request setup: two allocations (0x28, 0x134) through fn_1_236D64, fn_1_2397AC/fn_1_2556C8, vtable +0xE4 call on the manager swapped into lbl_802334E4 and restored through fn_1_237544; same calls, offsets and 0x30 frame, MWCC swaps the r28/r29 roles of the request and result and uses r5 for the vtable (fuzzy estimated from the instruction diff, audit clean) |

### REL unit rel_11510 (2026-12-17, card 452)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_11510.cpp` | `fn_1_11510` | 108 | 99.6 | vtable call at +0x2C: retail loads the vtable pointer into r12, GC/2.7 loads it into r5 (2 of 27 words); same instructions and call shape (W0.4) |
| `rel/rel_11510.cpp` | `fn_1_1157C` | 960 | 84.4 | stack layout (name buffer at 0x14 vs retail 0x18), register allocation (self in r27 vs r30) and the schedule around the fn_800451FC/fn_80064E74 calls differ; 228 words vs retail 240, same call sequence and refcount releases (W0.4) |
| `rel/rel_129e0.cpp` | `fn_1_129E0` | 92 | 90.0 | static initializer storing the three float limits (epsilon/max/min) into lbl_1_bss_3D30+0x380..0x388 and calling fn_800A66FC(+0x8F0); same instructions, MWCC picks r5/r6/r7 differently for the constant addresses (audit clean) |
| `rel/rel_12a3c.cpp` | `fn_1_12A3C` | 256 | 97.0 | one-shot cache of a refcounted handle (lbl_1_bss_4684): fn_8004D0C0 init, swap of the callback word at +0x3C of *lbl_80232F98 with fn_1_12B3C around fn_800650FC/fn_80065520, old handle released, fn_8004D1E8; same instructions, MWCC swaps the callee-saved r30/r31 (holder vs saved word) (audit clean) |
| `auto/tu_004c14.cpp` | `fn_1_4C14` | 408 | 84.2 | track-loading server constructor: same field stores and constants, same vtable +0x1C allocator calls (indexed through the vtable), fn_1_1690B4 gate, 0x140-bit child with memset, "CNK SERVER" name copy and fn_1_50D8 arguments as retail (relocation targets identical); mwcc schedules the two float constant loads and picks r5 instead of r12 for the vtable base (audit script cannot resolve auto/ units, checked against the disassembly by hand) 
| `rel/rel_4e88.cpp` | `fn_1_4E88` | 416 | 98.9 | boot/shell request setup: same early-out on self+4, fn_1_1789D0 pair init, the 0x578/0x100/0x80/0x40 word stores and 0.0f fields from lbl_1_rodata_15C, lbl_1_bss_8904/B834/490B8 loads, the mode/flag type word (2/8, 1/1, 3/1), fn_1_1691E0 call with the lbl_1_bss_84C0 chains, self+0x368/+0x369 flags, the ldict.dct network_default_server lookup into fn_50B0 and self+4 = 1; frame, saved registers and branch layout match, one extra li of a zero (mwcc keeps a second copy of the r8 zero across the join) |
| `auto/tu_009568.cpp` | `fn_1_9568` | 396 | ~86 (mnemonic-level estimate, objdiff not run) | constructor-style initialiser: same fn_1_9468 reset, 0x44 field, the 0x48/0x120/0x138 vtable-style store chains in retail order, 12-word copy of lbl_1_bss_27C4 with the byte fields at +0x7C/+0x84, zero/flag stores, self pointers at +0x118/+0x130/+0x140, then the fn_1_138698 call into +0x148 and return of the object; same stores and call arguments, mwcc keeps the zero constant in r25 (retail r26) so the frame is 0x30 and saves r25..r31 instead of 0x20 with _savegpr_26; audit_equiv skips auto/ units (rel/ only) |
| `rel/rel_a85c.cpp` | `fn_1_A85C` | 156 | 69.2 | vtable slot 7 (+0x1C) allocation of a 0x10 object from the manager returned by fn_1_9AB4, fill of +0 manager / +4 data label (three stores, last one wins) / +8 short / +0xC word, then fn_1_1698D0 with the pre-lookup lbl_1_bss_48F78; same length, call sequence and store offsets (word compare, bl displacement masked), MWCC keeps the object in r4 where retail uses r3 in the store block (audit clean) |
| `rel/rel_9bb0.cpp` | `fn_1_9BB0` | 100 | 28.0 | fn_1_9E54 gate, word +4 zero test, +0xC >= 3, flag (+0xC == 7) into fn_1_AE91C on the fn_1_9E44 list; same calls and arguments, but MWCC keeps self in r30 and the state in r31 (extra r30 save and restore, 8 B) where retail keeps self in r31; fuzzy is the positional instruction match, not objdiff |
| `rel/rel_9bb0.cpp` | `fn_1_9C7C` | 116 | 37.9 | fn_1_A85C(+0x14, self, +0x10) then the fn_1_9BB0 tail; same instructions and calls, same r30 extra save as fn_1_9BB0 (8 B); fuzzy is the positional instruction match, not objdiff |
| `rel/rel_141b4.cpp` | `fn_1_141B4` | 68 | 94.0 | constructor: sets vtable (lbl_1_data_2250), +4=0, +8=-1, +0x34=0, +0x38=0 and zeroes the ten child pointers at +0xC; same instructions, MWCC keeps the vtable address in r0 (retail r4) after lis/addi; fn_1_141F8 (deleting destructor) matches in the same unit |

### Refcounted bitmap slot and object reset (card 475)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `auto/tu_011aa4.cpp` | `fn_1_11AA4` | 548 | 82.9 | first clear bit of the record bitmap (+0x24 record), then the list entry at +0x20 (new item via fn_8005A8B4/fn_1_17DB04 past the last bit, else reuse with addref), vtable+0x70 call and bit set under the limit test; same calls and refcount releases in order, but mwcc keeps the bit loop as a CTR loop (retail re-reads the count each pass) |
| `auto/tu_011aa4.cpp` | `fn_1_11CC8` | 568 | 93.5 | object reset: scalar zeroing, release-and-clear of +0x1C/+0xCC/+0xD0, the +0x10C vector fill through fn_800A6EFC/fn_800A211C, fn_800A66FC and the float defaults, then addref of +0x110 and swap into +0xC; same shape, differences are the float literal base (retail reloads each literal with lis/lfs, mwcc hoists one base) and release scheduling |
| `rel/rel_16c620.cpp` | `fn_1_16C6B0` | 180 | 45.8 | delta pump over the intrusive list at +0x2C: same context-word test against the cache at +0x24, same fn_1_16AFA4/fn_1_16AF98 begin and end calls and vtable slot 0x14 call with the delta; mwcc keeps the cursor in a register and schedules the loop differently from retail (which keeps the iterator in the frame) |
| `rel/rel_16c620.cpp` | `fn_1_16C764` | 284 | 42.0 | owner flush over the element array at +0x30: same table pick from the +0x82 selector (low 4 bits), vtable slot 0x10/0x18 tests, fn_1_16C880 calls with self, the element and either the table entry or the global stream at +0x18, slot 0x24 call on the owner and the count reset; mwcc orders the table-pick and element loads differently |
| `rel/rel_105e4.cpp` | `fn_1_105E4` | 204 | 100.0 | shell setup step: word-identical to retail apart from the six `bl` relocations (masked) and the 1.0f literal, which the unit reads from its own .rodata pool where retail reads lbl_1_rodata_18C; no REL split carves that constant, and the pool grows main_rel.rel by 8 bytes, so the unit cannot be Object(Matching) and stays Equivalent (the other three functions of the unit are word-identical and not listed) |
| `ig/igA_800F4FD4.cpp` | `fn_800F4FD4` | 192 | 96.0 | fieldInit hook of igMeta_800F4E6C: same calls and stores (fn_80056B18, fn_800566BC, fn_80056674, fn_800575B0 on lbl_802329D0->_34, fn_80056738); MWCC rematerialises the lis/addi for base+0x1C after the fn_80056B18 call and saves r29 where retail keeps the base in r30, about 2 extra instructions |
| `ig/igA_800F4FD4.cpp` | `fn_800F5094` | 352 | 94.3 | owner tear-down: prologue and loops 2-4 (fn_80128EF8, fn_80136080, fn_800FD9FC) match; loop 1 (fn_800FD8AC over the _18 keys and _1C values, null key replaced by lbl_801FC674) differs only in register assignment (retail: _18 array in r4, _1C in r3, value in r5) |
| `ig/igA_800F4FD4.cpp` | `fn_800F51F4` | 480 | 98.3 | temporary 0x20-byte instance build and teardown: same allocation, igObject constructor, lbl_802329D0->_390 read, member release order and fn_8006BD54 string release; differs in the string-release register (retail loads obj->_08 into r3 and emits an addic. r0,r31,8 member-address check) |
| `rel/rel_21d30.cpp` | `fn_1_21D30` | 44 | 99.1 | constructor of a derived class with an inlined base: base vtable, byte flag at +4, derived vtable over it, zero at +0x28; same instructions and store order, MWCC uses r5 for the first lis/addi address temporary where retail uses r6 (audit clean) |
| `auto/tu_10703c.cpp` | `fn_1_10703C` | 656 | 77.0 | same config reads, calls and stores; retail keeps a running index in a register, ours uses constant offsets |
| `auto/tu_10703c.cpp` | `fn_1_1075A4` | 1084 | 94.8 | same switch/fade/start logic; scheduling differs |
| `auto/tu_10703c.cpp` | `fn_1_1072CC` | 200 | 99.8 | same RNG vcall and kind switch; register allocation differs |
| `auto/tu_10703c.cpp` | `fn_1_107394` | 152 | 85.5 | same strtok loop; scheduling differs |
| `auto/tu_10703c.cpp` | `fn_1_10742C` | 220 | 86.7 | same init and calls; scheduling differs |
| `auto/tu_10703c.cpp` | `fn_1_107508` | 156 | 84.4 | same dtor chain; retail null-checks repeatedly |
| `auto/tu_10703c.cpp` | `fn_1_1079E0` | 440 | 92.1 | same init and segment math; scheduling differs |
| `auto/tu_10703c.cpp` | `fn_1_107B98` | 172 | 74.2 | same dtor chain; retail null-checks repeatedly |
| `auto/tu_10703c.cpp` | `fn_1_107C44` | 292 | 91.9 | same clamp-to-segment math with the clamp evaluated per component, and the same tail call with the tick argument; float register choice differs |
| `auto/tu_024170.cpp` | `fn_1_24170` | 180 | 45.6 | static initializer of lbl_1_bss_76C0: three float limits, the 4-element array built by fn_80007024 with fn_1_23C08/fn_1_23C28 (size 0x20), fn_1_24224 registered with __register_global_object (object 0), two words copied in lbl_1_data_3170; the extra sixth argument (r8 = high half of the object) and f1/f2 (max, epsilon) are passed as retail sets them, but GC/2.7 keeps neither the object nor the data base in r31/r30 across the call and rebuilds the argument with addis/clrrwi, so the schedule and frame differ |
| `rel/equiv_9ea8.cpp` | `fn_1_9EA8` | 152 | 73.1 | TU static initializer (.ctors word 0xC): three float limits from __float_epsilon/__float_max/__float_min into lbl_1_bss_2720+0x94..0x9C and the 0x4C object at +0xA4 (3, 2, 9, 10s, 1, -1, zeros); the .ctors word names this unit's sinit, which calls fn_1_9EA8 through a file-scope constructor; mwcc folds the base offset and orders the li/lfs differently from retail (audit: li order only) |
| `rel/equiv_9f40.cpp` | `fn_1_A094` | 128 | 99.7 | release: vtable +0x2C call on the object at +0xC, clear +0xC, fn_1_8E10; retail loads the vtable into r12 directly, ours through r5 (same instructions, register choice only) |
| `rel/equiv_9f40.cpp` | `fn_1_A114` | 672 | 75.3 | constructor of the 0x268-byte object: header/static copies from lbl_1_data_1C28 and lbl_1_bss_27C4, self-pointer links and data tables, fn_1_138698 result at +0x268; all stores are in retail order and offsets, but mwcc drops the dead double stores (e.g. +0x48, +0x5C, +0x70) and schedules the lis/addi pool differently (audit: li order only) |

### Timer-ring rate update and pending-step driver (2026-12-18, card 495)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_25b08.cpp` | `fn_1_25B08` | 492 | 87.5 | per-frame timer update: first-frame latch at +0x70/+0x6C/+0x78, time-minus-base sample into a 20-entry ring at +0x0C with count/index wrap, mean and rate (float divide, clamp to the 140F8 band, acc reset to 140FC); same calls, stores and branches, MWCC keeps the sample in r5 where retail uses r4 and schedules the 140F4 float load before the divide; the compare is emitted as cror where retail uses bge, same branch outcome |
| `rel/rel_25b08.cpp` | `fn_1_25CF4` | 368 | 96.8 | pending-step driver: reads the two dispatch objects and their size fields, accumulates rate into acc, clamps the whole step to n-1, calls vtable slots 7/8 on both objects and updates sum with the sign-change reset; same instructions and calls, register numbering differs (self/G/k/n are r29/r31/r28 in ours, r31/r30/r28/r29 in retail) and the f10->f8 check is loaded one instruction earlier |
| `auto/tu_04e4cc.cpp` | `fn_1_4E4CC` | 184 | 61.9 | filtered list iterator init (mask/key filter, fn_1_4E088 begin, fn_1_1B804 end sentinel); same calls and compares, loop rotated by MWCC and stack temp reordered |
| `auto/tu_04e4cc.cpp` | `fn_1_4E584` | 52 | 86.9 | type-5 gate calling fn_1_52128; branch polarity differs (bne vs beq+b) |
| `auto/tu_04e4cc.cpp` | `fn_1_4E5B8` | 1340 | 71.9 | state-object factory (kinds 6..20 via allocator vtable +0x1C, fn_1_136A10 heap allocator or self+0xC/+0x10); case layout differs from the retail jump table |
| `auto/tu_04e4cc.cpp` | `fn_1_4EAF4` | 540 | 57.6 | per-frame owner update: iterate list calling item vtable +8, then fn_1_4EDF8/51D48/4F1FC/..., 4-slot loop over +0x2C stride 0x14, counter +0xB8 and fn_1_106270; same 19 calls, retail copies the iterator by value on the stack |
| `rel/rel_275a0.cpp` | `fn_1_275A0` | 64 | 85.3 | same loop over the eight 0x70-byte slots (live flag at +0x20, sum of +0x84); GC/2.7 emits 56 bytes against retail 64, loop shape differs, not chased (stuck rule) |
| `rel/rel_275a0.cpp` | `fn_1_27614` | 120 | 64.3 | same slot claim loop, stores and sink call (id in r4, slot in r5); GC/2.7 layout is 112 bytes against retail 120, register and schedule differences, not chased |
| `rel/rel_275a0.cpp` | `fn_1_2768C` | 168 | 63.9 | same id search, DA04 and A288 calls; retail 168 bytes, GC/2.7 180 bytes: retail computes the slot address once, GC/2.7 recomputes it per use and the search counter is loaded differently |
| `rel/rel_275a0.cpp` | `fn_1_27734` | 928 | 80.4 | same request dispatch: eight-slot handle, size per case and worker call per case; retail uses one jump table, GC/2.7 emits the helper as a separate local symbol and a longer case body (808 bytes plus helper against 928) |
| `rel/rel_275a0.cpp` | `fn_1_27AD4` | 48 | 99.2 | same 12 instructions and vtable slot 0x18 call with self as argument; retail moves self to r3 with a different register order |
| `rel/rel_275a0.cpp` | `fn_1_27B04` | 156 | 83.7 | same u16 range test, slot 0xC call and default sink call; GC/2.7 emits 148 bytes against retail 156, switch and compare codegen differs |
| `rel/rel_275a0.cpp` | `fn_1_27BA0` | 332 | 86.1 | same id search and the case-1 and case-4 handle queries (mode 0, slots 0x1C); retail loads the loop counter as 8 and the default test in another order, GC/2.7 emits 312 bytes against retail 332 |
| `rel/rel_275a0.cpp` | `fn_1_27CEC` | 188 | 92.2 | same pool pointer operations and +0x14 fallback; GC/2.7 schedules the node stores differently and emits 184 bytes against retail 188 |
| `auto/tu_024688.cpp` | `fn_1_24688` | 68 | 88.2 | input-state reset: two byte flags, three zero words, 0.0 and 9999.0 floats from the shared rodata constants, word 12 at +0x18 and the zero float at +0x9C; same 17 instructions and stores, MWCC schedules the rodata loads and li r0,12 differently from retail (audit skips auto units) |
| `auto/tu_02614c.cpp` | `fn_1_261E8` | 372 | 27.4 | bit sink: appends the word LSB first at the cursor after the capacity check, merging partial bytes; same stores and cursor update. Retail has an aligned four-byte fast path (buffer re-read per byte) and a stack-staged byte swap, the C has one generic chunk loop, so the branch shape and scheduling differ. Host-tested against a bitwise reference (200k random cases, 32-bit layout) |
| `rel/rel_26394.cpp` | `fn_1_26394` | 672 | 90.9 | input-controls constructor: same stores, calls, vtable pair (both kept, first one dead as retail), static caches, 8-slot zeroing and the 0x42-node ring build; MWCC gives the pair object r28 and the ring r29 (retail r29/r28) and keeps the loop offset in another register, so 113 of 168 words are identical and the ring's cursor/last-node reads use buf instead of the head1 reload (audit: instruction counts differ only by these moves) |
| `rel/rel_22104.cpp` | `fn_1_22104` | 1244 | 75.3 | record-table CSV loader (key triple with previous-row carry, 0x14 records of 0x32C, slot index lists); same calls and control flow, GC/2.7 schedules the inlined cell lookups and register colouring differently |
| `rel/rel_22104.cpp` | `fn_1_225E0` | 1324 | 69.5 | float-record CSV loader (0x14 records of 0x228, 5 floats per row, default rodata_14068[6]); same calls, register allocation and address arithmetic differ |
| `rel/rel_22104.cpp` | `fn_1_22B0C` | 244 | 89.5 | best-match record search (weights 32/16/8 equal, 4/2/1 zero); retail instruction order of the branch-free score differs |
| `rel/rel_22104.cpp` | `fn_1_22C00` | 244 | 77.5 | same search over the 0x228 records with the key weights swapped; retail addresses fields off self+0x3F70 directly |
| `rel/rel_22104.cpp` | `fn_1_22CF4` | 52 | 68.5 | key-name lookup in table 2FAC/3100 by selector, 0 for negative index; branch layout differs |
| `rel/rel_266ec.cpp` | `fn_1_266EC` | 680 | 88.8 | input/control teardown: same vtable slots (+4 slot 0xC, +0 slot 0x2C, entry slot 0x14), fn_1_26B3C/fn_1_269AC cursor walk, fn_1_9994/fn_1_AE888 global teardowns, fn_1_2667C gate, ring move and count, fn_80006E00 on signed flag > 0 (audit clean); retail keeps the +0x44 object and list in r29/r30 and reloads the global after the vptr load, ours colours them r28/r29 differently and the loop test is a cmpw (same calls, same branches) |
| `rel/rel_271c.cpp` | `fn_1_271C` | 320 | 92.1 | boot scene builder: same calls, table names and arguments; only instruction scheduling of the `lbl_1_data_488` base pointer setup differs |
| `rel/rel_271c.cpp` | `fn_1_2A68` | 692 | 96.2 | boot scene builder: same calls, table names and arguments; register allocation/scheduling around the `lbl_1_bss_E78` loads differs |
| `rel/rel_271c.cpp` | `fn_1_2D1C` | 2296 | 98.3 | boot scene builder with name buffers: same calls, formats, order and branches; small scheduling/register differences (sibling `fn_1_285C` matches 100%) |
| `auto/tu_171f98.cpp` | `fn_1_171F98` | 332 | 58.9 | event-list search for a 6-byte header: fn_1_1789D0 / fn_1_16E18C / fn_1_169A60 / fn_1_169A54 / fn_1_1720E4 calls in retail order, stream fields (+4 buffer, +8 limit, +0C pos, +10 end), the +4 key compare and the halfword store to the entry at +8; audit clean (0 differences). Fuzzy is approximate (difflib over the disassembly, objdiff one-shot needs a TTY); the gap is register allocation |
| `auto/tu_171f98.cpp` | `fn_1_1720E4` | 972 | 61.0 | command pump: 8-bit command via the inlined bit reader (same helper as rel_1730e0), cmd 1 skips 48 bits and reads a second command that dispatches to fn_1_16F29C / fn_1_173BA8 / fn_1_16F5EC on the global at lbl_1_bss_49064; audit has 2 residual differences (one addi, one stb addressing form). Fuzzy is approximate (difflib over the disassembly); the gap is register colouring and the switch layout |
| `sdk/mtx/mtx.c` | `PSMTXIdentity` | 44 | 19.1 | identity 3x4 store: same values; retail builds the pairs with ps_merge and stores with psq_st, C stores each element |
| `sdk/mtx/mtx.c` | `PSMTXConcat` | 204 | 0 | 3x4 product in retail term order (a0*b0 + a1*b1 + a2*b2, then +a03 on column 3); retail uses paired-single multiply-adds (fused), C uses separate multiply and add, so the last bit can differ; in-place safe like retail |
| `sdk/mtx/mtx.c` | `PSMTXTranspose` | 80 | 0 | 3x3 transpose with zeroed last column; same values, retail merges pairs with ps_merge00/11 and psq_st |
| `sdk/mtx/mtx.c` | `PSMTXInverse` | 248 | 0 | adjugate / determinant inverse with the same cofactors and the -(M^-1 t) column, returns 1 or 0 on det == 0 as retail; retail refines fres with one Newton step where C divides, so 1/det can differ in the last bit |
| `sdk/mtx/mtx.c` | `PSMTXTrans` | 52 | 49.4 | identity with translation column: same values; retail stores in pairs and reuses a zero register |
| `sdk/mtx/mtx.c` | `PSMTXScale` | 40 | 0 | diagonal scale with zero translation: same values; retail stores in pairs |
| `sdk/mtx/mtx.c` | `C_MTXOrtho` | 152 | 97.6 | renamed from `fn_8016D704`; orthographic projection: 1/(r-l), 1/(t-b), 1/(f-n) reciprocals and the 2.0 / -1.0 / 1.0 constants as retail; z row is -1/(f-n) and -f/(f-n) as the asm reads it; scheduling and stores differ |
| `rel/rel_7d86c.cpp` | `fn_1_7D86C` | 124 | 92.7 | mode switch: mode 0 calls fn_1_7DC84 and returns 1, mode 1 and others return 0; stores +0x3C and (+0x38)<<5 through the out pointers; same blocks and calls, GC/2.7 puts the return value in r0 and orders the two field loads differently (audit clean) |
| `rel/rel_7d86c.cpp` | `fn_1_7D8E8` | 68 | 85.5 | same mode switch and field stores without the fn_1_7DC84 call; retail keeps the return value in r7 and loads +0x3C before +0x38, MWCC allocates r0 and schedules the shift earlier (audit clean) |
| `rel/rel_7d86c.cpp` | `fn_1_7D92C` | 216 | 98.1 | one-shot teardown: +0x40 flag guard, global +0x54 switch (4: both flags = self+0x3C != 0, 6: first only, others none), fn_1_7E75C/fn_1_7E988 calls, fn_1_4ABF0 release of +0x3C and flag set; MWCC adds one clrlwi on the first flag before copying it to the second (audit clean) |

### REL 0x2A52FC block: index fill, transform apply, vector grow (2026-12-18, card 514)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_2a52fc.cpp` | `fn_1_2A52FC` | 640 | 81.0 | flag-selected index fill (table at +0x24 or arg+8, count at +0x20/+4) then vtable+0x1C call and fn_1_2A52F8; the fill is unrolled by eight with the table pointer reloaded per store, as retail does, and the tail loop finishes; remaining difference is MWCC register and schedule choice in the prologue and the fill body (audit: 0 clean) |
| `rel/rel_2a52fc.cpp` | `fn_1_2A557C` | 644 | 44.4 | applies the two transform blocks: pos += s*v at +0x60 and the cross-product/transposed-matrix update of +0x70..0x78 for the parent and child entries, gated on flags &0xA0; retail keeps a larger stack frame with lfd/lfs spill slots that MWCC does not reproduce, so the frame and FPR assignment differ (audit: stack frame layout only) |
| `rel/rel_2a52fc.cpp` | `fn_1_2A5800` | 620 | 84.3 | vector<0x80-byte element> reserve: length_error guard through fn_800081C4, allocation through fn_1_236CD0, element copy inlined per field (vt 3CF0/3D14, floats f10[16], b50, f54[5], w68/w6C/w70), swap and fn_1_38238 release; retail keeps saved registers r27..r31 and an `addi` 0x14 base that MWCC folds away, and loads the string pointer with lwz 0x10/0x18 off a non-stack base that ours does not (audit: 155/156 insns) |
| `ig/igA_800B90B4.cpp` | `fn_800B90B4` | 336 | 99.3 | same 84 instructions and calls (fn_8005A8B4 + manager slots +0xB4/+0xE4, fn_8005A728, fn_800E5C0C), same register roles except one copy: retail materialises the zero token of the new-slot loop with `li r29,0`, GC/2.7 copies the loop counter's zero (`mr r29,r28`); fn_800B9204 in the same unit matches |
| `rel/equiv_8c68c.cpp` | `fn_1_8C68C` | 828 | 26.9 | kart state switch: same exit/enter member-pointer handlers and chaining; retail unrolls the chain four times before recursing, ours loops |
| `rel/equiv_8c68c.cpp` | `fn_1_8C9C8` | 64 | 0.0 | state-switch gate: same condition; retail tail-calls fn_1_8C68C forwarding r5 untouched, ours takes it as a third parameter |
| `rel/equiv_8c68c.cpp` | `fn_1_8CA08` | 2076 | 75.2 | pickup/trigger volume scan: same fn_1_13AF40/13AD88 calls, table offsets, quaternion plane push-out; retail saves f25-f31 (register pressure) and reads f27/f28 uninitialised (0 here) |
| `rel/equiv_8c68c.cpp` | `fn_1_8D224` | 1140 | 67.7 | ground probe: same fn_1_232BAC probes and field writes; f2 (second float arg) is read uninitialised by retail on the no-ground path; scheduling of the vector temporaries differs |
| `rel/equiv_8c68c.cpp` | `fn_1_8D698` | 712 | 99.3 | input latch: same fields and edge flags; one scheduling difference |
| `rel/equiv_8c68c.cpp` | `fn_1_8D960` | 1000 | 96.8 | acceleration table blend: same lerp, clamps and modifier multiplies; minor scheduling differences |
| `rel/equiv_8c68c.cpp` | `fn_1_8DD48` | 328 | 78.4 | surface sample update: same fn_8005A5AC/fn_1_197064 calls and position vector; retail keeps extra spill copies of the position |
| `rel/rel_929f4.cpp` | `fn_1_929F4` | 464 | 0 | bump timer decay and hop lift; retail keeps r31 in a 64-byte aligned frame and spills the Vec4 temps, ours drops the dead stores |
| `rel/rel_929f4.cpp` | `fn_1_92BC4` | 1024 | 0 | two-axis rotate-toward-direction (cross, acos, scaled sums) submitted via fn_1_8B78C; retail reads an uninitialised f9 as the cross w and spills dead Vec4 temps, ours omits them |
| `rel/rel_929f4.cpp` | `fn_1_92FC4` | 520 | 0 | tangential push into +0x3B0 gated by the rodata_180 surface table; same maths, retail spills dead Vec4 temps |
| `rel/rel_929f4.cpp` | `fn_1_931CC` | 404 | 0 | contact record lookup/refresh at +0x564 and push into +0x3B0; retail copies the position through several dead stack temps |
| `rel/rel_929f4.cpp` | `fn_1_93360` | 60 | 0 | slide timer reset (audit clean) |
| `rel/rel_929f4.cpp` | `fn_1_9339C` | 380 | 0 | slide timer update with min/max clamps (audit clean apart from branch layout) |
| `rel/rel_929f4.cpp` | `fn_1_93518` | 220 | 0 | speed multiplier from acos(1-t) ramp (audit clean apart from branch layout) |
| `rel/rel_929f4.cpp` | `fn_1_935F4` | 2760 | 77.4 | surface contact event handler (types 1..0x1D, 0x1B bounce); retail saves f26-f31 with psq_st and spills dead Vec4 temps; two redundant flag-byte compares at +0x428 omitted |
| `rel/rel_929f4.cpp` | `fn_1_940BC` | 312 | 0 | kart pair check for contact kinds 6/8 (switch order differs, same results) |
| `rel/rel_94c48.cpp` | `fn_1_94C48` | 3936 | 59.0 | kart state bit-stream writer: same field order (+0x3A0 8 bits, +0x3E0/+0x4C0/+0x430 4 bits, clamped scaled floats, fn_1_95BA8 sub-struct, fn_1_28194 vec, state 5/6 and 1/0xD branches, flag bit +0x458); the inlined byte-swapped bit copy is mirrored, mwcc orders immediates and blocks slightly differently |
| `rel/rel_94c48.cpp` | `fn_1_95BA8` | 1336 | 59.0 | three clamped 8-bit floats (100*2.55, 10*25.5, 10*25.5) through the same inlined bit copy; scheduling differs |
| `rel/rel_94c48.cpp` | `fn_1_960E0` | 4868 | 72.1 | inverse reader: same +0x3A0-change side effects (fn_1_99DF4/99E58, +0xA8/+0xAC lookups via fn_1_196CF0/fn_8005A5AC), field order, scales and sign bits; u32->f32 conversions and block order differ from retail |
| `rel/rel_984c4.cpp` | `fn_1_984C4` | 268 | 69.7 | registers the base-kart loader callbacks (+0x10, +0x1720) and 16 per-kart callbacks (+0x360, stride 0x13C) through fn_1_6DD8; retail reloads lbl_1_bss_E78 for every call, MWCC keeps it and hoists address bases (3 fewer instructions) |
| `rel/rel_984c4.cpp` | `fn_1_985D0` | 5024 | 98.1 | kart physics table loader (key/index reads of fn_1_1798B0 into the block, deg-to-rad scaling, fn_1_13A534 clamps, 1/x entries, fn_1_179780 int at +0xF4); +0x1C stores an uninitialised f29 as retail does (garbage); only register choice differs (audit clean) |
| `rel/rel_984c4.cpp` | `fn_1_99970` | 1156 | 92.4 | per-kart table loader (12 Vec3 rows in a loop from key 0x1C, then four scalars); retail reads lbl_1_bss_E78 with addi+lwz while MWCC emits lwzu (2 extra instructions in retail) and the loop counter/index registers rotate (r28/r29/r31) |
| `rel/equiv_97d54.cpp` | `fn_1_97D54` | 1592 | n/a | TU static initializer: retail builds Vec3-pair temporaries on the stack and copies them into the 0x21C-byte block at `lbl_1_bss_1FE18+0x444`; only the final stores are kept (dead stack temporaries dropped), source words from `lbl_801E6200` / `lbl_1_data_F850`; audit_equiv clean |
| `rel/equiv_97d54.cpp` | `fn_1_9838C` | 180 | n/a | constructor with three `fn_80007024` array-ctor calls and three memsets; audit_equiv clean |
| `rel/equiv_97d54.cpp` | `fn_1_98440` | 72 | n/a | one `fn_80007024` Vec3 array construct at +0x9C; audit_equiv clean |

### REL 0x9EF70 slot table (2026-12-18, card 521)

| Unit | Function | Bytes | Fuzzy % | Reason |
|---|---|---|---|---|
| `rel/rel_9ef70.cpp` | `fn_1_9EF70` | 80 | 76.1 | per-function fuzzy score not reported (76.1 is the unit score): first-free-slot insert over owner slots 0..7 at +8, then fn_1_9F190 init of the new slot object; same calls and control flow, MWCC schedules the slot loop and frees r3/r4 differently (audit: codegen-only) |
| `rel/rel_9ef70.cpp` | `fn_1_9EFC0` | 160 | 80.1 | remove-slot: find the matching slot, shift later slots down and zero slot 7, then decrement the +0x18 counter of every remaining slot whose counter is above the removed one's; same instructions and calls, register allocation and loop shape differ (audit: codegen-only) |
| `rel/rel_9ef70.cpp` | `fn_1_9F060` | 48 | 99.2 | forwards to the holder at owner+0x28 via vtable slot m3; same 12 instructions, only two words differ: MWCC loads the vtable pointer into r4 where retail uses r12 (`lwz r12,4(r3)` / `lwz r12,12(r12)`); tried two struct-field variants, neither changed the register choice |
| `rel/rel_9ef70.cpp` | `fn_1_9F090` | 48 | 99.2 | identical to fn_1_9F060 but calls vtable slot m4; same register-choice difference (MWCC r4 vs retail r12) in two words |
| `rel/rel_9ef70.cpp` | `fn_1_9F0C0` | 208 | 73.2 | per-slot teardown: first loop calls fn_1_9F420 on each non-null slot, then fn_1_9FC88, then the second loop clears the +0x48 flag, calls fn_1_A00D4 and fn_1_306D8 with the (+0x38>>1)&1 and +0x2C arguments; same calls in the same order, scheduling and register use of the loops differ (audit: codegen-only) |
| `rel/rel_9ef70.cpp` | `fn_1_9F190` | 212 | 78.7 | slot-object init: zeroes the +0x15..+0x6C fields to the retail constants (0.0f, 8, -1, 1, zeroed words at +0x50..+0x68) and, when owner+4 is set, fills +0x1C/+0x20 from fn_1_197F88; same field writes and call, FPR and GPR assignment differs (audit: codegen-only) |
| `rel/rel_9ef70.cpp` | `fn_1_9F264` | 444 | 83.6 | update-slot value: reads the s32 array at owner+4+0x10 through fn_1_1978E4, then the 0.8*window threshold test on the step counter at +0x24, the fn_1_80334 call on a new peak, and the +0x28/+0x30/+0x38/+0x40 float updates; same control flow and calls, register allocation and FP scheduling differ (audit: codegen-only) |
| `rel/equiv_09c7ac.cpp` | `fn_1_9C7AC` | 376 | 60 | kart velocity projection onto ground normal; retail uses an aligned (stwux) frame prologue, same calls and float math |
| `rel/equiv_09c7ac.cpp` | `fn_1_9C924` | 1268 | 60 | kart heading/orientation update; same virtual calls, rsqrt and tuning-table reads; aligned-frame prologue and scheduling differ |
| `rel/rel_8ac70.cpp` | `fn_1_8AC70` | 520 | 97.3 | surfparm table builder: same call sequence (fn_80007024 with fn_1_8AE78, fn_1_6EE4, fn_1_179780, two fn_1_1796E8 reads, fn_1_1798B0 x110 in order, fn_1_179630, vtable+0x2C close), same fsubs/fadds constant folding; MWCC assigns self/reader/index/offset to r31/r29/r28/r27 where retail uses r25/r28/r29/r31 (audit clean) |
| `rel/rel_8aef4.cpp` | `fn_1_8AEF4` | 116 | 89.3 | 0x570-byte object alloc through fn_1_236D64 (align 0x11), size store at +4 before the null test, then fn_1_8AFA0(obj, a, b, c, d) on success; same 29 instructions and the same call/argument set, but GC/2.7 keeps the return value in r0 and emits two extra `mr` copies (after the store and after the call); retail uses r4 for it and joins with `mr r3,r4`; reordering the store/test and void*/u32* variants did not remove the copies (W0.4) |
| `rel/equiv_09adf0.cpp` | `fn_1_9ADF0` | 464 | 51.7 | kart physics: two impulses along the track frame and the engine vector, same Q.1B0 scale; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9AFC0` | 508 | 58.6 | kart physics: ground contact query through fn_1_232BAC, same surface kind ranges and contact fields; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9B1BC` | 320 | 49.0 | kart physics: lateral impulses on rows P.30 and P.10; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9B2FC` | 152 | 44.6 | kart physics: impulse on P.40 scaled by P.60; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9B394` | 1028 | 28.2 | kart physics: up-vector alignment: same cross product, two acos angles with their sign tests and fn_1_8B78C call; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9B798` | 276 | 79.0 | kart physics: signed angle with dead zone; clamp order differs; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `rel/equiv_09adf0.cpp` | `fn_1_9B8AC` | 624 | 60.2 | kart physics: contact refresh: same five calls, vtable slots and field copies; retail also spills dead vec4 temps (the w loads the audit lists) to an aligned stack frame |
| `sdk/os/OSReset.c` | `OSSetResetCallback` | 116 | 100.0 | every instruction equal; the statics it reads are defined in this unit, so sda21 uses base r0 where retail uses r13 (bytes differ, behaviour equal) |
| `sdk/os/OSReset.c` | `fn_80180584` | 664 | 27.5 | reset-button state machine: same branches, stamps and threshold formulas (0x431BDE83 and 0x10624DD3 scalings, 100 us and 40 ms windows, boot flag byte 0x800030E3); the 64-bit stamp helpers and signed compares go through __shl2i/__shr2u calls, so the schedule and the code size (764 vs 664 B) differ |
| `rel/rel_635c.cpp` | `fn_1_635C` | 1168 | 22.3 | bit-stream string reader: 16-bit LE length (LSB-first bits), copy of min(n, max-1) 8-bit bytes into the 16-byte buffer, skip of the rest, NUL terminator, zero bytes and no cursor move past the bit length; retail copies in byte-chunks (292 vs 83 insns), so the schedule and code size differ |
| `rel/rel_564b4.cpp` | `fn_1_569D8` | 1284 | 77.3 | target scan with sqrtf distance: same control flow and calls; retail also spills dead vec4 temps and saves f31, which the C does not reproduce |
| `rel/rel_564b4.cpp` | `fn_1_567B0` | 552 | 97.5 | list scan: same logic; register allocation of the iterator and counters differs |
| `rel/rel_564b4.cpp` | `fn_1_564B4` | 432 | 98.7 | list scan: same logic; sret iterator address is materialised before the rodata base instead of after |
| `rel/rel_564b4.cpp` | `fn_1_57184` | 164 | 99.5 | same instructions; lis of rodata_14674 and bss_36DB4 are scheduled in the opposite order |
| `rel/rel_564b4.cpp` | `fn_1_56F18` | 432 | 99.8 | list scan: same logic; one register swap around the counter increment |
| `auto/tu_2a88b8.cpp` | `fn_1_2A8954` | 252 | 93.0 | union-find reset: same calls, fill and pair loop; only the register choice of the fill loop and the li/lwz/stw order of the list clear differ |
| `auto/tu_2a88b8.cpp` | `fn_1_2A8A50` | 296 | 91.2 | next-class extraction: same loops and stores; retail saves r27..r31 with stmw, mwcc emits _savegpr_27 |
| `auto/tu_2a8be4.cpp` | `fn_1_2A8C28` | 1336 | 84.1 | time step to target: same listener loops, vtable slots (0x1C/0x20/0x28/0x2C/0x3C/0x40/0x4C), calls and time carry; the time compare and the sub-step Time temporaries schedule differently, frame 0x80 vs 0xA0, _savegpr instead of stmw |
| `auto/tu_2a8be4.cpp` | `fn_1_2A9160` | 2052 | 79.2 | island contact merge: same calls, field copies and swap-removal loops; retail's inlined find loops and register allocation differ, retail passes an uninitialised stack byte to fn_1_253D54 |
| `auto/tu_0aab9c.cpp` | `fn_1_AAC38` | 220 | 85.4 | ring-queue pop and replay: same fields and calls; register choice and load order of the queue item differ |
| `auto/tu_0aab9c.cpp` | `fn_1_AAD14` | 448 | 81.1 | play request: same calls, list walk and ref-count swap; register allocation and the id compare differ |
| `auto/tu_0aab9c.cpp` | `fn_1_AAF60` | 392 | 87.7 | entry load: same call sequence and ref-count swap; scheduling of the sound-ref block differs |
| `auto/tu_0aab9c.cpp` | `fn_1_AB0E8` | 408 | 79.8 | listener transform: same calls and stores; retail reads four uninitialised stack floats (zeroed here) and schedules the copies differently |
| `auto/tu_0aab9c.cpp` | `fn_1_AB280` | 164 | 86.6 | set-array-by-name: same strcmp loop and stores; loop rotation differs |
| `auto/tu_0aab9c.cpp` | `fn_1_AB324` | 468 | 93.3 | reload all entries: same calls; scheduling of the inlined entry load differs |
| `auto/tu_0aab9c.cpp` | `fn_1_AB4F8` | 1148 | 96.6 | per-frame update: same control flow and calls; scheduling of the inlined entry loads differs |
| `auto/tu_0aab9c.cpp` | `fn_1_AB974` | 332 | 96.4 | free entries: same calls and vtable free; element-pointer bump order in the destructor loop differs |
| `rel/rel_90774.cpp` | `fn_1_90774` | 848 | 81.8 | steer spin integrator + axis push; retail spills dead Vec4 temps and keeps r30/r31 in a 176-byte frame, ours drops the dead stores |
| `rel/rel_90774.cpp` | `fn_1_90AC4` | 756 | 79.5 | pitch spin integrator (always rotates, sign flip when airborne); same dead Vec4 spills and register choice as fn_1_90774 |
| `rel/rel_90774.cpp` | `fn_1_90DEC` | 240 | 47.6 | height-excess push down the +0x50 axis; retail copies the axis through a stack Vec4, ours folds it |
| `rel/rel_90774.cpp` | `fn_1_90EDC` | 756 | 68.7 | grip impulses with eased target vector; retail copies each axis to a dead stack Vec4, ours does not |
| `rel/rel_90774.cpp` | `fn_1_911D0` | 84 | 89.9 | timer arm or clear; scheduling differences only |
| `rel/rel_90774.cpp` | `fn_1_9123C` | 300 | 76.8 | grip vector pick/scale/ramp blend; same maths, register and scheduling differences |
| `rel/rel_90774.cpp` | `fn_1_91368` | 28 | 14.3 | retail only compares +0x42C with +0x2E4/+0x2E8 and returns via cr0 (no r3 value); ours is empty, nothing observable in C |
| `rel/rel_90774.cpp` | `fn_1_91384` | 1524 | 67.0 | force accumulation (engine/brake/push); retail spills dead Vec4 temps and reads an uninitialised w for fn_1_197278, ours omits them |
| `auto/tu_09aa24.cpp` | `fn_1_9AA24` | 612 | 83.5 | kart sub-object constructor; same calls, list walk and swap-remove; mwcc colours registers differently (self in r26 vs r25) |
| `auto/tu_09acfc.cpp` | `fn_1_9ACFC` | 240 | 51.9 | retail copies the event and kart positions into dead stack Vec4s (16-aligned frame, stwux); mwcc drops those stores in ours |
| `rel/rel_9297c.cpp` | `fn_1_9297C` | 120 | 73.3 | kart state reset: -1.0 and 2.0*+0x274 stores, optional virtual call on +0x38 with a zero arg; same stores and call; retail keeps self in r31 before the first store and loads the vtable through r12, ours uses r3 and r5 (22 of 30 words equal, rest reordered) |
| `auto/tu_09bd94.cpp` | `fn_1_9BD94` | 440 | 53.7 | tangent push: project +0x70 vector off the body normal, add normal*scale, submit via fn_1_8B78C; retail keeps dead Vec4 temps (separate fmuls/fsubs, 16-aligned frame), ours fuses to fnmsubs/fmadds |
| `auto/tu_09bd94.cpp` | `fn_1_9BF4C` | 1704 | 89.3 | kart sub-object update: normalise +0x70 direction, tuning-driven virtual calls (slots 0x38-0x48), acos gate, impulse clamp added to body velocity; the aligned Vec4 copies are loaded as doubles here, plus float-register scheduling differences |
| `auto/tu_09c6c8.cpp` | `fn_1_9C6C8` | 108 | 84.9 | constructor: (0,1,0) at +0x70; retail stores uninitialised f31 at +0x7C (and saves it), ours stores 0.0f |
| `rel/rel_91978.cpp` | `fn_1_91978` | 348 | 73.0 | clamped drag impulse on the body; retail has the 16-byte-aligned stwux frame and a dead copy of the direction vector (word 0x5C), same impulse and state resets |
| `rel/rel_91978.cpp` | `fn_1_91AD4` | 880 | 53.0 | plane-limit and tangent-velocity impulses; retail builds aligned vec4 temporaries (dead word copies, stwux frame) and an inline frsqrte normalise, ours uses sqrtf; same arithmetic |
| `rel/rel_91978.cpp` | `fn_1_91EB4` | 220 | 95.4 | two handle lookups validated by fn_8005A5AC; same calls, minor register allocation differences |
| `rel/rel_91978.cpp` | `fn_1_91FA8` | 144 | 76.1 | state change helper: clears driver bit 0xD, stores +0x505, calls fn_1_8C9C8(k,9,0), fn_1_53A74; same calls, register allocation differs |
| `rel/rel_91978.cpp` | `fn_1_92038` | 448 | 92.3 | boost table apply (idx*12 at +0x1E4); same stores and virtual slot 0x34 call, max/min select branches differ |
| `rel/rel_91978.cpp` | `fn_1_921F8` | 124 | 92.5 | boost table clamp-apply; same stores, max select branch layout differs |
| `rel/rel_91978.cpp` | `fn_1_92274` | 1800 | 76.6 | per-frame boost update: timer, spin rotation (cos/sin, fn_1_17E3C, fn_1_37C78), speed multipliers, impulse; retail aligned stwux frame and dead vec4 word copies, state-in-{5,6} flag materialised differently |
| `rel/rel_9dfa0.cpp` | `fn_1_9DFA0` | 2380 | 61.1 | three passes over entries appended by fn_1_2359C8 (pair/ray placement through fn_1_CAF38, fn_1_232BAC, quaternion from fn_1_9E8EC); same calls, slots and offsets; retail spills many dead Vec4/quaternion copies into its 0x3C0 frame and reads an uninitialised w lane (sp+0x6C) for fn_1_5AF9C, ours omits them (1804 B vs 2380 B) |
| `rel/rel_9e998.cpp` | `fn_1_9E998` | 228 | 99.6 | event type 6 dispatcher; same code except that the two flag registers (r29/r30) are swapped and retail tests the flag with clrlwi. instead of cmplwi |
| `rel/rel_9ede4.cpp` | `fn_1_9EDE4` | 308 | 98.6 | handle rebind; retail keeps an empty then-branch (`b` over the `li r30,0`) after the fn_8005A5AC test, mwcc drops it in ours (one instruction shorter, later offsets shift) |
| `rel/rel_38fc.cpp` | `fn_1_3C0C` | 136 | 98.2 | lerp(a, b, rand/2^31); same ops, only the float register numbering differs (retail holds b-a in f3, ours in f0) |
| `rel/rel_38fc.cpp` | `fn_1_3D04` | 124 | 76.3 | a*(2*rand/2^31)-a; same ops and constants, retail forms rodata addresses with lis+@l loads, ours keeps addi base registers and a different load schedule |
| `sdk/gx/GXDstAlpha.c` | `GXSetDstAlpha` | 60 | 59.7 | cmode1 low byte = alpha and bit 8 = enable, same stores and gx->bpSentNot; retail masks both arguments with clrlwi before the rlwimi inserts, mwcc drops those masks (15 vs 14 insns, the same `0x61` FIFO write) |
| `rel/rel_292080.cpp` | `fn_1_2921A8` | 48 | 96.7 | byte store loop over the +0x290 array; same code, the induction variable and the byte offset swap registers (r5/r6 vs r6/r7 in retail); unit uses the speed flag set |
| `rel/rel_292208.cpp` | `fn_1_292208` | 960 | 82.5 | rigid body integrator (position, quaternion, velocity/angular update through fn_1_5B004 and frsqrte normalise); same calls and field stores including the uninitialised f31 written to +0x5C; retail interleaves the old-quaternion stack copies and the sum of squares differently, so register assignment and scheduling differ |
| `rel/rel_292208.cpp` | `fn_1_2925C8` | 848 | 94.0 | interpolation toward the snapshot at +0x150 with the same renormalise; same calls, stores and uninitialised-lane writes; fmuls/fadds scheduling and f4-f8 temp assignment differ |
| `rel/rel_61b60.cpp` | `fn_1_61B60` | 3336 | 93.1 | bit-stream record reader (30 inlined single-bit flags, int/float fields, two vectors, normalised direction); same calls, offsets and order; differs in register scheduling of the FPR/stack temporaries around fn_1_28A70 and rodata float loads (volatile externs keep them unhoisted) |
| `rel/rel_61b60.cpp` | `fn_1_62868` | 600 | 59.4 | signed scaled bit-field reader (n-1 magnitude bits via the byte-chunk copy loop, then a sign bit); same algorithm and constants; mwcc allocates the loop registers differently (r28-r31 vs retail r29 savegpr) |
| `rel/rel_62ac0.cpp` | `fn_1_62AC0` | 1748 | 15.6 | reads four n-bit little-endian fields from the bit stream (+4 data, +0xC pos, +0x10 limit) mapped into [lo, hi]: first negated into out+0xC, then out+0/4/8; retail inlines the byte-wise 4-byte stack buffer read and byte swap per field, this reads the same bits directly (callers pass at most 32 bits) |
| `rel/rel_62ac0.cpp` | `fn_1_63194` | 1628 | 16.4 | reads three (n-1)-bit magnitudes each followed by a sign bit, scaled by scale/(2^(n-1)-1) into out+0/4/8; same inlined bit-reader difference as fn_1_62AC0 |
| `rel/rel_140c00.cpp` | `fn_1_140C00` | 1084 | 81.7 | VV block-cache read (LRU block pick, memcpy, checksum-verified block load through fn_1_1408C8 with 3 retries, decompressor handler dispatch); same calls, field offsets and control flow; retail keeps the destination in a stack slot and allocates registers r14-r31 differently |
| `rel/rel_140c00.cpp` | `fn_1_14103C` | 312 | 82.3 | file seek (whence 0/1/2, walk of the block chain by pos>>16); same code, retail recomputes the handle address (base+0x128, then +h*24) per access, ours folds it into displacements |
| `rel/rel_140c00.cpp` | `fn_1_141174` | 352 | 79.1 | name lookup (lowercase via __lower_map, crc32, scan of the 0xC-byte name table); retail keeps vv base in r31 and re-addresses the name buffer, ours hoists it into r30; result flag via branch vs ours via subfe |
| `rel/rel_140c00.cpp` | `fn_1_1412D4` | 384 | 94.5 | cache block count setter (frees old blocks, allocates n 0x10000-byte blocks); same calls; register assignment differs |
| `rel/rel_140c00.cpp` | `fn_1_141454` | 200 | 67.3 | aux buffer setter (0x40-aligned allocation); same calls and stores; retail keeps &vv.aux in r30 and &vv.mem as a separate pointer for the free call, ours folds them into displacements |
| `rel/rel_973e4.cpp` | `fn_1_973E4` | 1256 | 22.0 | reads 3 bytes from the bit stream into 3 floats (100/255, 10/255, 10/255 scales); retail inlines the byte-swapped bit-copy loop three times, ours assembles each byte directly |
| `rel/rel_973e4.cpp` | `fn_1_978CC` | 288 | 96.5 | sets +0x3A0 id, fn_1_99DF4/99E58 registration, +0xA8/+0xAC handle lookups; branch layout differs slightly |
| `rel/rel_973e4.cpp` | `fn_1_979EC` | 548 | 71.5 | field initialiser (same stores and values, same order); mwcc store/load scheduling and register use differ |
| `rel/rel_973e4.cpp` | `fn_1_97C10` | 184 | 91.1 | removes entries equal to self from the child lists (fn_1_97CE0); block order differs |
| `rel/rel_5950c.cpp` | `fn_1_59550` | 1216 | 88.7 | race object destructor (list unlink of self from lbl_1_bss_14254, free of the list when empty, manager releases through fn_1_69010, 22 sub-object destructors); same calls, offsets and branch structure; the inlined list erase differs in load scheduling (tail loaded earlier in retail) |
| `rel/rel_59b60.cpp` | `fn_1_59B60` | 44 | 94.5 | mode class == 2 wrapper around fn_1_59BB8; same calls; minor scheduling difference |
| `rel/rel_59b60.cpp` | `fn_1_59B8C` | 44 | 94.5 | mode class == 3 wrapper around fn_1_59BB8; same calls; minor scheduling difference |
| `rel/rel_59b60.cpp` | `fn_1_59BB8` | 92 | 64.4 | mode (0..26) to class 1/2/3 by range compares; same results for every input, retail branch layout (shared return blocks) differs |
| `rel/rel_59d80.cpp` | `fn_1_59DE8` | 300 | 63.9 | listener matrix setup (+0xC90 override, +0xC84 flag, scaled offset vector from fn_1_59F14 added to +0x58); same calls and offsets; retail also keeps stack copies of the vector (dead stores) and interleaves fmuls/fadds differently |
| `rel/rel_59f38.cpp` | `fn_1_59F38` | 120 | 72.7 | spawn record copy into +0x88/+0x8B0..+0x8CF; same loads and stores, load/store scheduling differs |
| `rel/rel_7b8ec.cpp` | `fn_1_7B8EC` | 1480 | 75.6 | AI controller destructor; same virtual deletes, list clears (three inlined unlink loops) and final free; register allocation and inlined list-erase scheduling differ |
| `rel/rel_7b8ec.cpp` | `fn_1_7BF5C` | 944 | 96.1 | per-frame event dispatch / arming; same calls and branch order; minor scheduling and branch-layout differences |
| `rel/rel_7c344.cpp` | `fn_1_7C344` | 340 | 98.6 | attach actor: free-chain node push, count-scaled fields; same stores, minor scheduling |
| `rel/rel_7c344.cpp` | `fn_1_7C498` | 720 | 82.7 | detach actor: three inlined list remove-all loops; same logic, register and branch layout differ |
| `rel/rel_58268.cpp` | `fn_1_58268` | 8 | 0.0 | adjustor thunk, `this - 0x30` tail call to fn_1_5821C; GC/2.7 emits a call frame instead of retail's `b` |
| `rel/rel_58268.cpp` | `fn_1_58270` | 8 | 0.0 | adjustor thunk, `this - 0x30` tail call to fn_1_57614; GC/2.7 emits a call frame instead of retail's `b` |
| `rel/rel_58268.cpp` | `fn_1_58278` | 1224 | 98.1 | race HUD widget set-up (8 optional widgets by flag/mask bits, refcount release after each); same calls, vtable slots and branches; register/stack allocation differs |
| `rel/rel_58268.cpp` | `fn_1_58768` | 3488 | 72.0 | race object constructor (field init, 21 fn_1_1061B0 widgets, slot list insert into lbl_1_bss_14254, name formatting, spawn/fx setup); same calls and stores; scheduling and stale-register args (fn_80007024, fn_1_1DC854 r5..r7) differ |
| `rel/rel_64170.cpp` | `fn_1_64170` | 1160 | 87.6 | AI driver per-frame update (node window advance, plane/direction rebuild, stuck timer, helper calls); same calls, offsets and constants; retail keeps the by-value vector temporaries on the stack and schedules the float chain differently |
| `rel/rel_64170.cpp` | `fn_1_645F8` | 208 | 90.7 | AI driver reset (flags, timers, fn_1_80264 scale); same stores and calls; register assignment and store order differ |
| `rel/rel_64730.cpp` | `fn_1_647E0` | 436 | 67.0 | re-seed of node window and plane; same calls and offsets; retail keeps by-value Vec temporaries as dead stack stores |
| `rel/rel_64730.cpp` | `fn_1_64994` | 436 | 59.2 | look-ahead vector (normalised velocity or body direction times +0x1E0); same math; retail keeps stack copies of the vectors |
| `rel/rel_64730.cpp` | `fn_1_64B48` | 272 | 35.9 | within-reach test of two squared distances; same compares; retail keeps stack copies of the vectors and a callee-saved float |
| `rel/rel_64730.cpp` | `fn_1_64D34` | 308 | 80.8 | steering axis clamp per kart state; same results; float register assignment differs |
| `rel/rel_64730.cpp` | `fn_1_64E68` | 140 | 69.3 | throttle/brake axes; same results; float register assignment and load order differ |
| `rel/rel_64730.cpp` | `fn_1_64F4C` | 1116 | 55.8 | steering angle between plane-projected vectors (acos of normalised dot, sign from cross product); same calls and math; retail keeps by-value vector temporaries and schedules differently |
| `cri/cri_801b1880.cpp` | `fn_801B1880`, `fn_801B1918` | 152, 152 | 65.1, 65.1 | MPEG start-code classifier: same byte merge and results; mwcc builds a compare tree where retail uses a 7-entry jump table (0x1BC falls to the range test) |
| `cri/cri_801b1880.cpp` | `fn_801B19B0`, `fn_801B1A48`, `fn_801B1AE0` | 152, 152, 172 | 77.9, 77.9, 58.9 | 32-byte context field copy with the invalid-context check; load/store pairing and register choice differ |
| `cri/cri_801b1c04.cpp` | `fn_801B1C04`, `fn_801B1DEC`, `fn_801B1E1C`, `fn_801B1F5C` | 152, 48, 180, 228 | 96.4, 80.4, 94.6, 78.3 | handle-pool state checks and error callback; `x == 1 ? -1 : 0` idiom and the pool global load (retail loads it straight off `lis`) differ |
| `cri/cri_801b1c04.cpp` | `fn_801B1C9C`, `fn_801B2040` | 336, 288 | 36.4, 54.2 | pool entry alloc / pool init: same state values (1 free, 2 used), -1 fill; retail unrolls the stores (43 words, 8-wide init loop), ours counted loops |
| `cri/cri_801b1c04.cpp` | `fn_801B2160`, `fn_801B2468`, `fn_801B2514` | 776, 172, 1108 | 40.8, 67.3, 22.0 | scan-table setup and block decode setup: same tables, offsets and callbacks at +0x12E8/+0x12EC; retail unrolls the 64-entry loops and the 192 `stfd` fill, schedules differently |
| `auto/tu_026c48.cpp` | `fn_1_26C48` | 300 | 80.5 | input control table walk: lbl_967C handle cache, per-entry sub-record calls (fn_1_2C680) with the same argument values; register allocation and loop scheduling differ |
| `auto/tu_026c48.cpp` | `fn_1_26D74` | 228 | 69.0 | iterator walk over obj+0x3A4 with vtable slot 0x14 and reset of the entry table; same calls and offsets; loop layout and register allocation differ |
| `auto/tu_026c48.cpp` | `fn_1_26E98` | 40 | 100.0 | copy 0x10 bytes from r4 into obj+0xC through fn_1_13A368; objdiff reports byte-exact, the unit stays Equivalent because its siblings do not match |
| `rel/rel_1f3a5c.cpp` | `fn_1_X001F3A5C` | 396 | 97.1 | vvFireComet meta-field registration; same calls; only saved-register assignment of the meta pointer differs |
| `rel/rel_1f3e80.cpp` | `fn_1_X001F3E80` | 256 | 98.0 | vvFireWork meta-field registration; same calls; only saved-register assignment differs |
| `rel/rel_1f4130.cpp` | `fn_1_1F41CC` | 260 | 96.6 | pool init; same calls and stores; arg register order and branch layout differ |
| `rel/rel_1f4130.cpp` | `fn_1_1F4330` | 108 | 95.9 | pool reset (never called); zero register reuse differs |
| `rel/rel_1f4130.cpp` | `fn_1_1F439C` | 176 | 99.5 | free-slot release; one register differs |
| `rel/rel_1f4130.cpp` | `fn_1_1F444C` | 272 | 90.4 | particle spawn; same logic; register and vtable load scheduling differ |
| `rel/rel_1f4130.cpp` | `fn_1_1F455C` | 716 | 39.7 | particle polynomial rebase by clock; same arithmetic; retail spills temporaries to the stack and uses f30/f31, order differs |
| `rel/rel_1f4130.cpp` | `fn_1_1F4828` | 412 | 94.6 | pool tick (hot); same logic; register assignment differs |
| `rel/rel_16504.cpp` | `fn_1_16504` | 140 | 87.7 | chase camera reset; same loads and stores; order of the offset y/z copies against the 0.0f load differs |
| `rel/rel_16504.cpp` | `fn_1_16590` | 1484 | 91.7 | chase camera offset update; same arithmetic, branches and calls; scheduling, stack slots of vector temporaries and register assignment differ; blend factor uninitialised for a state above 3, as in retail |
| `rel/rel_16504.cpp` | `fn_1_16B5C` | 1172 | 71.2 | chase camera wall pull-in; same arithmetic and calls; larger frame, two more saved FPRs, vector load/store order differs |
| `rel/rel_1a2f0.cpp` | `fn_1_1A2F0` | 1124 | 93.5 | camera parameter copy constructor: same instruction count, fields and offsets; FPR rotation and the scheduling of the word/vtable stores differ. A real base/derived class gets to 12 differing lines but emits `__vt__` symbols instead of lbl_1_data_2270/24CC, and stores the word after the vtable |
| `rel/rel_1a754.cpp` | `fn_1_1A754` | 4156 | 71.0 | camera update: same call sequence, offsets and arithmetic; 873 vs 1039 instructions because retail keeps dead stack copies of the vector temporaries. Audit leftover: the preset vectors at +0x104 are read as 0x104/0x108/0x10C(base) instead of 0/4/8 off an added pointer (same addresses) |
| `rel/rel_18248.cpp` | `fn_1_18248` | 316 | 100.0 | camera push-back; every instruction equal, but the float literals and the u32 conversion double sit in the unit's own .rodata where retail reads the pool shared with the neighbouring auto units |
| `rel/rel_18248.cpp` | `fn_1_18384` | 2748 | 100.0 | smoothed camera matrix; every instruction equal, own .rodata pool as above |
| `rel/rel_18f78.cpp` | `fn_1_18F78` | 1016 | 100.0 | averaged track normal; every instruction equal, own .rodata pool (literals, s32 conversion double, sqrtf constants) as above |
| `rel/rel_16ff0.cpp` | `fn_1_16FF0` | 1056 | 55.9 | camera look-ahead along a direction after a ray hit: same arithmetic and calls; retail builds it from inline vector classes with many stack temporaries, the plain float C is shorter |
| `rel/rel_16ff0.cpp` | `fn_1_17410` | 936 | 57.8 | smoothed camera offset (frame-rate scaled rate, function-local static 150): same arithmetic and calls; same vector-temporary difference |
| `rel/rel_17924.cpp` | `fn_1_17924` | 1024 | 60.1 | collision volumes for the named level boxes (axis-aligned and rotated): same calls; same vector-temporary difference, and the uninitialised retail FPR in the quaternion pad word is not written |
| `rel/rel_17f40.cpp` | `fn_1_17F40` | 776 | 70.7 | camera zone blend: same logic; retail keeps the blend vectors on the stack and uses one register fewer (literal pool base here) |
| `auto/tu_01b8b8.cpp` | `fn_1_1B8B8` | 180 | 93.6 | camera blend of two floats; same formula, no fused multiply; factor register and literal reload differ |
| `auto/tu_01b8b8.cpp` | `fn_1_1B96C` | 352 | 64.6 | vector version; retail keeps dead stack temporaries of the vector operators, ours does not |
| `auto/tu_01bafc.cpp` | `fn_1_1BAFC` | 400 | 91.8 | parameter block constructor; same stores and calls; vtable store address setup differs |
| `auto/tu_01be50.cpp` | `fn_1_1BF24` | 284 | 99.4 | camera switch test; two saved registers swapped |
| `auto/tu_01be50.cpp` | `fn_1_1C040` | 1008 | 98.8 | camera scoring; register assignment differs |
| `auto/tu_01c4e8.cpp` | `fn_1_1C4E8` | 244 | 86.6 | parameter block constructor; same as `fn_1_1BAFC` |
| `auto/tu_01c718.cpp` | `fn_1_1C718` | 464 | 58.2 | rail camera update; retail keeps extra vector copies on the stack; `pos.z` sum is not fused (1 ulp) |
| `auto/tu_01c944.cpp` | `fn_1_1C944` | 200 | 90.6 | rail path binding; register assignment differs |
| `auto/tu_01c944.cpp` | `fn_1_1CA0C` | 488 | 73.5 | first path point in range; retail keeps extra vector copies on the stack |
| `auto/tu_01c944.cpp` | `fn_1_1CBF4` | 408 | 68.5 | current path point in range; retail keeps extra vector copies on the stack |
| `rel/rel_1ff38.cpp` | `fn_1_1FF38` | 108 | 84.4 | constructor: same stores and two identity calls; retail keeps a dead copy of `this` in r6 (one extra `mr`), which moves the base vtable address to r5 and shifts the schedule; no inline-constructor, base-class or member shape reproduces it |
| `rel/rel_1749c4.cpp` | `fn_1_1749C4` | 1532 | 92.6 | entity update writer (hot); same logic, bit writer checked against a naive one on a host; retail reloads the stream position when it reserves the length field, register assignment differs |
| `rel/rel_215ad0.cpp` | `fn_1_2161DC` | 1668 | 98.7 | music stream open; same instruction sequence (417/417); only register assignment differs (audit_equiv disp notes for 0x50/0x56 are tracking noise) |
| `auto/tu_01cdbc.cpp` | `fn_1_1CDBC` | 80 | 80.5 | camera parameter constructor (base vtable, derived vtable, reset); retail has a dead `mr r7,r31` and schedules both vtable loads first |
| `auto/tu_01cfb8.cpp` | `fn_1_1CFB8` | 920 | 86.5 | object-attached camera update; same logic and calls; retail stores a third dead copy of each matrix row, register assignment differs |
| `auto/tu_01d4e8.cpp` | `fn_1_1D4E8` | 116 | 54.9 | orbit camera constructor; same stores and call; retail has a dead `mr r7,r31` and a different schedule |
| `auto/tu_01d5b8.cpp` | `fn_1_1D5B8` | 1308 | 85.9 | orbit camera update with world collision; same logic, calls and stack layout; register assignment and scheduling differ |
| `auto/tu_01f0f4.cpp` | `fn_1_1F0F4` | 1936 | 70.3 | target camera update with world collision; same logic and calls; vector stack copies and register assignment differ |
| `auto/tu_01f0f4.cpp` | `fn_1_1F92C` | 172 | 58.7 | target still in the player list; retail keeps the list iterator on the stack |
| `auto/tu_01f9e4.cpp` | `fn_1_1F9E4` | 556 | 76.4 | can a kart be watched from; vector stack copies differ |
| `auto/tu_01f9e4.cpp` | `fn_1_1FC10` | 228 | 76.4 | nearest watchable kart; retail keeps the list iterator on the stack |
| `auto/tu_01f9e4.cpp` | `fn_1_1FCF4` | 264 | 85.4 | current target still valid (inlines the list search); list iterator kept in a register |
| `auto/tu_01db30.cpp` | `fn_1_1DB30` | 1028 | 62.8 | camera activation: same calls, segments, mask and stores; retail keeps many more Vec3 temporaries on the stack and saves f19..f31 |
| `auto/tu_01e14c.cpp` | `fn_1_1E14C` | 1076 | 68.3 | side camera update with world collision; same logic and calls; retail keeps extra vector copies, register assignment differs |
| `auto/tu_01e670.cpp` | `fn_1_1E670` | 148 | 75.6 | camera parameter constructor; same stores and constants, address materialization and schedule differ |
| `auto/tu_01e7b4.cpp` | `fn_1_1E7B4` | 72 | 90.8 | follow camera constructor; same stores; retail has one extra `addi` before the first constant load (audit_equiv flags the resulting `lfs 0x0`; an array declaration did not change the emitted form) |
| `auto/tu_01e858.cpp` | `fn_1_1E858` | 1500 | 62.3 | smoothed follow camera update with world collision; same logic and calls; retail keeps extra vector copies, register assignment differs |
| `rel/rel_19370.cpp` | `fn_1_19370` | 744 | 52.7 | smoothed camera up vector: same calls and arithmetic; retail keeps many dead stack copies of the vector temporaries (186 vs 131 instructions). Audit leftover: the u32 conversion double comes from the unit's own .rodata |
| `rel/rel_19658.cpp` | `fn_1_19658` | 460 | 75.2 | view selection: same calls, offsets and arithmetic; retail keeps the old and new toggle in separate saved registers (one more than ours). Audit leftover: the view-index constants 2 and 4 are loaded in the other order (commutative sum) |
| `rel/rel_1983c.cpp` | `fn_1_1983C` | 644 | 75.6 | field-of-view blend: same calls and arithmetic; retail expands the frame-rate blend twice with different register use. Audit leftover: the u32 conversion double comes from the unit's own .rodata |
| `rel/rel_19b14.cpp` | `fn_1_19B14` | 2012 | 64.8 | camera update wrapper: same calls, offsets and arithmetic; retail keeps more dead stack copies of the vector temporaries, and the literals sit in the unit's own .rodata |
| `rel/rel_1d9718.cpp` | `fn_1_1D9824` | 1644 | 96.7 | scene attach: node count, last indices of the two meta types and the five refcounted lists rebuilt from the pool; same calls, stores and refcount protocol; retail keeps the state address and the list copy in two more saved registers and leaves the list pointer uninitialised when the second argument is set (always set here). The audit note about gaps at 0x670..0x6A0 is the nested `slots[]` array |
| `rel/rel_e3838.cpp` | `fn_1_E3838` | 2668 | 86.4 | HUD scene-object setup: same calls, offsets, virtual slots and refcount protocol; differs in how often the type-test address is rematerialised and in register use. Audit leftover: one `li` and one refcount mask test pair up with neighbouring instructions (alignment noise) |
| `rel/rel_e4400.cpp` | `fn_1_E4400` | 892 | 92.6 | HUD scene-object release: same calls, offsets and stores; register allocation and scheduling differ |
| `rel/rel_ff378.cpp` | `fn_1_FF378` | 456 | 99.7 | same instructions and relocations; the unit links a weak `HudModelRef` destructor retail does not have, so it cannot be Matching |
| `rel/rel_ff6f8.cpp` | `fn_1_FF6F8` | 160 | 92.7 | ctor of the flying-fruit element: same release/create/stores; retail takes the .rodata float through lis/addi and saves one more register |
| `rel/rel_ff6f8.cpp` | `fn_1_FF798` | 456 | 95.6 | same calls and stores; the string base is re-materialised per use instead of kept in a saved register |
| `rel/rel_ff6f8.cpp` | `fn_1_FFA0C` | 260 | 96.8 | same compare chain and parsers; string base address folding and register use differ |
| `rel/rel_ff6f8.cpp` | `fn_1_FFB10` | 240 | 98.3 | same calls, float copies and vec2 compare; string base address folding differs |
| `rel/rel_ff6f8.cpp` | `fn_1_FFCCC` | 1392 | 86.9 | same state machine, calls and arithmetic; retail addresses the element through extra base pointers. The u32 conversion double comes from the unit's own .rodata |
| `rel/rel_5153c.cpp` | `fn_1_5153C` | 124 | 96.6 | gauge ratio >= 0.5 test; ours computes the flag in r0 and copies it to r5 |
| `rel/rel_5153c.cpp` | `fn_1_516B8` | 84 | 97.1 | max(distance - 2.5, 2.0) copied as a word; same instructions, FP registers differ |
| `rel/rel_5153c.cpp` | `fn_1_5170C` | 76 | 98.4 | 1 - min(1, distance / range) copied as a word; same instructions, FP registers differ |
| `rel/rel_51b40.cpp` | `fn_1_51B40` | 272 | 54.5 | input state constructor; same stores and calls; retail has a dead `mr r7,r31` and indexes the reset loop with stfsx/stbx |
| `rel/rel_51b40.cpp` | `fn_1_51D48` | 992 | 95.6 | per-frame input sampling; same logic and calls; retail reloads 0.0/0.5 in the second and third abs test |
| `rel/rel_51b40.cpp` | `fn_1_521A0` | 3816 | 92.1 | input state bit-stream writer; same instruction count (954); retail reloads the clamp limits in the branches, ours keeps copies in FP registers |
| `rel/rel_270648.cpp` | `fn_1_270648` | 596 | 98.7 | queues a body and records its contact pairs with inactive bodies; same instruction sequence (149/149), register assignment differs in the two find loops (audit_equiv's 0x19 note is tracking noise) |
| `rel/rel_270648.cpp` | `fn_1_270A54` | 776 | 99.1 | activates a body, moves its touching pairs to the entity pair list and recurses; same instruction sequence, only the r26-r29 assignment differs |
| `rel/rel_270d60.cpp` | `fn_1_270D60` | 164 | 98.2 | adds a pair to the known pairs unless present; same instruction sequence, register assignment differs |
| `rel/rel_270d60.cpp` | `fn_1_270EF8` | 792 | 94.0 | sorts this step's pairs and reports added/gone pairs against the last step's; same 64-bit key compare, event stores and calls; the world pointer is in r19 instead of r31 and the schedule differs; both pass a copy of an uninitialised empty-tag byte |
| `rel/rel_270d60.cpp` | `fn_1_271294` | 276 | 96.0 | reports every contact to the listener; same loads, stores and call, the two argument moves are scheduled before the pair loads |
| `rel/rel_270d60.cpp` | `fn_1_2713A8` | 976 | 98.1 | mesh against mesh contact generation; same calls, tests and arithmetic; retail also stores the position delta to the stack (three dead stores, 0x20 more frame) |
| `rel/rel_ed9dc.cpp` | `fn_1_ED9DC` | 688 | 98.8 | HUD text attribute setter (font, text, startColor, endColor, align); same logic, calls and stack layout; retail takes the first string address from the saved base register instead of rebuilding it |
| `rel/rel_f92e0.cpp` | `fn_1_F92E0` | 7892 | 99.4 | HUD tuning table loader; same calls, offsets, rows and constants, 1973 of 1973 instructions; saved registers differ and `add` / `mr r3` are swapped in the vertex and face loops |
| `rel/rel_f5c5c.cpp` | `fn_1_F5C5C` | 268 | 99.5 | track-map widget destructor; same member releases, array destructor and base call; the member address for the null tests lands in a different register |
| `rel/rel_f5c5c.cpp` | `fn_1_F5D68` | 216 | 96.2 | widget attribute setter (four colors, text offset, the rest forwarded to the text element); same calls; retail keeps the string base in a saved register |
| `rel/rel_f5c5c.cpp` | `fn_1_F5E40` | 1348 | 86.4 | widget per-frame update: progress, marker height, fade, bar colors, label and text position; same calls, tests and constants; register allocation and load order differ; retail leaves the marker scale unset when progress > 1 (1.0 under PORT) |
| `rel/rel_f5c5c.cpp` | `fn_1_F6384` | 3376 | 95.9 | builds the marker and bar widgets and attaches them; same calls and handle release order; register allocation differs |
| `cri/cri_801a5d0c.cpp` | `fn_801A5D0C` | 192 | 71.3 | DVD file system setup; same calls and arguments; retail keeps the data base address in a register, ours reloads it |
| `cri/cri_801a60c0.cpp` | `fn_801A60C0` | 100 | 83.0 | mono/downmix decoder dispatch; same arguments on stack and registers; only the global load is scheduled differently |
| `cri/cri_801a60c0.cpp` | `fn_801A6124` | 608 | 78.9 | scrambled ADX stereo decoder; same arithmetic, clamps, key update and history; register assignment and scheduling differ |
| `cri/cri_801a60c0.cpp` | `fn_801A6384` | 752 | 76.0 | scrambled ADX stereo decoder with (L+R)*7/10 downmix; same logic; register assignment and scheduling differ |
| `cri/cri_801a60c0.cpp` | `fn_801A6674` | 340 | 74.4 | scrambled ADX mono decoder; same logic; register assignment and scheduling differ |
| `cri/cri_801a60c0.cpp` | `fn_801A6864` | 172 | 95.3 | ADXF init; same stores and memsets; one load is scheduled earlier |
| `cri/cri_801a6930.cpp` | `fn_801A6970` | 400 | 99.0 | ADXF server; same logic and calls; the handle pointer is set up through a different register |
| `cri/cri_801a6930.cpp` | `fn_801A6B3C` | 708 | 82.5 | ADXF read request with command history; same checks, stores and calls (including the double lock/unlock); register assignment and scheduling differ |
| `rel/rel_100448.cpp` | `fn_1_100448` | 552 | 99.1 | 640x480 render target constructor; same logic and calls; retail keeps the released temporary directly in r30 |
| `rel/rel_1007c0.cpp` | `fn_1_1007C0` | 336 | 74.8 | kart-marker constructor; same stores and calls; retail keeps separate `this` copies from inlined base constructors, different schedule |
| `rel/rel_10096c.cpp` | `fn_1_10096C` | 464 | 98.2 | kart-marker property setter; retail addresses the unit string pool through a saved base register |
| `rel/rel_10096c.cpp` | `fn_1_100B70` | 1224 | 77.7 | kart-marker update; same calls, offsets and virtual slots; register assignment, stack layout and scheduling differ |
| `rel/rel_10096c.cpp` | `fn_1_101038` | 352 | 68.5 | seven-icon element constructor; same stores and calls; float literals instead of the named constants, different schedule |
| `rel/rel_0ee418.cpp` | `fn_1_EE418` | 464 | 96.6 | HudImage constructor: same calls, stores and refcount protocol; retail loads the image pointer for the second cast before storing the two uv vectors (scheduling) |
| `rel/rel_0ee418.cpp` | `fn_1_EE5E8` | 812 | 97.1 | HudTrack constructor (HudImage constructor inlined, then four refcounted members): same calls and stores; one saved-register copy of `this` and the placement of one load differ |
| `rel/rel_0ee418.cpp` | `fn_1_EED88` | 1612 | 99.5 | message handler (texture, size, flip): same calls, strings and uv orderings; the string pool base is materialised one instruction differently for the first strcmp |
| `rel/rel_fc308.cpp` | `fn_1_FC4D8` | 1560 | 94.3 | place indicator update (text change, three bouncing rotation axes): same calls, offsets and arithmetic; retail keeps a few constants and the string table in other registers and a smaller frame. The frame-count conversion double comes from the unit's own .rodata |
| `rel/rel_fcc48.cpp` | `fn_1_FCC48` | 692 | 87.0 | icon column constructor: same calls, vtable slots, stores and loop counts; retail recomputes the widget array address at every use and walks the two 8-entry arrays by byte offset (one saved register less, 16 bytes smaller frame) |
| `ig/igA_800E8840.cpp` | `fn_800E8A64` | 764 | 99.8 | image upload of a texture entry; same instructions and calls, only the callee-saved registers of `self`/pool and the image format are swapped (r28/r27) |
| `ig/igA_800E916C.cpp` | `fn_800E916C` | 28 | 95.4 | texcoord-gen getter; same two loads and two stores, the loads are swapped and the base register differs |
| `rel/rel_16e18c.cpp` | `fn_1_16E18C` | 604 | 99.7 | simulated-link receive: same code; two scratch registers swapped in the inlined ring-buffer peek |
| `rel/rel_16e18c.cpp` | `fn_1_16E3E8` | 616 | 99.5 | simulated-link send: same code; scratch registers in the peek and the r28/r29 pair (now, packet address) swapped |
| `rel/rel_16e18c.cpp` | `fn_1_16E650` | 528 | 99.5 | flush of due packets: same code; same register swaps as fn_1_16E3E8 |
| `rel/rel_16e18c.cpp` | `fn_1_16E860` | 748 | 99.9 | packet queueing: same code; r0/r4 swapped in the address copy |
| `rel/rel_16e18c.cpp` | `fn_1_16EB4C` | 188 | 99.4 | delivery time: same code; r0/r4 swapped in the final sum |
| `rel/rel_16ed98.cpp` | `fn_1_16ED98` | 840 | 89.2 | manager constructor: same allocations, stores and bit copy; register choice in the inlined bit copy, and retail keeps an extra copy of the new connection pointer |
| `auto/tu_014b30.cpp` | `fn_1_14C38` | 1136 | 99.4 | camera parameter table: only difference is the CSV name base loaded via r0 then moved to r30 (retail addi r30 directly) |
| `auto/tu_015280.cpp` | `fn_1_15280` | 644 | 64.9 | camera offset onto matrix (translate Z, rotate Y/Z/X): same calls, channels and constants; retail builds each vector with float stores into a dead and a passed copy, ours copies the struct with word moves |
| `auto/tu_015594.cpp` | `fn_1_15594` | 2772 | 89.8 | chase camera CSV loader: rows, columns and store offsets verified identical; differences are the element loop addressing (retail stfsx with a running offset, ours a pointer add); the audit li/addi lines are alignment noise from it |
| `rel/rel_106540.cpp` | `fn_1_106540` | 1284 | 93.8 | sound entry constructor; retail keeps the string-table base and the constant column 7 in saved registers, mwcc rebuilds them (two fewer instructions; `audit_equiv` flags only the `li` order, same argument values) |
| `rel/rel_106b00.cpp` | `fn_1_106B00` | 364 | 99.6 | play a sound entry; r26/r27 swapped (slot address and source) |
| `rel/rel_106b00.cpp` | `fn_1_106C6C` | 384 | 87.3 | voice parameter update; same calls and clamp, FPR allocation and branch layout of the clamp differ |
| `rel/rel_e8d88.cpp` | `fn_1_E8D88` | 1016 | 96.4 | remove HUD entries by name: same calls and control flow; register choice and order of the type global loads |
| `rel/rel_e9578.cpp` | `fn_1_E9924` | 460 | 95.0 | show a named screen: same calls; register choice and the inlined cast/count block |
| `rel/rel_e9578.cpp` | `fn_1_E9AF0` | 424 | 95.7 | load a named screen: same calls; register choice in the loop |
| `rel/rel_e9578.cpp` | `fn_1_E9C98` | 240 | 95.7 | first item of a named screen: same code; register choice |
| `rel/rel_0ef3d4.cpp` | `fn_1_EF3D4` | 224 | 97.5 | texture message: same compares, lookup into a smart pointer, fn_1_EF64C, release, else fn_1_EED88; block layout and reloads differ |
| `rel/rel_0ef3d4.cpp` | `fn_1_EF5C4` | 136 | 99.7 | same child list rebuild; one instruction operand differs |
| `rel/rel_0ef3d4.cpp` | `fn_1_EF64C` | 324 | 88.8 | same texture assignment, image update, colour refresh and child list rebuild; register allocation differs |
| `rel/rel_0ef3d4.cpp` | `fn_1_EF790` | 384 | 99.8 | same rectangle store and four mirror cases; register or stack slot difference |
| `rel/rel_0ef3d4.cpp` | `fn_1_EF910` | 172 | 99.5 | same size store, image resize and colour refresh; register difference |
| `rel/rel_0efbc4.cpp` | `fn_1_EFE38` | 240 | 97.7 | same release of the looked-up node and reassignment of +0x58; reloads differ |
| `rel/rel_0efbc4.cpp` | `fn_1_EFFB8` | 836 | 90.0 | same recursive node search with identical refcounting; register allocation differs |
| `ig/igA_801079C0.cpp` | `fn_801079CC` | 92 | 96.1 | same packed key time store; register allocation differs |
| `ig/igA_801079C0.cpp` | `fn_80107A28` | 172 | 97.1 | same u16[3] decompression into the static vector; load order differs |
| `ig/igA_801079C0.cpp` | `fn_80107AD4` | 164 | 88.9 | same u16[4] decompression; load and register order differs |
| `ig/igA_801079C0.cpp` | `fn_80107B78` | 132 | 92.1 | same u16[3] decompression; load and register order differs |
| `ig/igA_801079C0.cpp` | `fn_80107BFC` | 88 | 88.0 | same signed 64-bit key time unpack; instruction order differs |
| `ig/igA_801079C0.cpp` | `fn_80107C54` | 716 | 96.0 | same wrap-mode handling and key lookup; register allocation differs |
| `ig/igA_80108138.cpp` | `fn_80108138` | 564 | 98.6 | same cursor search and fraction terms; register allocation differs |
| `ig/igA_80108138.cpp` | `fn_8010836C` | 208 | 98.1 | same rotation blend dispatch; stack slot layout differs |
| `rel/rel_171094.cpp` | `fn_1_171094` | 1516 | 42.3 | same window resend bit writes; shared copy loop instead of inlined copies (audit li/lbz notes are loop counters and fast path) |
| `rel/rel_171094.cpp` | `fn_1_171680` | 108 | 96.0 | same window advance; block order differs |
| `rel/rel_171094.cpp` | `fn_1_1716EC` | 128 | 38.1 | same list search by u16 id; code generation differs |
| `rel/rel_171094.cpp` | `fn_1_17176C` | 252 | 40.7 | same minimum squared distance over list; code generation differs |
| `rel/rel_171094.cpp` | `fn_1_1719B0` | 640 | 60.3 | same clock-sync handling; shared copy loop instead of inlined read (audit stb/li notes are stack buffer and counters) |
| `rel/rel_171094.cpp` | `fn_1_171C30` | 824 | 47.1 | same message build; shared copy loop instead of inlined writes (audit li/lbz notes are counters and fast path) |
| `rel/rel_225fcc.cpp` | `fn_1_225FCC` | 176 | 72.6 | vtable calls via function pointers load through another register; register allocation |
| `rel/rel_225fcc.cpp` | `fn_1_22607C` | 280 | 80.2 | stack-held references and register allocation differ; retail unreachable release tail not reproduced |
| `rel/rel_2262a8.cpp` | `fn_1_226360` | 544 | 59.9 | vertex format bitfield stores folded to one constant; stack-held geometry reference; register allocation |
| `rel/rel_2262a8.cpp` | `fn_1_226580` | 148 | 76.6 | item reference kept in a register instead of the stack |
| `rel/rel_226634.cpp` | `fn_1_226634` | 1568 | 82.6 | float register allocation and scheduling; stack slots of the attribute pointers |
| `rel/rel_226c58.cpp` | `fn_1_X00226C8C` | 480 | 74.4 | references held on the stack in retail; register allocation |
| `rel/rel_1373f8.cpp` | `fn_1_1373F8` | 684 | 94.0 | register allocation and loop-invariant hoisting order in the block walk |
| `rel/rel_1373f8.cpp` | `fn_1_1376A4` | 676 | 93.9 | register allocation and scheduling in the block walk |
| `rel/rel_1373f8.cpp` | `fn_1_137948` | 960 | 93.4 | register allocation and scheduling in the grow/shrink paths |
| `rel/rel_1373f8.cpp` | `fn_1_137D08` | 532 | 89.1 | register allocation; retail keeps the block end in a separate register before the header test |
| `rel/rel_137fb8.cpp` | `fn_1_137FB8` | 168 | 95.0 | retail keeps a trailing copy of the block pointer in the empty walk |
| `rel/rel_138148.cpp` | `fn_1_138148` | 196 | 97.8 | retail has an extra register copy of the allocation result before its null test |
| `rel/rel_1eb888.cpp` | `fn_1_1EB888` | 328 | 98.6 | retail keeps the array header pointer (data-8) in its own register on release; mwcc addresses it from the data pointer |
| `rel/rel_1ebfb8.cpp` | `fn_1_1EC128` | 244 | 98.1 | retail keeps the array header pointer (data-8) in its own register on release; mwcc addresses it from the data pointer |
| `rel/rel_21d354.cpp` | `fn_1_21D354` | 592 | 97.8 | the meta object global is loaded directly into the saved register; retail forms its address with addi and copies the value with mr (same behaviour) |
| `rel/rel_21db90.cpp` | `fn_1_21DB90` | 140 | 57.0 | the meta object global is loaded directly into the saved register; retail forms its address with addi and copies the value with mr (same behaviour) |
| `rel/rel_21e188.cpp` | `fn_1_21E188` | 144 | 58.2 | the meta object global is loaded directly into the saved register; retail forms its address with addi and copies the value with mr (same behaviour) |
| `rel/rel_219474.cpp` | `fn_1_219474` | 540 | 100.0 | one relocation/load form differs in the float initialisation (99.97%) |
| `rel/rel_218fcc.cpp` | `fn_1_218FCC` | 288 | 94.0 | retail keeps the string table base in a saved register; the extern array is rematerialized |
| `rel/rel_2191b4.cpp` | `vvSortableChildList_getMetaObject` | 340 | 86.9 | meta-registry guard base is rematerialized; retail keeps it in one register |
| `rel/rel_2196b8.cpp` | `vvSortableChild_getMetaObject` | 340 | 86.9 | meta-registry guard base is rematerialized; retail keeps it in one register |
| `rel/rel_219860.cpp` | `fn_1_219860` | 232 | 92.6 | retail keeps the string table base in a saved register; the extern array is rematerialized |
| `rel/rel_219b64.cpp` | `fn_1_219B64` | 340 | 90.1 | meta-registry guard base is rematerialized; retail keeps it in one register |
| `rel/rel_219d0c.cpp` | `fn_1_219D0C` | 132 | 45.9 | retail keeps the string table base in a saved register; the extern array is rematerialized |
| `rel/rel_219f20.cpp` | `vvMultiTextureBindAttr_getMetaObject` | 340 | 86.9 | meta-registry guard base is rematerialized; retail keeps it in one register |
| `rel/rel_21a0c8.cpp` | `fn_1_21A0C8` | 192 | 91.0 | retail keeps the string table base in a saved register; the extern array is rematerialized |
| `rel/rel_1fb714.cpp` | `fn_1_1FB714` | 448 | 96.1 | load order of the two size floats and handle temporary kept in a register differently |
| `rel/rel_1fb714.cpp` | `fn_1_1FB8D4` | 224 | 95.5 | stack slot of the search key and list pointer register allocation |
| `rel/rel_1fbb3c.cpp` | `fn_1_1FBC04` | 772 | 99.5 | one extra null check branch from the explicit destructor call |
| `rel/rel_1fc0e0.cpp` | `fn_1_1FC0E0` | 1340 | 98.6 | meta pointer load and field byte stores scheduled differently |
| `rel/rel_221cb0.cpp` | `fn_1_221CB0` | 544 | 95.9 | register choice: zero kept in a saved register, meta pointer loaded without the address add |
| `rel/rel_2222d0.cpp` | `fn_1_2222D0` | 372 | 96.2 | register choice and load order in the list search and meta pointer load |
| `rel/rel_2228ac.cpp` | `fn_1_2228AC` | 380 | 98.6 | meta pointer loaded without the separate address add |
| `rel/rel_22bca8.cpp` | `fn_1_X0022BCA8` | 264 | 94.8 | list search loop register allocation differs (same calls) |
| `rel/rel_22bca8.cpp` | `fn_1_22BDB0` | 528 | 99.1 | array handle release codegen differs (same refcount logic) |
| `rel/rel_22c24c.cpp` | `fn_1_22C24C` | 528 | 99.1 | array handle release codegen differs (same refcount logic) |
| `rel/rel_22c65c.cpp` | `fn_1_22C65C` | 352 | 98.7 | array handle release codegen differs (same refcount logic) |
| `rel/rel_22c98c.cpp` | `fn_1_22CAAC` | 404 | 98.8 | array handle release codegen differs (same refcount logic) |
| `rel/rel_1e39e8.cpp` | `fn_1_1E3A9C` | 100 | 80.4 | index register and struct copy load/store order differ |
| `rel/rel_1e39e8.cpp` | `fn_1_1E3BBC` | 144 | 92.4 | register allocation and missing zero-extension in the table index |
| `rel/rel_1e39e8.cpp` | `fn_1_1E3C4C` | 356 | 90.7 | register allocation and missing zero-extension in the table index |
| `rel/rel_1ecb94.cpp` | `fn_1_1ECBDC` | 276 | 95.1 | retail keeps the incoming self in r30 and a second copy in r31 for the base-class part of the constructor; same stores and calls |
| `rel/rel_1eced0.cpp` | `fn_1_1ECFF0` | 480 | 99.0 | retail keeps the array header pointer (data-8) in its own register on release; mwcc addresses it from the data pointer |
| `rel/rel_1ed3ac.cpp` | `fn_1_1ED3AC` | 444 | 99.1 | saved register assignment and load order of the pool, string base and meta object differ (same behaviour) |
| `rel/rel_1ed3ac.cpp` | `fn_1_1ED568` | 388 | 98.8 | retail keeps the array header pointer (data-8) in its own register on release; mwcc addresses it from the data pointer |
| `rel/rel_1e732c.cpp` | `fn_1_1E732C` | 344 | 93.1 | same calls and stores; flags word and loop induction variables are scheduled differently |
| `rel/rel_1e732c.cpp` | `fn_1_1E7568` | 604 | 83.4 | same calls and stores; inline bit-set and stack-top temporaries allocated differently |
| `rel/rel_1e732c.cpp` | `fn_1_1E77C4` | 548 | 88.0 | same calls, order and field updates; register allocation differs |
| `rel/rel_1e732c.cpp` | `fn_1_1E7A2C` | 208 | 96.0 | same branches and stores; address materialisation differs |
| `rel/rel_1e732c.cpp` | `fn_1_1E7AFC` | 476 | 82.2 | same calls and float expressions; int-to-float conversion scheduling differs |
| `rel/rel_1ea714.cpp` | `fn_1_1EA714` | 244 | 98.1 | array header release computes the header pointer differently (register/CSE) |
| `rel/rel_1ea9d0.cpp` | `fn_1_1EA9D0` | 160 | 94.1 | register allocation and reloads of the string table address |
| `rel/rel_1ea9d0.cpp` | `fn_1_1EAA70` | 224 | 71.0 | vtable store order and saved registers in the inlined constructor |
| `rel/rel_1ea9d0.cpp` | `fn_1_1EAB50` | 540 | 96.3 | member release register allocation; explicit destructor call |
| `rel/rel_1eb030.cpp` | `fn_1_1EB030` | 964 | 99.0 | register allocation and scheduling in the field setup |
| `rel/rel_1eb030.cpp` | `fn_1_1EB3F4` | 352 | 97.2 | vtable store ordered after the member initialisation |
| `rel/rel_1eb724.cpp` | `fn_1_1EB724` | 292 | 96.8 | register allocation and scheduling in the field setup |
| `ig/ig_8001b060.cpp` | `fn_8001B060` | 200 | 88.4 | register allocation and instruction order in the pool index decode |
| `ig/ig_8001b2f8.cpp` | `fn_8001B2F8` | 360 | 96.2 | register allocation and string address setup order |
| `ig/ig_8001b618.cpp` | `fn_8001B618` | 3052 | 81.3 | register allocation and block layout; audit constant and li differences are aligner pairing, same values (0xAAAAAAAF/0xBBBBBBBF sentinels, 12/4 header size) |
| `rel/rel_1e24e8.cpp` | `fn_1_1E26A8` | 264 | 98.1 | mwcc copies the new object pointer into a second register before the constructor stores; same stores, calls and result |
| `rel/rel_1f689c.cpp` | `fn_1_1F689C` | 1200 | 89.6 | same logic; mwcc register allocation and float load ordering differ |
| `rel/rel_1f71e8.cpp` | `fn_1_1F72B8` | 628 | 99.4 | destructor written as explicit ~Group2() in an extern C function; near-identical code |
| `rel/rel_1f7704.cpp` | `fn_1_1F7704` | 576 | 90.4 | same field setup; address materialisation and register choice differ |
| `rel/rel_20e6e8.cpp` | `fn_1_20E760` | 364 | 91.9 | u64 timestamp kept as two u32 words; vtable call and load order differ |
| `rel/rel_20e6e8.cpp` | `fn_1_20E8CC` | 176 | 88.8 | clamp constants reloaded in branches by retail |
| `rel/rel_20e6e8.cpp` | `fn_1_20EACC` | 96 | 95.4 | register allocation and scheduling |
| `rel/rel_20ee20.cpp` | `fn_1_20EE20` | 324 | 98.6 | register choice in the inlined array handle destructor |
| `rel/rel_20f134.cpp` | `fn_1_20F134` | 328 | 98.6 | meta pointer load order (addi+lwz vs lwz with offset) |
| `rel/rel_20f50c.cpp` | `fn_1_20F50C` | 260 | 98.2 | meta pointer load order (addi+lwz vs lwz with offset) |
| `rel/rel_102288.cpp` | `fn_1_102288` | 680 | 94.6 | same stores, calls and refcount handling; scheduling and register allocation differ |
| `rel/rel_10274c.cpp` | `fn_1_10274C` | 412 | 96.7 | listener position copy load order differs |
| `rel/rel_10274c.cpp` | `fn_1_1028E8` | 316 | 69.3 | string table base is rematerialised per call instead of kept in a saved register |
| `rel/rel_10274c.cpp` | `fn_1_102B0C` | 664 | 86.4 | string table base rematerialised and register allocation differs |
| `rel/rel_10274c.cpp` | `fn_1_102F00` | 88 | 95.2 | argument register move order differs |
| `rel/rel_103174.cpp` | `fn_1_1031B8` | 280 | 78.7 | handle built with portable shifts instead of retail stack halfword pair |
| `rel/rel_103348.cpp` | `fn_1_103348` | 56 | 76.7 | handle split with portable shifts instead of retail stack halfword loads |
| `rel/rel_1e41f4.cpp` | `fn_1_1E4454` | 152 | 97.1 | font-tag early return compiles to one beq where retail has bne over an unconditional branch |
| `rel/rel_1e41f4.cpp` | `fn_1_1E459C` | 576 | 99.6 | register allocation and one reversed compare operand order |
| `rel/rel_2f10cc.cpp` | `fn_1_2F10FC` | 84 | 72.7 | same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f10cc.cpp` | `fn_1_2F1188` | 420 | 99.4 | inlined 3x3 inverse; same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f10cc.cpp` | `fn_1_2F132C` | 348 | 96.7 | inlined 3x3 inverse; same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f10cc.cpp` | `fn_1_2F15F8` | 192 | 73.2 | quaternion to matrix; same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f10cc.cpp` | `fn_1_2F16B8` | 160 | 76.0 | static init; retail loads all constants before the pooled bss stores |
| `rel/rel_2f1758.cpp` | `fn_1_2F179C` | 232 | 99.9 | operand order in the in-place swaps |
| `rel/rel_2f1758.cpp` | `fn_1_2F1884` | 136 | 95.0 | same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f1758.cpp` | `fn_1_2F190C` | 472 | 93.4 | unrolled tensor rotation; same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f1758.cpp` | `fn_1_2F1AE4` | 608 | 78.6 | unrolled A*b*A^T product; same float ops; mwcc register allocation/scheduling differs |
| `rel/rel_2f1758.cpp` | `fn_1_2F1D44` | 104 | 88.3 | retail stores an unset register (f6) into d[3]; zero is stored instead |
| `rel/rel_2f1758.cpp` | `fn_1_2F1DAC` | 128 | 66.8 | retail stores an unset register (f8) into d[3]; zero is stored instead |
| `rel/rel_2f1758.cpp` | `fn_1_2F1E2C` | 100 | 91.6 | same float ops; mwcc register allocation/scheduling differs |
| `ig/ig_800e141c.cpp` | `fn_800E141C` | 168 | 99.5 | vtable call through a function-pointer table: register choice differs |
| `ig/ig_800e14d4.cpp` | `fn_800E1580` | 268 | 95.6 | vtable call through a function-pointer table and register choice differ |
| `ig/ig_800e14d4.cpp` | `fn_800E168C` | 308 | 95.4 | vtable call through a function-pointer table and register choice differ |
| `ig/ig_800e14d4.cpp` | `fn_800E1800` | 300 | 97.4 | vtable call through a function-pointer table and register choice differ |
| `ig/ig_800e14d4.cpp` | `fn_800E192C` | 232 | 96.1 | vtable call through a function-pointer table and register choice differ |
| `ig/ig_800e14d4.cpp` | `fn_800E1A14` | 400 | 95.3 | register allocation and list-append code shape differ |
| `ig/ig_800e14d4.cpp` | `fn_800E1BA4` | 24 | 45.7 | same load, mwcc forms add+lbz instead of addi+lbzx |
| `ig/ig_800e14d4.cpp` | `fn_800E1BBC` | 24 | 32.2 | same load, mwcc forms add+lwz instead of addi+lwzx |
| `ig/ig_800e14d4.cpp` | `fn_800E1CA0` | 204 | 99.4 | vtable call through a function-pointer table and register choice differ |
| `ig/ig_800e14d4.cpp` | `fn_800E1D6C` | 132 | 99.5 | vtable call through a function-pointer table and register choice differ |
| `rel/rel_1e5148.cpp` | `fn_1_1E5148` | 284 | 93.3 | register allocation and instruction order in the line loop |
| `rel/rel_1e52ac.cpp` | `fn_1_1E52AC` | 400 | 84.5 | register allocation and order of the half-texel conversions and loop |
| `rel/rel_1e547c.cpp` | `fn_1_1E547C` | 284 | 98.2 | register allocation |
| `rel/rel_1e57cc.cpp` | `fn_1_1E57CC` | 976 | 98.7 | register allocation and instruction scheduling |
| `rel/rel_1e5be8.cpp` | `fn_1_1E5BE8` | 336 | 95.4 | array construction and member zeroing are written out by hand, different scheduling |
| `rel/rel_1e6394.cpp` | `fn_1_1E6394` | 1496 | 99.1 | retail keeps the address of the string block lbl_1_data_29C18 in a saved register; mwcc 2.7 rematerializes it at each use; same calls and arguments (2 extra instructions) |
| `rel/rel_1e6bc4.cpp` | `fn_1_1E6BC4` | 180 | 66.1 | retail keeps the address of the string block lbl_1_data_29C18 in a saved register; mwcc 2.7 rematerializes it at each use; same calls and arguments |
| `rel/rel_1e6bc4.cpp` | `fn_1_1E6D40` | 532 | 99.2 | inline destructor chain of vvMotionBlurGeometry: same releases and vtable stores, minor instruction differences |
| `rel/rel_1e712c.cpp` | `fn_1_1E712C` | 252 | 94.9 | retail keeps the address of the string block lbl_1_data_29C18 in a saved register; mwcc 2.7 rematerializes it at each use; same calls and arguments |
| `rel/rel_8f994.cpp` | `fn_1_8F994` | 552 | 76.3 | vector temporaries along the body axis are laid out and scheduled differently |
| `rel/rel_8f994.cpp` | `fn_1_8FBBC` | 560 | 83.3 | register allocation and load order around the clamped rate and push vector |
| `rel/rel_8f994.cpp` | `fn_1_900E4` | 644 | 94.3 | stack layout of the target/position vector temporaries |
| `rel/rel_8f994.cpp` | `fn_1_90590` | 388 | 96.9 | FP register allocation in the steering blend |
| `rel/rel_1f7e54.cpp` | `fn_1_1F7E54` | 168 | 94.9 | scheduling and register choice around the meta pointer load |
| `rel/rel_1f82f4.cpp` | `fn_1_1F82F4` | 288 | 97.0 | scheduling and register choice around the meta pointer load |
| `rel/rel_1f8484.cpp` | `fn_1_1F8484` | 1756 | 87.6 | byte-swap loop order of counter increments and address folding differ; audit offsets are those |
| `rel/rel_1f8484.cpp` | `fn_1_1F8B60` | 236 | 98.2 | array entry pointer reloaded once less from the stack |
| `rel/rel_1ddcdc.cpp` | `fn_1_1DDCDC` | 576 | 87.8 | saved-register assignment of the two parameters and the empty-list test differ |
| `rel/rel_1ddcdc.cpp` | `fn_1_1DDF1C` | 328 | 90.6 | register allocation and store order in the two descriptor setups differ |
| `rel/rel_1ddcdc.cpp` | `fn_1_1DE064` | 596 | 87.7 | float register allocation and scheduling of the quad corners differ |
| `rel/rel_1ddcdc.cpp` | `fn_1_1DE2B8` | 308 | 98.4 | self and fx get each others saved register |
| `rel/rel_1de550.cpp` | `fn_1_1DE550` | 140 | 73.8 | address materialisation and load scheduling differ; same stores and registration call |
| `rel/rel_1de670.cpp` | `fn_1_1DE670` | 544 | 99.1 | array header release at +8 addresses the header off the data pointer instead of a separate register |
| `rel/rel_1d9614.cpp` | `fn_1_1D9614` | 260 | 92.6 | load order of the list-window fields |
| `rel/rel_1d8728.cpp` | `fn_1_1D8728` | 776 | 91.9 | register allocation and layout of the inlined handle copies |
| `rel/rel_1d8a74.cpp` | `fn_1_1D8A74` | 2568 | 80.7 | register allocation, 4-byte stack layout shift and inlining; audit flags only stack offsets reached through r5/r12; Vec4 w is uninitialised as in retail |
| `rel/rel_22eac0.cpp` | `fn_1_22EAC0` | 1304 | 94.6 | handle stack slots and register allocation differ; same calls, virtual slots and release order |
| `rel/rel_22eac0.cpp` | `fn_1_22EFD8` | 376 | 90.4 | register allocation and inline handle assignment differ; same calls and refcounting |
| `rel/rel_22eac0.cpp` | `fn_1_22F150` | 616 | 78.1 | constant addressing, clamp register use and scheduling differ (audit lfd note is the int-to-float constant loaded via a reloc); same vertex data |
| `rel/rel_22eac0.cpp` | `fn_1_22F3B8` | 420 | 84.6 | handle copy codegen differs; same type check, ratio and result |
| `rel/rel_20ac40.cpp` | `fn_1_20AC40` | 292 | 95.3 | the inline constructor keeps a second copy of this in r30 for the array constructions; same stores and calls |
| `rel/rel_20ae10.cpp` | `fn_1_20AF04` | 548 | 99.1 | the counted-array release at +8 loads the data pointer and uses negative offsets instead of forming the header pointer first |
| `rel/rel_23006c.cpp` | `fn_1_23006C` | 2028 | 99.3 | store order around the two flag bytes written to the fn_8008CFA0 node differs (scheduling) |
| `rel/rel_230868.cpp` | `fn_1_230868` | 456 | 99.2 | float register allocation in the inlined normalise (f2 vs f4) |
| `rel/rel_230be4.cpp` | `fn_1_230BE4` | 924 | 98.1 | callee-saved register allocation in the item hand-over loop and the order of two float loads |
| `rel/rel_1bb04c.cpp` | `fn_1_1BB04C` | 232 | 85.9 | inlined virtual destructor chain written by hand with the vtable stores; retail reuses one compare result |
| `rel/rel_1bb218.cpp` | `fn_1_1BB218` | 364 | 90.8 | inlined container constructors written as explicit vtable stores; register use differs |
| `rel/rel_1bb218.cpp` | `fn_1_1BB3CC` | 200 | 62.8 | retail inlines a find functor that keeps index and result on the stack; plain loop here |
| `rel/rel_1ba674.cpp` | `fn_1_1BA674` | 1188 | 66.4 | inlined find functor and tag expansion keep state on the stack; uninitialised value read replaced by an empty string |
| `rel/rel_1ba674.cpp` | `fn_1_1BAB18` | 132 | 86.7 | store order of the writer struct initialisation |
| `rel/rel_1ba674.cpp` | `fn_1_1BAB9C` | 464 | 88.2 | register and address reuse across the eight inlined stream reads |
| `rel/rel_1ba674.cpp` | `fn_1_1BAD6C` | 408 | 81.9 | retail addresses the globals from one bss base and inlines the array constructor |
| `rel/rel_1ba674.cpp` | `fn_1_1BAF04` | 272 | 74.2 | inlined find functor keeps its captures on the stack; plain loop here |
| `rel/rel_1e85a8.cpp` | `fn_1_1E85A8` | 116 | 86.0 | global-defaults address is materialised and registers assigned differently |
| `rel/rel_1e8648.cpp` | `fn_1_1E8648` | 780 | 62.2 | loop strength reduction and address folding differ; the audit flags are addressing forms of the same stores, checked by hand |
| `rel/rel_1e8648.cpp` | `fn_1_1E8954` | 372 | 88.1 | vertex format word built as a constant instead of bitfield writes |
| `rel/rel_1e8648.cpp` | `fn_1_1E8AC8` | 144 | 64.9 | bss base address is not kept in one saved register; the flagged addi is that base form |
| `rel/rel_1e8fec.cpp` | `fn_1_1E90B8` | 384 | 98.5 | register allocation and indexed load form |
| `rel/rel_1e8fec.cpp` | `fn_1_1E92BC` | 64 | 92.2 | current-buffer load uses add plus lwz instead of addi plus lwzx |
| `rel/rel_1e8fec.cpp` | `fn_1_1E92FC` | 64 | 92.2 | current-buffer load uses add plus lwz instead of addi plus lwzx |
| `rel/rel_1e8fec.cpp` | `fn_1_1E933C` | 252 | 97.7 | indexed load form and register allocation |
| `rel/rel_1e8fec.cpp` | `fn_1_1E9454` | 148 | 96.6 | current-buffer load uses add plus lwz instead of addi plus lwzx |
| `rel/rel_1dc894.cpp` | `fn_1_1DC894` | 476 | 89.8 | address computation scheduling in the inlined constructor chain |
| `rel/rel_1dcc48.cpp` | `fn_1_1DCC48` | 516 | 98.3 | registry pointer and string base load scheduling |
| `rel/rel_1dd184.cpp` | `fn_1_1DD184` | 748 | 99.9 | register allocation / operand order only |
| `rel/rel_1dd184.cpp` | `fn_1_1DD470` | 416 | 99.8 | two locals swap saved registers |
| `rel/rel_1f280c.cpp` | `fn_1_1F280C` | 116 | 79.3 | prologue scheduling only: retail loads the flag byte after the register saves |
| `rel/rel_22d0c4.cpp` | `fn_1_22D1BC` | 300 | 99.5 | register swap (r28/r30) for list and count in the second inlined removeAll loop |
| `rel/rel_21f6ec.cpp` | `fn_1_21F6EC` | 684 | 69.8 | same calls and writes; retail also fills a stack block from self+0x38..0x4B that nothing reads (omitted); loop and register allocation differ |
| `rel/rel_21fa28.cpp` | `fn_1_21FA28` | 2292 | 95.7 | same calls, slot calls and refcounting in the same order; the inlined reference release and temporary stack slots differ |
| `rel/rel_220368.cpp` | `fn_1_220368` | 956 | 77.4 | same lookup, creation and drain calls; register and stack slot allocation and the reference temporaries differ |
| `rel/rel_1d634c.cpp` | `fn_1_1D634C` | 444 | 98.2 | register allocation and loop address operand order only |
| `rel/rel_1daae0.cpp` | `fn_1_1DAAE0` | 296 | 43.5 | register allocation; retail also has an unreachable store (null handle refcount bump) after each handle clear, omitted |
| `rel/rel_1dac78.cpp` | `fn_1_1DAD34` | 376 | 98.9 | destructor written as a free function; register allocation differs |
| `rel/rel_1db08c.cpp` | `fn_1_1DB08C` | 188 | 67.6 | retail keeps the string base in a third saved register (savegpr_29 frame); same calls and arguments |
| `rel/rel_1db248.cpp` | `fn_1_1DB248` | 64 | 99.4 | register/scheduling difference |
| `rel/rel_1db248.cpp` | `fn_1_1DB288` | 48 | 98.3 | floats written through the extern .bss base instead of file statics |
| `rel/rel_1db2b8.cpp` | `fn_1_1DB2B8` | 232 | 90.8 | register allocation and reload order |
| `rel/rel_1db2b8.cpp` | `fn_1_1DB3A0` | 288 | 79.2 | register allocation (retail uses savegpr_24 frame) and evaluation order of the 64-bit time |
| `rel/rel_1db530.cpp` | `fn_1_1DB530` | 476 | 99.5 | register assignment of the two list-head addresses and the vtable address |
| `rel/rel_1db8ec.cpp` | `fn_1_X001DB8EC` | 168 | 77.7 | retail keeps the string base in a third saved register (savegpr_29 frame); same calls and arguments |
| `rel/rel_1dba08.cpp` | `fn_1_1DBA08` | 496 | 95.5 | constant load order and register allocation in the description fill |
| `rel/rel_1deee4.cpp` | `__dt__8Cls29024Fv` | 532 | 99.1 | array release in the inlined SceneBase destructor loads the header pointer in another form (one instruction shorter); same count decrement and free |
| `rel/rel_1d73fc.cpp` | `fn_1_1D73FC` | 436 | 92.7 | same calls, loop and lazy +0x3C handle as retail; differs in register allocation and prologue saved-register count; the fourth vector float is retail's uninitialised f31 |
| `rel/rel_2531e4.cpp` | `fn_1_2531E4` | 132 | 85.6 | loop register/scheduling differences only |
| `rel/rel_2531e4.cpp` | `fn_1_253268` | 132 | 85.9 | loop register/scheduling differences only |
| `rel/rel_2531e4.cpp` | `fn_1_2532EC` | 1844 | 90.1 | frame and register allocation; rodata string addresses hoisted differently |
| `rel/rel_2531e4.cpp` | `fn_1_253A20` | 176 | 90.9 | register allocation around the statics base |
| `rel/rel_2531e4.cpp` | `fn_1_253AD0` | 484 | 76.7 | member destructors written flat, retail has nested inline null checks |
| `rel/rel_2531e4.cpp` | `fn_1_253D54` | 652 | 70.0 | retail unrolls the first copy loop by 8 (audit offsets 0x8..0x4c are that unroll); same elements copied |
| `rel/rel_2530dc.cpp` | `fn_1_2530DC` | 132 | 85.6 | loop register/scheduling differences only |
| `rel/rel_1f8c4c.cpp` | `fn_1_1F8C4C` | 876 | 99.4 | register allocation only (callee-saved assignment of the temporary references and loop variables), plus a weak out-of-line Ref destructor |
| `rel/rel_20b150.cpp` | `vvGCEnvMapShader_getMetaObject` | 348 | 94.8 | meta registration through fn_80057240 with the same arguments and calls; retail copies the returned handle through an extra temporary (different refcount copy sequence) |
| `rel/rel_20b2bc.cpp` | `fn_1_X0020B2BC` | 352 | 98.7 | meta field registration with the same calls, constants and stores; retail passes the meta pointer through r3 before saving it (load order differs) |
| `rel/rel_20b544.cpp` | `fn_1_20B544` | 332 | 94.2 | meta registration through fn_80057240 with the same arguments and calls; retail copies the returned handle through an extra temporary (different refcount copy sequence) |
| `rel/rel_20b6e4.cpp` | `fn_1_X0020B6E4` | 140 | 96.7 | meta field registration with the same calls and constants; retail passes the meta pointer through r3 before saving it (load order differs) |
| `rel/rel_20b6e4.cpp` | `fn_1_20B7CC` | 548 | 92.6 | same constructor chain, default-word read and inlined destructor; register and vtable-store codegen of the class hierarchy differs |
| `rel/rel_20ba24.cpp` | `vvEnvTextureContainer_getMetaObject` | 340 | 89.3 | meta registration through fn_80057240 with the same arguments and calls; retail copies the returned handle through an extra temporary (different refcount copy sequence) |
| `rel/rel_20bbdc.cpp` | `fn_1_X0020BBDC` | 240 | 98.1 | meta field registration with the same calls, constants and stores; retail passes the meta pointer through r3 before saving it (load order differs) |
| `rel/rel_20bdd4.cpp` | `fn_1_20BDD4` | 1064 | 82.2 | same push of the four attributes, render call and retire/pop sequence through the same stacks; register allocation and stack slots of the inlined helpers differ |
| `rel/rel_20bdd4.cpp` | `fn_1_20C1FC` | 328 | 85.9 | same release, create and virtual calls on the three static handles; address computation and register allocation differ |
| `rel/rel_1f58e8.cpp` | `fn_1_1F59F8` | 80 | 99.0 | virtual calls through casted slot pointers, register use differs |
| `rel/rel_1f58e8.cpp` | `fn_1_1F5A48` | 384 | 90.0 | virtual calls through casted slot pointers; register and schedule differences |
| `rel/rel_1f58e8.cpp` | `fn_1_1F5BC8` | 392 | 90.0 | virtual calls through casted slot pointers; register and schedule differences |
| `rel/rel_1f58e8.cpp` | `fn_1_1F5D50` | 536 | 95.8 | virtual calls through casted slot pointers; register and schedule differences |
| `rel/rel_1f58e8.cpp` | `fn_1_1F5F68` | 304 | 87.6 | handle construction and release codegen differs |
| `rel/rel_1f58e8.cpp` | `fn_1_1F6098` | 1344 | 93.1 | handle codegen and virtual calls through casted slot pointers |
| `rel/rel_1f58e8.cpp` | `fn_1_1F65D8` | 708 | 90.9 | handle codegen and virtual calls through casted slot pointers |
| `rel/rel_218310.cpp` | `fn_1_2184B0` | 340 | 94.4 | register colouring: retail keeps the byte count in r30 and the write pointer in r29 (ours swapped); the align-up sum is reassociated (align + out - 1 against out + (align - 1)), same value |
| `rel/rel_21cc24.cpp` | `fn_1_21CC24` | 804 | 96.8 | scheduling of constant stores and the meta pointer load differs |
| `rel/rel_21c4e4.cpp` | `fn_1_21C4E4` | 268 | 92.2 | scheduling of constant stores and the meta pointer load differs |
| `rel/rel_21bb64.cpp` | `fn_1_21BB64` | 608 | 99.4 | float register allocation in the vector add; own sqrtf constant pool |
| `rel/rel_941f4.cpp` | `fn_1_94584` | 368 | 78.7 | stack temporaries of the position copy and load order differ |
| `rel/rel_941f4.cpp` | `fn_1_948CC` | 328 | 94.3 | float register allocation |
| `rel/rel_941f4.cpp` | `fn_1_94B3C` | 212 | 100.0 | stack frame 0x10 smaller than retail |
| `rel/rel_1011f4.cpp` | `fn_1_1011F4` | 524 | 98.4 | string pool base is rematerialised for the first two compares instead of held in a register |
| `rel/rel_1011f4.cpp` | `fn_1_101400` | 1228 | 69.7 | vector temporaries of the retail inline vector class are folded (fewer stack copies) and register allocation differs |
| `rel/rel_2148b4.cpp` | `fn_1_21491C` | 200 | 97.7 | mwcc keeps the capacity (+0x0C) in a register across the search loop, retail reloads it before the append |
| `rel/rel_214d54.cpp` | `fn_1_214DD0` | 544 | 38.8 | plain recursion; retail expands four levels inline and calls the list and name accessors out of line from the third level on, mwcc expands five here |
| `rel/rel_215128.cpp` | `fn_1_215128` | 392 | 99.4 | register allocation only: r29-r31 (self, stream list, command name) are rotated |
| `rel/rel_21569c.cpp` | `fn_1_21569C` | 76 | 88.2 | scheduling only: retail loads the ARAM size before the base is stored |
| `rel/rel_21569c.cpp` | `fn_1_2156E8` | 356 | 99.9 | register allocation only: the pool is in r27 instead of r28 |
| `rel/rel_50884.cpp` | `fn_1_508D4` | 160 | 94.6 | same flag, speed and kind tests; bool materialisation differs |
| `rel/rel_50884.cpp` | `fn_1_509D0` | 232 | 93.9 | same calls and tests; bool materialisation differs |
| `rel/rel_50884.cpp` | `fn_1_50AB8` | 232 | 61.4 | same scaled vector stored to the widget; retail stack copies of the vector not reproduced |
| `rel/rel_50884.cpp` | `fn_1_50BA0` | 44 | 84.5 | same byte selection; register use differs |
| `rel/rel_50884.cpp` | `fn_1_50C50` | 316 | 96.8 | same list scan; fn_1_4E498 argument loads scheduled differently (audit li 0x10/0xff is order only) |
| `rel/rel_50884.cpp` | `fn_1_50E00` | 1112 | 74.1 | same slide state machine, tunables and calls; vector temporaries laid out differently |
| `rel/rel_50884.cpp` | `fn_1_51298` | 112 | 99.9 | same code; constant relocation only |
| `rel/rel_50884.cpp` | `fn_1_51318` | 84 | 100.0 | same clamp; constant relocation only |
| `rel/rel_50884.cpp` | `fn_1_5136C` | 76 | 60.5 | same clamped ratio; float register colouring differs |
| `rel/rel_50884.cpp` | `fn_1_5140C` | 164 | 93.7 | same three tests; bool materialisation differs |
| `rel/rel_202dd0.cpp` | `fn_1_202DD0` | 224 | 96.9 | same calls and arguments; instruction order/register choice differs around the float conversion |
| `rel/rel_203204.cpp` | `fn_1_203204` | 448 | 99.0 | same stores and releases; list-head store order and array-header release addressing differ |
| `rel/rel_20359c.cpp` | `fn_1_20359C` | 736 | 92.6 | same field writes and calls; register choice differs |
| `rel/rel_2038bc.cpp` | `fn_1_2038BC` | 1272 | 99.2 | same calls; register choice differs |
| `rel/rel_2038bc.cpp` | `fn_1_203DB4` | 116 | 87.4 | same stores per particle; loop register choice differs |
| `rel/rel_2038bc.cpp` | `fn_1_203E28` | 3980 | 92.3 | same byte swaps and calls; induction-variable updates in the swap loops are scheduled differently |
| `rel/rel_1f49c4.cpp` | `fn_1_1F49C4` | 480 | 96.6 | register allocation and scheduling in the 31-word particle copy loop; same calls and stores |
| `rel/rel_1f4bec.cpp` | `fn_1_1F4C24` | 876 | 73.4 | retail keeps dead stack temporaries of the direction vector math and loads the float constants once before the loop; same calls and stored values (the 0*c terms of the matrix product are folded) |
| `rel/rel_20f8b0.cpp` | `fn_1_20F8B0` | 272 | 98.3 | name string release addresses the header through a different base register |
| `rel/rel_20fed0.cpp` | `fn_1_20FED0` | 252 | 99.5 | r4/r5 swapped for the final meta pointer and callback address |
| `rel/rel_20e3d4.cpp` | `fn_1_20E3D4` | 280 | 96.2 | load order and float registers of the 0/1 quad constants and field copies differ |
| `rel/rel_20e3d4.cpp` | `fn_1_X0020E4EC` | 508 | 99.9 | the stack slots of the two ref-counted handles are swapped |
| `ig/ig_80131760.cpp` | `fn_80131760` | 440 | 92.1 | float temporaries and stack layout of the pivot copy differ |
| `ig/ig_80131760.cpp` | `fn_80131990` | 896 | 91.9 | register allocation and inlined smart-pointer/vector code order; same calls and accesses |
| `ig/ig_80131760.cpp` | `fn_80131D74` | 1036 | 90.2 | register allocation and inlined smart-pointer/vector code order; same calls and accesses |
| `ig/ig_80131760.cpp` | `fn_801322E4` | 192 | 99.4 | register allocation only |
| `ig/ig_80131760.cpp` | `fn_801323A4` | 740 | 78.6 | stack layout and float register order of the inlined pivot/interpolation code; retail also writes an unused second pivot copy |
| `rel/rel_204db4.cpp` | `fn_1_204DB4` | 232 | 98.2 | retail keeps a dead stack copy of the searched item (32-byte frame vs 16); same calls and logic |
| `rel/rel_204ef8.cpp` | `fn_1_204EF8` | 1084 | 91.0 | register and float scheduling, loop store addressing and NodeRef reload order differ; same calls and field copies |
| `rel/rel_204ef8.cpp` | `fn_1_205334` | 92 | 87.8 | register allocation and list head store addressing differ |
| `rel/rel_204ef8.cpp` | `fn_1_205390` | 120 | 97.0 | same list-reset inline as fn_1_205334: register and addressing differences |
| `rel/rel_ec7e0.cpp` | `fn_1_EC7E0` | 316 | 88.0 | instruction order and register allocation in the constructor stores |
| `rel/rel_ec7e0.cpp` | `fn_1_EC91C` | 160 | 99.5 | register allocation only |
| `rel/rel_ec7e0.cpp` | `fn_1_EC9BC` | 184 | 85.1 | register allocation and savegpr prologue shape |
| `rel/rel_ec7e0.cpp` | `fn_1_ECA74` | 1040 | 82.1 | register allocation and block layout; audit 0x2c(r3) vs 0xc(r3) is its offset tracking running across calls, both sides do addi 0xc then call fn_1_ECF30 |
| `rel/rel_ecf48.cpp` | `fn_1_ECF48` | 284 | 94.2 | stack slot layout and scheduling |
| `rel/rel_ecf48.cpp` | `fn_1_ED088` | 96 | 91.5 | load order around the virtual call |
| `rel/rel_ecf48.cpp` | `fn_1_ED0E8` | 116 | 92.9 | float member copy scheduling |
| `rel/rel_ecf48.cpp` | `fn_1_ED15C` | 120 | 93.2 | float member copy scheduling |
| `rel/rel_ecf48.cpp` | `fn_1_ED1D4` | 284 | 86.2 | stack layout of the temporaries and FP register allocation |
| `rel/rel_ecf48.cpp` | `fn_1_ED2F0` | 48 | 99.2 | register used for the hand-written virtual call |
| `rel/rel_ed344.cpp` | `fn_1_ED344` | 140 | 76.3 | branch layout and register allocation around the sound manager load |
| `rel/rel_ed344.cpp` | `fn_1_ED3D0` | 252 | 93.3 | register allocation in the inlined reference releases |
| `rel/rel_ed4fc.cpp` | `fn_1_ED4FC` | 592 | 87.2 | flag word built without the intermediate stack stores and argument load order differs; same values |
| `rel/rel_210e94.cpp` | `fn_1_210E94` | 448 | 99.6 | only the r3/r4 assignment differs in the final meta+0x3C store |
| `rel/rel_2112bc.cpp` | `fn_1_2112BC` | 288 | 99.4 | only the r3/r4 assignment differs in the final meta+0x3C store |
| `rel/rel_2afad4.cpp` | `fn_1_2AFAD4` | 404 | 67.9 | instruction order, scheduling and register allocation; same opcodes and data flow |
| `rel/rel_2afad4.cpp` | `fn_1_2AFC68` | 2576 | 84.2 | instruction order, scheduling and register allocation; same opcodes and data flow; radius scale uses mulli instead of slwi+add |
| `rel/rel_2b06a8.cpp` | `fn_1_2B06A8` | 284 | 82.5 | instruction order, scheduling and register allocation; same opcodes and data flow |
| `rel/rel_2b06a8.cpp` | `fn_1_2B07C4` | 2072 | 82.6 | instruction order, scheduling and register allocation; same opcodes and data flow; radius scale uses mulli instead of slwi+add |
| `rel/rel_17020c.cpp` | `fn_1_17020C` | 628 | 83.0 | destructor with inlined list clears and window release; same calls and writes, register colouring and inline shape differ |
| `rel/rel_17020c.cpp` | `fn_1_170480` | 1700 | 56.7 | header reader with four inlined bit reads (8/24/7/16) and a 1-bit read; audit differences are constant folding of the bit counts and pointer-increment byte stores in the aligned path |
| `rel/rel_17020c.cpp` | `fn_1_170B24` | 1392 | 51.8 | header writer with four inlined bit writes (24/7/1/16) then send; bytes are built by shifts instead of the retail byte swap of a stack word, loop shapes and constant folding differ |
| `rel/rel_20c4b8.cpp` | `fn_1_20C4B8` | 156 | 36.3 | static initializer of three handles written as explicit store plus __register_global_object calls; retail inlines the handle constructors with a dead branch |
| `rel/rel_20c554.cpp` | `fn_1_20C568` | 1204 | 99.0 | register allocation of the view pointer and group address |
| `rel/rel_20ca74.cpp` | `fn_1_20CA74` | 960 | 94.7 | register allocation and group copy loop codegen |
| `rel/rel_20ca74.cpp` | `fn_1_20CE34` | 44 | 97.3 | register allocation in the addref of the returned handle |
| `rel/rel_20d154.cpp` | `fn_1_20D154` | 468 | 99.0 | saved register allocation |
| `rel/rel_e9d88.cpp` | `fn_1_E9D88` | 196 | 90.4 | the two trailing zero arguments share one hoisted register, retail materialises them per iteration |
| `rel/rel_e9d88.cpp` | `fn_1_EA058` | 528 | 91.6 | stack frame and register assignment of the pooled string base differ |
| `rel/rel_f7748.cpp` | `fn_1_F79F0` | 804 | 91.3 | FPR allocation of dx/dy and step; function-local statics address their own bss instead of lbl_1_bss_3E668 offsets |
| `rel/rel_f7748.cpp` | `fn_1_F7D14` | 2364 | 91.1 | stack layout of temporaries (frame 0xE0 vs 0xF0) and register allocation; same calls and stores |
| `rel/rel_20660c.cpp` | `fn_1_20660C` | 392 | 98.8 | same stores and releases; list-head store order and array-header release addressing differ |
| `rel/rel_206ba0.cpp` | `fn_1_206BA0` | 436 | 98.9 | same stores and releases; array-header release addressing differs |
| `rel/rel_207118.cpp` | `fn_1_207118` | 380 | 98.8 | same stores and releases; array-header release addressing differs |
| `rel/rel_2074a4.cpp` | `fn_1_2074A4` | 228 | 90.5 | same calls and float math; saved register assignment and max-helper stack use differ |
| `rel/rel_16cdcc.cpp` | `fn_1_16CDCC` | 308 | 76.5 | the list cursor stays in registers where retail keeps it in the frame |
| `rel/rel_16cdcc.cpp` | `fn_1_16CF00` | 1368 | 80.8 | register allocation and the aligned byte-copy loop shape of the inlined bit reader |
| `rel/rel_16cdcc.cpp` | `fn_1_16D458` | 284 | 95.7 | register allocation in the inlined list insert and the order of the id load |
| `rel/rel_16cdcc.cpp` | `fn_1_16D574` | 1040 | 81.7 | register allocation, cursor in registers and the aligned byte-copy loop shape of the inlined bit reader |
| `rel/rel_16cdcc.cpp` | `fn_1_16D984` | 860 | 80.3 | register allocation and the aligned byte-copy loop shape of the inlined bit reader |
| `rel/rel_2659e8.cpp` | `fn_1_2659E8` | 448 | 79.9 | key hash helper inlines with different register use |
| `rel/rel_2659e8.cpp` | `fn_1_265BA8` | 272 | 74.8 | key hash helper inlines with different register use |
| `rel/rel_2659e8.cpp` | `fn_1_265E24` | 408 | 83.4 | register allocation and branch layout in the listener loop |
| `rel/rel_2659e8.cpp` | `fn_1_265FBC` | 240 | 91.3 | retail passes unused vtable/self registers to fn_1_2325D4; audit only sees shifted addi |
| `rel/rel_266220.cpp` | `fn_1_266220` | 400 | 56.9 | retail has the inlined base and member destructors with repeated null checks; flattened here with the same calls and stores |
| `rel/rel_266414.cpp` | `fn_1_2664A4` | 156 | 87.8 | vertex address computation order and registers |
| `rel/rel_2665bc.cpp` | `fn_1_2665BC` | 104 | 74.4 | register save order |
| `rel/rel_2665bc.cpp` | `fn_1_266624` | 104 | 96.2 | register use on the iterator copy |
| `rel/rel_2665bc.cpp` | `fn_1_26668C` | 208 | 73.5 | value zeroing and register allocation |
| `rel/rel_2667c0.cpp` | `fn_1_2667C0` | 276 | 29.0 | retail computes the key comparisons branchless (xor/cntlzw), ours branches |
| `rel/rel_2667c0.cpp` | `fn_1_2668D4` | 812 | 79.6 | register allocation in the vector insert |
| `rel/rel_17384c.cpp` | `fn_1_17384C` | 860 | 55.5 | inline bit-field read compiles with different registers and copy-loop form; audit residue is retail stb post-increment copy vs indexed store |
| `rel/rel_17384c.cpp` | `fn_1_173BA8` | 2676 | 58.1 | inline bit-field writes: register allocation and constant folding differ; audit residue (li 0/8/0xff order, lbz post-increment) is loop codegen, values traced against retail |
| `rel/rel_16a808.cpp` | `fn_1_16A808` | 672 | 84.4 | register allocation and store order in the constructor prologue; inline allocation helpers scheduled differently |
| `rel/rel_16a808.cpp` | `fn_1_16AAA8` | 736 | 81.5 | register allocation; list walk and unlink written as inline helpers |
| `rel/rel_16add0.cpp` | `fn_1_16ADD0` | 456 | 86.9 | retail destroys the +0x24 member through inline virtual destructors (repeated null checks); written as explicit vtable stores |
| `rel/rel_16afb0.cpp` | `fn_1_16AFB0` | 384 | 95.2 | register allocation around the inline message and stream construction |
| `rel/rel_16afb0.cpp` | `fn_1_16B130` | 372 | 98.1 | register allocation and instruction order in the list push |
| `rel/rel_16afb0.cpp` | `fn_1_16B2A4` | 552 | 51.2 | byte writer written as one loop; retail inlines a generic bit copy with a byte-aligned fast path |
| `rel/rel_16afb0.cpp` | `fn_1_16B4CC` | 1380 | 31.0 | same byte writer inlined four times; retail keeps the generic bit copy, ours constant-folds it |
| `rel/rel_1755c8.cpp` | `fn_1_1755C8` | 276 | 99.9 | same instructions, iterator stack slots differ |
| `rel/rel_1755c8.cpp` | `fn_1_1756DC` | 1440 | 92.4 | same calls and bit writes; inlined bit writer register allocation and scheduling differ |
| `rel/rel_1755c8.cpp` | `fn_1_175C7C` | 1132 | 96.7 | register allocation in inlined bit writer; audit li 8/0 flag is a scheduling-order pairing artifact (both values present in retail and ours) |
| `rel/rel_1755c8.cpp` | `fn_1_1760E8` | 428 | 99.9 | same instructions, iterator stack slots differ |
| `rel/rel_1755c8.cpp` | `fn_1_176308` | 368 | 99.1 | same instructions, register allocation and stack slots differ |
| `rel/rel_1787bc.cpp` | `fn_1_1787BC` | 376 | 54.3 | words serialised to big-endian bytes for portability, register allocation and code shape |
| `rel/rel_1787bc.cpp` | `fn_1_178934` | 108 | 96.3 | register allocation |
| `rel/rel_178a14.cpp` | `fn_1_178A14` | 56 | 61.2 | retail forms an address register per record; ours stores from one base |
| `rel/rel_178a14.cpp` | `fn_1_178A4C` | 88 | 68.6 | retail forms an address register per record; ours stores from one base |
| `sdk/sdk_80184850.cpp` | `WriteUARTN` | 540 | 99.2 | register allocation of the EXI poll result and the send loop (116/135 instructions exact after 3 attempts: globals, stack slot order, temp) |
| `rel/rel_22a88c.cpp` | `fn_1_22A88C` | 416 | 96.6 | refcount and vcall order matches retail, mwcc schedules the release tail differently (96.6 %) |
| `rel/rel_22a88c.cpp` | `fn_1_22AA2C` | 64 | 99.4 | tail call sequence differs in register use (99.4 %) |
| `rel/rel_22aaac.cpp` | `fn_1_22AAAC` | 632 | 88.5 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22ad54.cpp` | `fn_1_22AD54` | 200 | 77.9 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b0bc.cpp` | `fn_1_22B0BC` | 436 | 65.5 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b450.cpp` | `fn_1_X0022B450` | 144 | 58.2 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22ae20.cpp` | `fn_1_22AE90` | 88 | 81.4 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22ae20.cpp` | `fn_1_22AF2C` | 300 | 71.2 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b298.cpp` | `vvScalableLightSet_getMetaObject` | 340 | 76.2 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b5c0.cpp` | `vvLightStateSetListList_getMetaObject` | 332 | 76.0 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b820.cpp` | `vvLightStateSetList_getMetaObject` | 332 | 76.0 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_22b9c0.cpp` | `fn_1_22B9C0` | 192 | 57.2 | codegen differs from retail (equivalent, not byte-matched) |
| `rel/rel_1724e0.cpp` | `fn_1_1724E0` | 1228 | 75.3 | register allocation and inline list construction differ (+2 instructions) |
| `rel/rel_1724e0.cpp` | `fn_1_1729AC` | 936 | 97.0 | register allocation and list-clear codegen differ (+1 instruction) |
| `rel/rel_148f74.cpp` | `fn_1_148F74` | 464 | 99.4 | register allocation only: same instruction count, saved registers coloured differently |
| `rel/rel_1492ac.cpp` | `fn_1_1492AC` | 776 | 97.1 | register allocation only: same instruction count, saved registers coloured differently |
| `rel/rel_14bc30.cpp` | `fn_1_14BC30` | 536 | 90.4 | register allocation differs (retail reloads self->0 and self->8 per block, mwcc CSEs them); semantics identical |
| `rel/rel_15d150.cpp` | `fn_1_15D150` | 572 | 99.2 | same 143 instructions; r30/r31 swapped between ctx and ctx->f8 |
| `rel/rel_2f0134.cpp` | `fn_1_2F0134` | 696 | 89.3 | circumcircle of a triangle; same size, register allocation and constant load order differ (audit clean) |
| `rel/rel_2f044c.cpp` | `fn_1_2F044C` | 672 | 92.5 | ray/triangle intersection; same size, register allocation differs (audit clean) |
| `rel/rel_2f0798.cpp` | `fn_1_2F0798` | 364 | 43.6 | out = a + s*b; unrolled by 8 like retail but *a and *b are reloaded inside the loop where retail hoists them (audit: induction offsets only) |
| `rel/rel_2f0934.cpp` | `fn_1_2F0934` | 1944 | 79.2 | 3x3 symmetric eigen solver (tridiagonalise + QL); register allocation and loop induction differ (482 vs 486 insns) |
| `rel/rel_16ba30.cpp` | `fn_1_16BA30` | 1216 | 96.0 | same code; mwcc register allocation in the inlined bit writer differs |
| `rel/rel_16874c.cpp` | `fn_1_16874C` | 280 | 96.3 | register allocation (r4/r5) and address folding in the node-ring loop |
| `rel/rel_168a9c.cpp` | `fn_1_168A9C` | 148 | 85.2 | iterator comparison not materialised as retail bool; one extra stack reload |
| `rel/rel_149a1c.cpp` | `fn_1_149A4C` | 484 | 96.5 | register allocation in inlined node construction; 2 extra instructions |
| `rel/rel_149a1c.cpp` | `fn_1_149C30` | 1092 | 94.2 | register allocation in inlined node construction; 6 extra instructions |
| `rel/rel_149a1c.cpp` | `fn_1_14A074` | 456 | 98.2 | register allocation in inlined node construction; retail has a duplicated branch |
| `rel/rel_149a1c.cpp` | `fn_1_14A23C` | 580 | 99.2 | register allocation in inlined node construction |
| `rel/rel_149a1c.cpp` | `fn_1_14A480` | 344 | 90.9 | register allocation in inlined node construction; 2 extra instructions |
| `rel/rel_230f80.cpp` | `fn_1_230F80` | 436 | 97.5 | register allocation and address computation; item starts at 0 where retail leaves it uninitialised |
| `rel/rel_2311d8.cpp` | `fn_1_2311D8` | 68 | 80.9 | loop shape of the entry search (register allocation) |
| `rel/rel_2312f0.cpp` | `fn_1_2312F0` | 396 | 98.6 | register allocation in the entry search |
| `rel/rel_2315e0.cpp` | `fn_1_2315E0` | 468 | 93.5 | register allocation in the inlined searches |
| `rel/rel_2315e0.cpp` | `fn_1_2317B4` | 160 | 84.4 | register allocation of the arguments |
| `rel/rel_2315e0.cpp` | `fn_1_23188C` | 300 | 93.7 | register allocation |
| `rel/rel_2315e0.cpp` | `fn_1_2319E4` | 344 | 88.8 | register allocation and listener entry initialisation |
| `rel/rel_2315e0.cpp` | `fn_1_231B68` | 676 | 93.9 | stack layout without the dead position temporary, different register allocation; audit psq_st note is a disassembler decoding difference |
| `rel/rel_2315e0.cpp` | `fn_1_231E50` | 936 | 92.2 | register allocation and reload order in the vector insert |
| `rel/rel_21e448.cpp` | `fn_1_21E448` | 144 | 96.8 | bss address folded into the load (one addi fewer, r30/r3 swap) |
| `rel/rel_21e78c.cpp` | `fn_1_21E78C` | 780 | 96.7 | register allocation and one instruction of inline shape |
| `rel/rel_21e78c.cpp` | `fn_1_21EA98` | 2524 | 89.1 | inlined attribute helpers save FPRs and address the static block differently |
| `rel/rel_13fb60.cpp` | `fn_1_13FB60` | 600 | 87.0 | table (re)allocation; same calls, stores and control flow; register allocation and base folding differ |
| `rel/rel_13fb60.cpp` | `fn_1_13FDB8` | 388 | 57.1 | archive init; same struct copies and calls; retail copies the callback structs in 8-byte loops through a base register, ours copies some word by word |
| `rel/rel_13fb60.cpp` | `fn_1_13FF3C` | 444 | 82.0 | shutdown; same frees in the same order; retail addresses vv.mem through a separate base register |
| `rel/rel_13fb60.cpp` | `fn_1_1400F8` | 1040 | 67.3 | archive open; same calls, reads, error codes and stores; retail keeps &vv.disk in r29 and data base in r30, ours folds into displacements |
| `rel/rel_13fb60.cpp` | `fn_1_140508` | 220 | 75.9 | archive close; same calls and stores; retail reaches disk and cache callbacks through a member base register |
| `rel/rel_13fb60.cpp` | `fn_1_1405E4` | 636 | 77.4 | file open (lowercase, crc32, name table scan); same code; retail recomputes the handle address from the files base per store, ours folds it into displacements |
| `rel/rel_13fb60.cpp` | `fn_1_1408C8` | 824 | 90.6 | block load through the aux buffer, block cache and disk; same calls, counters and return values; register allocation differs |
| `rel/rel_1b06cc.cpp` | `fn_1_1B06CC` | 1340 | 74.4 | retail keeps the constant pool switches and evaluator context on the stack; register allocation and inlining differ |
| `rel/rel_1b0ebc.cpp` | `fn_1_1B0EBC` | 684 | 99.4 | register allocation only |
| `rel/rel_1b0ebc.cpp` | `fn_1_1B1168` | 696 | 91.7 | register allocation and scheduling in the list constructor and movie loop |
| `rel/rel_1b0ebc.cpp` | `fn_1_1B1420` | 372 | 93.0 | release loop and list destructor codegen (base address and register choice) |
| `rel/rel_2ff58.cpp` | `fn_1_2FF58` | 300 | 25.0 | writes bits one at a time; retail copies byte chunks from a byte-swapped stack word, so the instruction sequence differs |
| `rel/rel_30260.cpp` | `fn_1_30260` | 156 | 97.2 | one instruction short: retail reloads the timer pointer from the object before the store; the compiled version reuses it |
| `rel/rel_3008c.cpp` | `fn_1_3008C` | 412 | 31.2 | writes bits one at a time; retail copies byte chunks from a byte-swapped stack word, so the instruction sequence differs |
| `rel/rel_30368.cpp` | `fn_1_30368` | 688 | 88.0 | state machine written as an if-chain; retail branch layout and global reloads differ |
| `rel/rel_30368.cpp` | `fn_1_30640` | 152 | 94.2 | reset block stores in a different order; register choice differs |
| `rel/rel_30368.cpp` | `fn_1_306D8` | 236 | 88.0 | type-check branch layout differs |
| `rel/rel_30368.cpp` | `fn_1_307C4` | 476 | 67.7 | list walk rewritten as plain loops; iterator copies and branch order differ |
| `rel/rel_30368.cpp` | `fn_1_309A0` | 196 | 56.2 | state dispatch as if-chain; retail compare tree differs |
| `rel/rel_30368.cpp` | `fn_1_30AEC` | 448 | 60.4 | list walk rewritten as plain loops; vtable call and reload order differ |
| `rel/rel_30368.cpp` | `fn_1_30D14` | 156 | 97.3 | same calls in the same order; frame and register use differ |
| `ig/ig_800ffcd0.cpp` | `fn_800FFCD0` | 500 | 81.8 | register allocation and frame size; retail keeps the appended ref in a stack slot |
| `ig/ig_800fff84.cpp` | `fn_800FFF84` | 368 | 95.7 | element load folded to add plus -4 offset instead of lwzx, register choice |
| `ig/ig_8010037c.cpp` | `fn_8010044C` | 296 | 91.2 | prologue load order, registers and element load addressing |
| `ig/ig_8010037c.cpp` | `fn_80100574` | 348 | 93.7 | prologue load order, registers and element load addressing |
| `ig/ig_8010037c.cpp` | `fn_801006D0` | 136 | 92.2 | argument save order and register choice |
| `rel/rel_1e94e8.cpp` | `fn_1_1E94E8` | 560 | 96.1 | register allocation differs (copy of the shared buffer and loop variables); same calls, order and arguments |
| `rel/rel_1e974c.cpp` | `fn_1_1E974C` | 48 | 82.3 | one load is scheduled after the LR save instead of before it |
| `rel/rel_1e9ccc.cpp` | `fn_1_1E9CCC` | 352 | 98.9 | vtable and zero member stores of the constructor are ordered differently; same final state |
| `rel/rel_1ea03c.cpp` | `fn_1_1EA03C` | 688 | 92.4 | array destructors use different registers for the array header and keep extra null checks; same calls |
| `rel/rel_1ea4d4.cpp` | `fn_1_1EA4D4` | 512 | 91.6 | retail reloads the constant 4 for each field, ours keeps it in a register (audit flags the shifted addi); same calls and values |
| `rel/rel_60f48.cpp` | `fn_1_60F48` | 244 | 99.6 | same slot setter; mwcc register allocation of the second obj/ctx pair (r28/r29) differs from retail |
| `rel/rel_60f48.cpp` | `fn_1_6103C` | 244 | 99.6 | same as fn_1_60F48 with ctx offset 0x38; same register-allocation difference |
| `rel/rel_21690c.cpp` | `fn_1_216A54` | 148 | 99.7 | pause/resume of the stream voices; only the mask width of the state value (u8 vs u16 extension of !pause) differs |
| `rel/rel_216b88.cpp` | `fn_1_216C1C` | 236 | 94.1 | ring push of one 0x40C-byte command; register assignment and one load order in the struct copy differ |
| `rel/rel_216fd8.cpp` | `fn_1_217090` | 732 | 97.1 | DSP file load into ARAM; same calls, register colouring differs and one extra addi for the lbl_1_bss_5D550 address |
| `auto/tu_1f9964.cpp` | `fn_1_1F9964` | 464 | 26.2 | find-or-append of one 8-float entry in the owner table (+0x30 count, +0x34 array of 0x20 entries): same float compares, same fn_8005A728 realloc to (count+1)*0x20, same returned index; the search is a helper with indexed loads, register allocation and loop shape differ |
| `auto/tu_1f9964.cpp` | `fn_1_1F9B34` | 1160 | 37.9 | batch find-or-append over n input entries: same two passes (count fresh values with no later duplicate, return 1 when none; then one realloc to (count+fresh)*0x20 and in-order appends), same out[] writes, same calls; loop shape and addressing differ |
| `auto/tu_1f9964.cpp` | `fn_1_1F9FBC` | 344 | 74.8 | node creation: same calls (fn_8005A8B4, fn_1_1F7BE4, fn_8005B9F8, fn_8005A648, fn_8005A728, fn_1_1F8C4C, fn_800590E4 on refcount drop), same 0x34-byte element init from the three rodata floats and 0x00FFFFFF tail, same +0x2C total and 16-byte +0x50 realloc; scheduling of the init loop differs |
| `auto/tu_1f9964.cpp` | `fn_1_1FA114` | 140 | 61.5 | global element index lookup over the node list (+0x38, nodes at +0x10, counts at +8, element base at +0xC, 0x34 stride): same unsigned range tests, same divisibility check and -1 results; loop is a ctr loop where retail uses a counter register |
| `auto/tu_1f9964.cpp` | `fn_1_1FA1A0` | 84 | 55.6 | element address lookup by global index over the same node list: same unsigned count test and base + index*0x34 return; loop is a ctr loop where retail keeps a counter register and tests it at the bottom |
| `rel/rel_1691e0.cpp` | `fn_1_1691E0` | 576 | 93.8 | register numbering of the hoisted arguments and two address-copy/load orders differ |
| `rel/rel_16963c.cpp` | `fn_1_169648` | 420 | 88.5 | same bit-append loop, register allocation differs |
| `rel/rel_169a6c.cpp` | `fn_1_169B58` | 244 | 99.9 | same code, the three iterator temporaries take different stack slots |
| `rel/rel_169d44.cpp` | `fn_1_169D44` | 268 | 82.6 | float register allocation differs |
| `rel/rel_169d44.cpp` | `fn_1_169E50` | 832 | 87.3 | same bit-append loop, register allocation differs |
| `rel/rel_16a238.cpp` | `fn_1_16A300` | 1092 | 79.0 | register allocation and scheduling differ; one extra reload of the node array in the inlined list setup, which is the whole audit_equiv constant difference |
| `ig/ig_80082268.cpp` | `fn_80082268` | 144 | 86.5 | frsqrte Newton steps in C; constants are loaded via lis/addi instead of sda21 and the tail branch order differs (76% instr-exact) |
| `ig/ig_80082340.cpp` | `fn_80082340` | 68 | 87.1 | ctype upper-map loop in C; register allocation and loop shape differ |
| `ig/ig_80082340.cpp` | `fn_80082384` | 68 | 87.1 | ctype lower-map loop in C; register allocation and loop shape differ |
| `ig/ig_80082340.cpp` | `fn_800823C8` | 36 | 96.6 | SI callback store of 0xFF; retail loads -1 as a signed li (96% instr-exact) |
| `ig/ig_80082340.cpp` | `fn_800823EC` | 132 | 75.9 | signed filter step; divide and clamp written out in C, branch order differs (76%) |
| `ig/ig_80082340.cpp` | `fn_80082470` | 116 | 86.2 | unsigned filter step; clamp order and register use differ (86%) |
| `ig/ig_80082340.cpp` | `fn_800824E4` | 388 | 29.3 | axis filter; byte copies and counter update written as C stores, retail uses lbz/stb in other registers (29%) |
| `ig/ig_80082340.cpp` | `fn_80082668` | 280 | 0.0 | two-axis filter; byte-wise 16-bit flag tests instead of lhz/rlwinm, instruction count differs |
| `ig/ig_80082340.cpp` | `fn_80082780` | 268 | 0.0 | per-frame SI poll; struct copies done byte-wise, not lwz/lhz, instruction count differs |
| `ig/ig_80082340.cpp` | `fn_8008288C` | 416 | 0.0 | record init; defaults stored as byte loops, not the retail store sequence |
| `ig/ig_80082340.cpp` | `fn_80082A2C` | 156 | 83.6 | channel reset loop; calls and loop register use differ (84%) |
| `ig/ig_80082340.cpp` | `fn_80082AC8` | 456 | 0.0 | record claim; byte-wise copies and flag tests differ, instruction count differs |
| `ig/ig_80082340.cpp` | `fn_80082C90` | 128 | 83.6 | record release; flag clear and handle reset differ in register use (84%) |
| `ig/ig_80082340.cpp` | `fn_80082D10` | 212 | 68.3 | sample store with range checks; branch layout and return constants differ (68%) |
| `ig/ig_80082340.cpp` | `fn_80082DE4` | 236 | 62.1 | status copy of four records; copy done by byte loop, not lwz/lhz (62%) |
| `ig/ig_80082340.cpp` | `fn_80082ED0` | 204 | 58.1 | flag-check variant; branch layout differs (58%) |
| `ig/ig_80082340.cpp` | `fn_80082F9C` | 208 | 58.5 | handle lookup; branch layout and return path differ (58%) |
| `sdk/sdk_8018b3d8.cpp` | `DeleteCallback` | 164 | 97.3 | error-path branch layout differs from retail; same calls and order |
| `sdk/sdk_8018b3d8.cpp` | `UpdateIconOffsets` | 504 | 98.4 | codegen of the unrolled icon loop differs; same offsets written |
| `sdk/sdk_8018b3d8.cpp` | `__CARDSetStatusExAsync` | 596 | 86.4 | name-check loop and copy order differ from retail codegen; same effect |
| `sdk/sdk_8018b3d8.cpp` | `CARDGetSerialNo` | 196 | 77.7 | u64 XOR loop instead of retail unrolled word XOR; same result |
| `sdk/sdk_8018b3d8.cpp` | `__GXDefaultTexRegionCallback` | 124 | 87.7 | format test and region index layout differ; same result |
| `sdk/sdk_8018b3d8.cpp` | `__GXDefaultTlutRegionCallback` | 36 | 54.4 | gx load order differs from retail; same result |
| `rel/rel_653a8.cpp` | `fn_1_653A8` | 420 | 80.5 | sqrt is sqrtf not frsqrte Newton; branch and register order differ |
| `rel/rel_653a8.cpp` | `fn_1_6554C` | 720 | 75.4 | sqrtf for the normalise; stack spills and register order differ |
| `rel/rel_653a8.cpp` | `fn_1_6581C` | 340 | 77.0 | branch order and register allocation differ |
| `rel/rel_653a8.cpp` | `fn_1_65970` | 224 | 75.2 | f31 kept in a different register across the call |
| `rel/rel_653a8.cpp` | `fn_1_65A50` | 528 | 12.7 | retail keeps about 100 dead stack spills; the four kart stores match |
| `rel/rel_65d10.cpp` | `fn_1_65D10` | 8 | 0.0 | tail branch in retail; this is a call plus return |
| `rel/rel_65d10.cpp` | `fn_1_65D18` | 424 | 79.9 | register order and vtable call scheduling differ; the stores match |
| `rel/rel_65d10.cpp` | `fn_1_65EC0` | 276 | 75.4 | register allocation and the extra saved-register frame differ |
| `rel/rel_65d10.cpp` | `fn_1_66050` | 60 | 72.3 | compare order and register allocation differ |
| `rel/rel_6614c.cpp` | `fn_1_661F4` | 1004 | 82.5 | the switch is rebuilt from the calls, but retail keeps the scratch slots and register order of each case; equivalent calls and arguments |
| `rel/rel_26a1e0.cpp` | `fn_1_26A1E0` | 276 | 87.0 | register assignment differs (register swaps r0/r5, r28/r29); calls, stack PairEvent stores, vtable stores and notify slot are the retail ones |
| `rel/rel_26a368.cpp` | `fn_1_26A368` | 364 | 72.3 | loop shape and register assignment differ; the same calls in the same order (26AAC4 twice around 27089C), erase loop on vB0 as retail |
| `rel/rel_26a368.cpp` | `fn_1_26A4D4` | 588 | 83.1 | register assignment and loop shape differ (index walk over the contacts); same calls, float compares and push order |
| `rel/rel_26a368.cpp` | `fn_1_26A720` | 932 | 66.5 | stack locals laid out differently (OwnVec destructor order) and register assignment differs; same calls, compares and key packing |
| `rel/rel_26a368.cpp` | `fn_1_26AAC4` | 1312 | 79.0 | zeroing of stack vectors and register choice differ, plus the compiler spill layout; same calls, early returns and branches as retail |
| `rel/rel_26a368.cpp` | `fn_1_26AFE4` | 424 | 82.8 | switch lowering differs from the retail compare tree (nested compares tried, matched worse); same handler per key and the flag-byte argument order |
| `rel/rel_1764a8.cpp` | `fn_1_1764A8` | 360 | 65.5 | RNG seed table fill and refcount release are the same calls and arithmetic; retail schedules the loop with a different register layout and its dead branch after the early b is not reproduced |
| `rel/rel_17669c.cpp` | `fn_1_17669C` | 200 | 91.1 | slot release through the heap vtable; retail register colouring differs |
| `rel/rel_17669c.cpp` | `fn_1_176764` | 504 | 83.0 | bit-sized block setup; the two releases are inlined in retail and call fn_1_17669C here, register colouring differs |
| `rel/rel_17698c.cpp` | `fn_1_17698C` | 316 | 10.0 | pool object and four-node ring built with the same calls; retail loads the ring head back from the object and uses different registers, the null frees are guarded here |
| `rel/rel_17698c.cpp` | `fn_1_176AC8` | 308 | 75.4 | ring drain through the twin iterators; the frees are guarded for null, retail would fault |
| `rel/rel_176c14.cpp` | `fn_1_176C14` | 104 | 87.3 | pop, push and link the node; same pointer writes in retail, schedule and register colouring differ |
| `rel/rel_176c14.cpp` | `fn_1_176C7C` | 244 | 72.4 | key match walk moving nodes back to the free ring; same loop, reloads differ |
| `rel/rel_176c14.cpp` | `fn_1_176D70` | 160 | 37.9 | keyed search over the in-use ring; same compares, register layout differs |
| `rel/rel_176c14.cpp` | `fn_1_176E10` | 360 | 53.5 | payload init with the shared mgr; retail loads the key words into registers and sizes differ in li, values are the same |
| `rel/rel_176c14.cpp` | `fn_1_176F78` | 316 | 24.9 | payload teardown; frees guarded for null (retail faults), same calls |
| `rel/rel_177380.cpp` | `fn_1_177380` | 112 | 83.0 | key lookup then append; retail returns through a different register sequence, same calls |
| `rel/rel_177380.cpp` | `fn_1_1773F0` | 644 | 56.2 | ring append of the record; retail writes the length through a stack word, here explicit big-endian bytes (same stream bytes), register colouring differs |
| `rel/rel_1e0f98.cpp` | `fn_1_1E0F98` | 272 | 62.0 | float vector and vtable call ordering differs from retail register/stack layout |
| `rel/rel_1e0f98.cpp` | `fn_1_1E10A8` | 304 | 87.7 | release and zeroing loops are one fused loop in mwcc, retail keeps two |
| `rel/rel_1e0f98.cpp` | `fn_1_1E11D8` | 1144 | 71.8 | large control flow, mwcc block layout and register use differ; same calls and order |
| `rel/rel_1e0f98.cpp` | `fn_1_1E1650` | 84 | 95.0 | bounds checks compile to a combined chain, retail has nested blt/blr |
| `rel/rel_1e172c.cpp` | `fn_1_1E172C` | 180 | 67.5 | mwcc schedules the list walk differently; same calls in same order |
| `rel/rel_1e172c.cpp` | `fn_1_1E17E0` | 212 | 95.5 | one block ordering difference in the refcount loop; same calls |
| `rel/rel_1e172c.cpp` | `fn_1_1E18B4` | 364 | 69.2 | loop and release ordering differs from retail; same calls |
| `rel/rel_1e172c.cpp` | `fn_1_1E1A20` | 112 | 85.3 | float limit loads and frame setup differ; same stores and registration call |
| `rel/rel_1e1a90.cpp` | `fn_1_1E1A90` | 356 | 83.5 | retail float-to-int uses the magic-number bias sequence, mwcc emits fctiwz directly; same truncation |
| `rel/rel_1e1c2c.cpp` | `fn_1_1E1C2C` | 92 | 78.8 | retail materialises the table addresses per use, mwcc pools them |
| `rel/rel_1e1c2c.cpp` | `fn_1_1E1C88` | 436 | 81.5 | inlined constructor and teardown stores are folded differently; same final vtable and releases |
| `rel/rel_18a390.cpp` | `fn_1_18A390` | 340 | 77.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18a538.cpp` | `fn_1_18A538` | 204 | 93.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18a538.cpp` | `fn_1_18A604` | 396 | 75.4 | allocation path differs: retail keeps the object pointer in r31 across the field load; register allocation and frame differ, same calls and vtable stores |
| `rel/rel_18a7b8.cpp` | `fn_1_18A7B8` | 340 | 77.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18a960.cpp` | `fn_1_18A960` | 540 | 97.6 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18ac3c.cpp` | `fn_1_18AC3C` | 340 | 77.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18aebc.cpp` | `fn_1_18AEBC` | 216 | 76.8 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail; a failed allocation returns 0 where retail loads a stray word (unreached) |
| `rel/rel_18afbc.cpp` | `fn_1_18AFBC` | 332 | 81.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18b16c.cpp` | `fn_1_18B16C` | 120 | 50.2 | retail keeps base, metaobject and count in r29-r31 across calls (larger frame, _savegpr_29); same calls and arguments |
| `rel/rel_18b2a4.cpp` | `fn_1_18B2A4` | 340 | 77.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_18b524.cpp` | `fn_1_18B524` | 272 | 76.0 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail; a failed allocation returns 0 where retail loads a stray word (unreached) |
| `rel/rel_18b65c.cpp` | `fn_1_18B65C` | 340 | 77.7 | register allocation and scheduling differ; same calls, arguments, offsets and refcounts as retail |
| `rel/rel_e6d40.cpp` | `fn_1_E6D40` | 656 | 54.9 | constant stores (li) in a different order than retail; same stores and calls |
| `rel/rel_e6d40.cpp` | `fn_1_E6FD0` | 896 | 49.2 | constant stores in a different order than retail; a NULL child skips its vtable call (retail calls through NULL) |
| `rel/rel_e6d40.cpp` | `fn_1_E7350` | 56 | 99.3 | register choice for the forwarded arguments differs; same vtable call |
| `rel/rel_e73f4.cpp` | `fn_1_E73F4` | 872 | 64.6 | the per-kind strchr is one call with a variable character (retail has one call per case); the closing bracket is NUL-checked instead of stored blindly; same control flow and calls |
| `rel/rel_e7760.cpp` | `fn_1_E7760` | 104 | 99.6 | loop register allocation differs (99.6 %); same loop and call |
| `rel/rel_e77cc.cpp` | `fn_1_E77CC` | 948 | 70.9 | the 26-key table is read from rodata instead of copied to a stack buffer; the always-true addic. pointer tests are dropped; constant and register order differ |
| `rel/rel_fdc1c.cpp` | `fn_1_FDC1C` | 108 | 71.4 | lis/addi address order for the rodata and bss constants differs from retail (same stores, same values) |
| `rel/rel_fd17c.cpp` | `fn_1_FD17C` | 976 | 64.4 | branch layout and register allocation differ in about 40 regions; same stores, same calls, same order |
| `rel/rel_fd17c.cpp` | `fn_1_FD54C` | 1244 | 76.6 | register choice and loop-temporary placement differ; same calls, stores and early returns |
| `rel/rel_fd17c.cpp` | `fn_1_FDB00` | 116 | 99.5 | register swap at the vcall and vptr store order; same calls and frees |
| `rel/rel_fdc88.cpp` | `fn_1_FDC88` | 184 | 66.1 | tail vcall and the temporary float block are scheduled differently; same loads, guard and call sequence |
| `rel/rel_fdc88.cpp` | `fn_1_FDD40` | 844 | 62.6 | register allocation and refcount ordering differ; same calls, refcount edits and loops, with a NULL guard on the list walk |
| `rel/rel_287d60.cpp` | `fn_1_287D60` | 76 | 77.1 | non-leaf frame (stwu/mflr) and rlwimi flag insert differ; same bit-0x20 write and slot 0x1C call |
| `rel/rel_287d60.cpp` | `fn_1_287DAC` | 192 | 46.9 | ctor store order and frame differ; same vptr writes, base calls and flag-gated fn_1_236F64 |
| `rel/rel_287d60.cpp` | `fn_1_287E6C` | 36 | 64.4 | bit set/clear codegen (rlwimi vs and/or) differs; same two bit writes |
| `rel/rel_287ec4.cpp` | `fn_1_287EC4` | 420 | 60.5 | ctor frame and ceil loop codegen differ; same stores, sub-vector setup and ceil table fill |
| `rel/rel_2881f8.cpp` | `fn_1_2881F8` | 524 | 42.7 | dtor frame and call order codegen differ; same vtable writes, member teardown and flag-gated delete |
| `rel/rel_2881f8.cpp` | `fn_1_288404` | 288 | 74.8 | listener add codegen (loop, inlined compares) differs; same search, two vector inserts, back-link and virtual 0x5C call |
| `rel/rel_2881f8.cpp` | `fn_1_288524` | 276 | 68.3 | listener remove codegen differs; same two searches, erases and element walk over the owner list |
| `rel/rel_288648.cpp` | `fn_1_288648` | 44 | 99.1 | tail call codegen (frame) differs; same virtual slot 0x44 call |
| `rel/rel_288648.cpp` | `fn_1_288674` | 128 | 93.3 | frame and register allocation differ; same index flip, slot 0x10 call on sub-object, element copy |
| `rel/rel_2886fc.cpp` | `fn_1_2886FC` | 192 | 66.5 | element insert and flag word codegen differ; same two vector inserts, fn_1_288BF8 range and back-link record |
| `rel/rel_2886fc.cpp` | `fn_1_2887FC` | 76 | 74.7 | branch layout differs; same dispatch on the two int args |
| `rel/rel_2886fc.cpp` | `fn_1_288848` | 196 | 74.1 | erase loops codegen differ; same two searches, fn_1_288FB0 erase and owner-list walk |
| `rel/rel_2886fc.cpp` | `fn_1_28890C` | 204 | 67.8 | loop and copy codegen differ; same vtable calls, key and float copy per element |
| `rel/rel_2889dc.cpp` | `fn_1_2889DC` | 192 | 80.0 | loop and call codegen differ; same per-entry virtual sums and two 2574E0 table fills |
| `rel/rel_2889dc.cpp` | `fn_1_288A9C` | 136 | 78.8 | loop codegen differs; same two 2574E0 fills with zero sum |
| `rel/rel_2889dc.cpp` | `fn_1_288B24` | 156 | 73.1 | loop codegen differs; same vector reset and flag-gated insert |
| `rel/rel_2889dc.cpp` | `fn_1_288BC0` | 52 | 84.6 | codegen differs; same record copy into +0x5C/+0x60 and table slot |
| `rel/rel_288df0.cpp` | `fn_1_288DF0` | 116 | 70.7 | resize codegen differs; same grow fill with {0, 1.0f-frac} and tail erase |
| `rel/rel_288df0.cpp` | `fn_1_288E64` | 176 | 64.5 | resize codegen differs; same temporary fill, tmp pointer free and tail erase |
| `rel/rel_17c374.cpp` | `fn_1_17C374` | 180 | 58.7 | register allocation: the string base and cleared-byte constants land in different registers, two extra address materialisations |
| `rel/rel_17c928.cpp` | `fn_1_17C9DC` | 532 | 98.6 | destructor inlined through an explicit call: one extra null check and member addresses held in a register |
| `rel/rel_17cdc8.cpp` | `fn_1_17CDC8` | 396 | 92.0 | constant 1 and type-id load use different saved registers and order |
| `rel/rel_17fd9c.cpp` | `vvAnimationCombinerLOD_getMetaObject` | 332 | 80.9 | calls, arguments and refcount order match retail; codegen differs in one addi sign and register allocation |
| `rel/rel_17ff4c.cpp` | `fn_1_17FF4C` | 140 | 57.0 | register allocation differs (obj and index held in other registers); calls and arguments match |
| `rel/rel_17ff4c.cpp` | `fn_1_17FFD8` | 560 | 62.4 | register allocation and the inlined ctor store order differ; calls, memory writes and the read order match |
| `rel/rel_1803e8.cpp` | `fn_1_1803E8` | 572 | 97.8 | register allocation differs across the slot calls (r30/r31 swap); calls and arguments match |
| `rel/rel_1803e8.cpp` | `fn_1_180624` | 500 | 61.6 | register allocation and the inlined ctor store order differ; calls and memory writes match |
| `rel/rel_180230.cpp` | `vvAnimationInfo_getMetaObject` | 340 | 81.4 | calls, arguments and refcount order match retail; codegen differs in one addi sign and register allocation |
| `rel/rel_180840.cpp` | `vvActorAnimation_getMetaObject` | 340 | 81.4 | calls, arguments and refcount order match retail; codegen differs in one addi sign and register allocation |
| `rel/rel_180d48.cpp` | `vvActorList_getMetaObject` | 332 | 80.9 | calls, arguments and refcount order match retail; codegen differs in one addi sign and register allocation |
| `rel/rel_1809e8.cpp` | `fn_1_1809E8` | 672 | 98.1 | register allocation differs across the slot calls; calls, arguments and flag stores match retail |
| `ig/ig_80006474.cpp` | `fn_80006474` | 212 | 0.0 | header fields assembled byte by byte from the little-endian file instead of lwz plus byte swap; same values, no byte-order dependence |
| `ig/ig_80006474.cpp` | `fn_80006548` | 1232 | 31.7 | BMP to YUY2 converter with the same BT.601 formulas, clamps, 1-2-1 chroma filter, odd width/height and 16-pixel padding; retail register scheduling, the palette/bit-depth switch jump table and its panic strings are not reproduced |
| `runtime/runtime_80006b40.cpp` | `fn_80006B40` | 76 | 41.4 | operator delete: frees a non-null pointer; retail EH landing pad not reproduced |
| `runtime/runtime_80006b40.cpp` | `fn_80006B8C` | 216 | 47.5 | operator new: size 0 allocates 4, retries through the new_handler, throws bad_alloc when none; retail EH landing pads and stack frame not reproduced |
| `runtime/runtime_80006b40.cpp` | `fn_80006C64` | 152 | 31.6 | bad_alloc deleting destructor: returns this, frees it when flags > 0; vtable pointer stores omitted |
| `runtime/runtime_80006b40.cpp` | `fn_80006CFC` | 116 | 41.2 | std::exception deleting destructor: returns this, frees it when flags > 0; vtable pointer store omitted |
| `runtime/runtime_80006b40.cpp` | `fn_80006D70` | 144 | 72.1 | same operator new body as fn_80006B8C, retail frame differs |
| `runtime/runtime_80006b40.cpp` | `fn_80006E00` | 76 | 41.4 | same delete body as fn_80006B40 |
| `runtime/runtime_80006b40.cpp` | `fn_80006E4C` | 140 | 68.3 | same operator new body as fn_80006B8C, retail frame differs |
| `runtime/runtime_80006ef0.cpp` | `fn_80006EF0` | 188 | 71.0 | array delete: destroys elements from the end using the 16-byte cookie, then deallocates; dealloc gets no size when flags is 0 as in retail |
| `runtime/runtime_80006ef0.cpp` | `fn_80007024` | 248 | 34.3 | array construct loop ctor(elem, 1); retail EH cleanup with the dtor argument not reproduced |
| `runtime/runtime_80006ef0.cpp` | `fn_800071D4` | 256 | 37.6 | array new: writes {size, count} cookie, constructs elements, returns base; retail EH cleanup not reproduced |
| `runtime/runtime_80006ef0.cpp` | `fn_800072D4` | 556 | 68.9 | wildcard/field matcher, block-by-block transliteration of retail control flow; the NUL guards in the digit and skip loops stop where retail would run past the terminator |
| `rel/rel_2b5194.cpp` | `fn_1_2B5194` | 44 | 97.3 | retail loads the 1.0f and 0.5f constants into f1 and f0 in the other order; same stores, register swap only |
| `rel/rel_2b51f0.cpp` | `fn_1_2B51F0` | 616 | 57.0 | clamp and polynomial term written as helpers; retail inlines them, so register assignment and instruction order differ (branches and values identical) |
| `rel/rel_2b51f0.cpp` | `fn_1_2B5458` | 424 | 56.0 | same helper form; retail sums the terms in a different register order |
| `rel/rel_2b51f0.cpp` | `fn_1_2B5600` | 312 | 70.1 | same helper form plus the slot-5 virtual call; register allocation differs |
| `rel/rel_2b51f0.cpp` | `fn_1_2B5744` | 140 | 72.6 | ctor copies six floats after the 2B5194 call; register order differs |
| `rel/rel_2b5800.cpp` | `fn_1_2B5800` | 768 | 63.5 | pool seeding and entry setup match in shape; retail keeps the pool bases in different registers and orders the stores differently |
| `rel/rel_2b5800.cpp` | `fn_1_2B5B5C` | 1712 | 54.5 | recursive builder; same calls and stores, but register allocation and block order differ from retail |
| `rel/rel_220724.cpp` | `fn_1_220724` | 312 | 68.9 | retail fills a dead stack block (0x2C..0x44) that is never read; omitted, so the frame and register use differ |
| `rel/rel_220724.cpp` | `fn_1_22085C` | 172 | 84.2 | loop keeps the element pointer and reloads the list per iteration; mwcc register and addref order differ from retail |
| `rel/rel_220954.cpp` | `fn_1_X00220954` | 448 | 80.6 | the retail reference-count and null-test order around the two callees differs from the C; equivalent |
| `rel/rel_220b3c.cpp` | `fn_1_220B3C` | 112 | 85.3 | the float limit and dso stores are reordered by mwcc relative to retail; same stores, equivalent |
| `rel/rel_220c20.cpp` | `fn_1_220C20` | 416 | 74.1 | mwcc orders the list-drain loop and the handle store differently from retail; same calls, equivalent |
| `rel/rel_220f5c.cpp` | `fn_1_220F5C` | 416 | 82.2 | retail keeps the grow-loop bound in a register and reloads the slot per iteration; the C computes the same bound, equivalent |
| `rel/rel_221150.cpp` | `fn_1_221150` | 208 | 82.4 | retail stores every intermediate vtable before the final one; the C keeps only the final store; equivalent |
| `rel/rel_221150.cpp` | `fn_1_221220` | 628 | 36.0 | mwcc orders the member releases and the vtable retargets differently; same sequence of releases, equivalent |
| `rel/rel_2214bc.cpp` | `vvCorona_getMetaObject` | 348 | 76.6 | retail keeps the class handle in a stack local and the addref/release order around it differs in mwcc output; same calls, equivalent |
| `rel/rel_22166c.cpp` | `fn_1_22166C` | 644 | 81.0 | mwcc reloads the meta object and the shared handles per use where retail keeps them in saved registers; same calls and stores, equivalent |
| `rel/rel_2b620c.cpp` | `fn_1_2B623C` | 784 | 59.2 | retail sort is unrolled into three partition levels with inline compares; written once as the same Hoare partition (same pivot, scan order, swap and recursion on the left part) |
| `rel/rel_2b620c.cpp` | `fn_1_2B6564` | 36 | 86.7 | 16-byte copy; mwcc emits the words in another order |
| `rel/rel_2b620c.cpp` | `fn_1_2B6588` | 552 | 22.9 | same arithmetic and index selection; the compiler schedules the three axis lengths and weight math in another order |
| `rel/rel_18b804.cpp` | `fn_1_18B804` | 204 | 93.7 | base kept in a callee-saved register across the calls in retail (savegpr frame), compiled rematerialises the lis/addi pair after each call; register allocation only, not chased |
| `rel/rel_18b990.cpp` | `fn_1_18B990` | 340 | 88.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18bc10.cpp` | `fn_1_18BC10` | 216 | 87.3 | allocation, vtable chain and member release: register swap r3/r31 in the release block and the reads of +0x390 scheduled differently; not chased |
| `rel/rel_18bd10.cpp` | `fn_1_18BD10` | 332 | 91.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18beb0.cpp` | `fn_1_18BEB0` | 120 | 50.2 | base kept in a callee-saved register across the calls in retail (savegpr frame), compiled rematerialises the lis/addi pair after each call; register allocation only, not chased |
| `rel/rel_18bfe8.cpp` | `fn_1_18BFE8` | 340 | 88.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18c268.cpp` | `fn_1_18C268` | 216 | 87.3 | allocation, vtable chain and member release: register swap r3/r31 in the release block and the reads of +0x390 scheduled differently; not chased |
| `rel/rel_18c368.cpp` | `fn_1_18C368` | 332 | 91.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18c508.cpp` | `fn_1_18C508` | 120 | 50.2 | base kept in a callee-saved register across the calls in retail (savegpr frame), compiled rematerialises the lis/addi pair after each call; register allocation only, not chased |
| `rel/rel_18c664.cpp` | `fn_1_18C664` | 340 | 88.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18c80c.cpp` | `fn_1_18C80C` | 204 | 93.7 | base kept in a callee-saved register across the calls in retail (savegpr frame), compiled rematerialises the lis/addi pair after each call; register allocation only, not chased |
| `rel/rel_18c9bc.cpp` | `fn_1_18C9BC` | 340 | 88.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18cb64.cpp` | `fn_1_18CB64` | 204 | 93.7 | base kept in a callee-saved register across the calls in retail (savegpr frame), compiled rematerialises the lis/addi pair after each call; register allocation only, not chased |
| `rel/rel_18cd70.cpp` | `fn_1_18CD70` | 340 | 88.7 | regOnce guard and counted-reference tail compiled with the pool slot pointer reloaded per use; retail keeps it in a callee-saved register (r31/r30 swap); register allocation only, not chased |
| `rel/rel_18f408.cpp` | `fn_1_18F408` | 288 | 95.6 | lbl_1_data_20160 base rematerialised per use (lis/addi pairs), retail keeps it in r31 |
| `rel/rel_18f408.cpp` | `fn_1_18F528` | 292 | 82.6 | retail reads obj+globals offset before the null test; C returns 0 for a null object; register choice differs |
| `rel/rel_18f674.cpp` | `fn_1_18F674` | 340 | 96.8 | slot addi is folded with the bss base (retail addi r5,r4,0x3a8 from a separate base register); same address, different instruction shape |
| `rel/rel_18f81c.cpp` | `fn_1_18F81C` | 372 | 96.6 | lbl_1_data_20160 base rematerialised per use (lis/addi), register choice differs |
| `rel/rel_18fa74.cpp` | `fn_1_18FA74` | 340 | 96.8 | slot addi is folded with the bss base (retail addi from a separate base register); same address, different instruction shape |
| `rel/rel_18fc1c.cpp` | `fn_1_18FC1C` | 204 | 93.7 | lbl_1_data_20160 base rematerialised per use (lis/addi), register choice differs |
| `rel/rel_18fd90.cpp` | `fn_1_18FD90` | 332 | 97.7 | bss base register and call-argument registers differ from retail (r11 base, r4 reused); same calls and arguments |
| `rel/rel_19014c.cpp` | `fn_1_19014C` | 332 | 97.7 | bss base register differs from retail (r12 base); same calls and arguments |
| `rel/rel_1903a8.cpp` | `fn_1_1903A8` | 904 | 79.2 | the four text-registration blocks are one static helper here; retail inlines each block, so the instruction layout and register use differ |
| `rel/rel_1903a8.cpp` | `fn_1_190730` | 188 | 86.2 | retail reads obj+globals offset before the null test; C returns 0 for a null object; register choice differs |
| `sdk/sdk_8017a42c.cpp` | `__AXSetPBDefault` | 60 | 99.6 | retail stores fields in reverse order and does not touch lpf; C order differs |
| `sdk/sdk_8017a42c.cpp` | `fn_8017A468` | 508 | 27.6 | zero loops and the per-voice link loop are written as C loops, not the retail unrolled 8-word stores; the inlined __AXSetPBDefault is a call here |
| `sdk/sdk_8017a668.cpp` | `AXSetVoiceAddr` | 272 | 88.0 | word copy loops are unrolled differently; asserts dropped |
| `sdk/sdk_8017a9c8.cpp` | `__AXGetCurrentProfile` | 72 | 49.4 | mod and the index reload order differ from retail |
| `sdk/sdk_8017a9c8.cpp` | `OSGetConsoleType` | 40 | 57.0 | branch layout differs from retail |
| `sdk/sdk_8017a9c8.cpp` | `ClearArena_8017AA38` | 296 | 0.0 | saved-region branches reordered; same stores and memset calls, different instruction order |
| `sdk/sdk_8017a9c8.cpp` | `InquiryCallback_8017AB60` | 60 | 0.0 | compare written as an if/else, retail uses the same stores with a different branch layout |
| `sdk/sdk_8017b194.cpp` | `__OSSetExceptionHandler` | 28 | 77.1 | C form of the table store; retail reloads the table base before the slot |
| `sdk/sdk_8017b194.cpp` | `__OSGetExceptionHandler` | 20 | 68.0 | C form of the table load |
| `sdk/sdk_8017af14.cpp` | `OSExceptionInit_8017AF14` | 640 | 0.0 | the copy loops are C loops; retail unrolls the NOP fill and reorders the stores |
| `rel/rel_26265c.cpp` | `fn_1_26265C` | 412 | 0.0 | three-array sweep is the same as retail; mwcc loop rotation and register assignment differ, so the instruction alignment scores 0 |
| `rel/rel_26265c.cpp` | `fn_1_262828` | 784 | 7.1 | retail is a fully unrolled 32-way bit test; the C loop over the 32 table entries compiles to a loop |
| `rel/rel_26265c.cpp` | `fn_1_262B38` | 628 | 49.7 | same test order and calls; mwcc fuses the float compares and register assignment differs (about 50 percent) |
| `rel/rel_26265c.cpp` | `fn_1_262DAC` | 256 | 44.0 | 64-bit key built with 32-bit arithmetic instead of retail addc/adde; ordering and insert logic identical |
| `rel/rel_26265c.cpp` | `fn_1_262EAC` | 372 | 92.0 | two partition loops with the same logic; loop rotation and register swaps differ (92 percent) |
| `rel/rel_26265c.cpp` | `fn_1_263020` | 560 | 13.8 | quicksort; retail reads an uninitialised stack byte (sp+0xC, sp+0x8) modelled as 0, and the tail loop layout differs (14 percent) |
| `rel/rel_224060.cpp` | `fn_1_224060` | 324 | 93.5 | register order of the ref/obj pair and the release sequence differs; same calls and refcount ops |
| `rel/rel_224060.cpp` | `fn_1_2241A4` | 552 | 86.5 | register order of the manager-slot loads and constant reloads; same calls and refs |
| `rel/rel_224060.cpp` | `fn_1_2244E8` | 100 | 98.8 | only the f1/f3 register assignment of the four float copies differs |
| `rel/rel_224060.cpp` | `fn_1_22454C` | 584 | 66.7 | retail stores the flags word in intermediate steps (dead stores), constant loads and the loop registers are ordered differently |
| `rel/rel_224930.cpp` | `fn_1_224930` | 592 | 86.1 | register allocation in the inlined push/pop helpers differs; same calls and list operations |
| `rel/rel_224930.cpp` | `fn_1_224B80` | 880 | 88.7 | register allocation differs; same helper calls, same refcount sequence |
| `rel/rel_224930.cpp` | `fn_1_224EF0` | 444 | 87.0 | retail reloads the float constants at each use, mwcc keeps them in registers; fn_800AD880 gets 0.0f as its 4th argument where retail passes whatever f1 holds (unset by the caller) |
| `rel/rel_28fd4c.cpp` | `fn_1_28FD4C` | 140 | 44.1 | retail reads an uninitialised stack byte (lbz 0xc(r1)) and passes its address to fn_1_293C20, which never reads it; the byte is dropped and mwcc orders the stores differently (29 vs 35 instr) |
| `rel/rel_28fdd8.cpp` | `fn_1_28FDD8` | 356 | 51.7 | same destructor chain, but mwcc orders the vtable stores and the redundant null re-tests differently (66 vs 89 instr) |
| `rel/rel_28ff3c.cpp` | `fn_1_28FF3C` | 2388 | 13.9 | retail unrolls nine separate NaN/Inf tests and a 3x4 copy per path (155 vs 597 instr); the scaled temp translation column is zeroed here where retail copies stack garbage |
| `rel/rel_290890.cpp` | `fn_1_290890` | 216 | 43.6 | retail copies the 12-word result inline; mwcc emits a different sequence (35 vs 54 instr) |
| `rel/rel_290968.cpp` | `fn_1_290968` | 112 | 96.8 | same dataflow and instruction count, but mwcc assigns different FPRs (register swaps only) |
| `rel/rel_290a30.cpp` | `fn_1_290A30` | 272 | 62.4 | element loop and the fn_1_2913B0 / fn_1_29117C pair in retail order; paired-single register saves and FPR assignment differ (74 vs 68 instr) |
| `rel/rel_188c60.cpp` | `fn_1_188C60` | 904 | 76.7 | same calls, arguments and tags in the same order; the compiler keeps the list in another register and omits the always-true addic. non-null test of each name pointer |
| `rel/rel_189d7c.cpp` | `fn_1_189D7C` | 1328 | 77.7 | same six entries (getters, name offsets, tags 0 4 8 0x14 0x20 0x2C) and the same order; register allocation and the removed always-true name pointer tests differ |
| `rel/rel_1895f0.cpp` | `fn_1_1895F0` | 204 | 76.7 | same calls, arguments and stores (flag at +0x34, cache at +0x38, field values 0x3B8 0x3EC 0x3F8 0x404) in another order of independent stores; register allocation differs |
| `rel/rel_189250.cpp` | `fn_1_189250` | 276 | 79.6 | same calls, arguments and stores; the table search is a plain for loop with the same result (index or -1); the compiler loop shape and register use differ |
| `rel/rel_18cf18.cpp` | `fn_1_18CF18` | 228 | 93.0 | register allocation differs (r28/r31 and r3/r28 swapped; same calls, field offsets and stores) |
| `rel/rel_18d0a4.cpp` | `fn_1_18D0A4` | 332 | 81.7 | register allocation differs (r10/r6, r10/r11 and r7/r8 swapped; same calls, refcount sequence and stores) |
| `rel/rel_18d460.cpp` | `fn_1_18D460` | 332 | 81.1 | register allocation differs (r30/r0 and r5/r4 swapped; same calls, refcount sequence and stores) |
| `rel/rel_193c08.cpp` | `fn_1_193C08` | 340 | 77.7 | same calls, offsets and refcount sequence as fn_1_18A390; register allocation and stack frame differ |
| `rel/rel_193f60.cpp` | `fn_1_193F60` | 340 | 77.7 | same calls, offsets and refcount sequence as the fn_1_18A390 shape; register allocation and stack frame differ |
| `rel/rel_194f7c.cpp` | `fn_1_194F7C` | 340 | 77.7 | same calls, offsets and refcount sequence as the fn_1_18A390 shape; register allocation and stack frame differ |
| `rel/rel_194638.cpp` | `fn_1_194638` | 332 | 81.1 | same calls, offsets and refcount sequence as the fn_1_18A390 shape; register allocation and stack frame differ with the igCompoundMetaField getter |
| `rel/rel_19427c.cpp` | `fn_1_19427C` | 332 | 81.7 | same calls, offsets and refcount sequence as the fn_1_18A390 shape; register allocation and stack frame differ with the igDataList getter and a NULL fifth slot |
| `rel/rel_193db0.cpp` | `fn_1_193DB0` | 204 | 51.7 | same meta lookup, name, cache and fn_80056738 call; retail spills meta and index to saved registers, so the stack frame and register use differ |
| `rel/rel_194108.cpp` | `fn_1_194108` | 204 | 51.7 | same as fn_1_193DB0 on the second meta object and cache; stack frame and register use differ |
| `rel/rel_194894.cpp` | `fn_1_194894` | 1540 | 90.1 | seven registrations with the same calls, modes and refcount sequence; retail inlines the helper per block and allocates registers differently |
| `rel/rel_195de8.cpp` | `fn_1_195DE8` | 152 | 52.0 | mwcc sinks the data base load past the fn_80056B18 call and reuses a different register set; retail keeps it in r31 before the call (41 vs 38 insns, same calls and stores) |
| `rel/rel_19610c.cpp` | `fn_1_19610C` | 204 | 93.7 | register and call-order differences around the lbl_80233838 cache (53 vs 51 insns, 49 exact; same calls and stores) |
| `rel/rel_1964d4.cpp` | `fn_1_1964D4` | 204 | 93.7 | register and call-order differences around the lbl_80233838 cache (53 vs 51 insns, 49 exact; same calls and stores) |
| `zlib/zlib_8016338c.cpp` | `fn_8016338C` | 124 | 86.2 | zlib 1.1.3 inflate_blocks_free with inflate_blocks_reset called, not inlined (retail calls fn_801623D8); mtctr is scheduled after the window zfree argument, same instructions |
| `zlib/zlib_8016338c.cpp` | `fn_80163408` | 132 | 93.9 | zlib 1.1.3 inflate_codes_new; same instructions, retail schedules the li constants and the final mtlr differently |
| `zlib/zlib_8016338c.cpp` | `inflate_codes` | 2364 | 91.9 | zlib 1.1.3 inflate_codes; same instructions, retail jumps through the separate table jumptable_80222FFC and references the same message strings (lbl_80222FC8/lbl_80222FE4), ours uses the compiler-emitted switch table |
| `zlib/zlib_8016338c.cpp` | `fn_80163DC8` | 52 | 68.4 | zlib 1.1.3 inflate_codes_free; same calls, register allocation of the z pointer differs (retail keeps c in r0) |
| `zlib/zlib_8016338c.cpp` | `inflate_fast` | 1452 | 84.1 | zlib 1.1.3 inflate_fast with the -O4,p unrolled byte loads as retail; register allocation differs (304 of 363 instructions exact) |
| `rel/rel_190894.cpp` | `fn_1_190894` | 340 | 82.4 | register allocation and stack frame differ (same calls, offsets, refcount order) |
| `rel/rel_190a3c.cpp` | `fn_1_190A3C` | 208 | 78.8 | register allocation and frame differ (same calls and stores in the same order) |
| `rel/rel_190bb4.cpp` | `fn_1_190BB4` | 332 | 87.0 | register allocation and stack frame differ (same calls, offsets, refcount order) |
| `rel/rel_190f70.cpp` | `fn_1_190F70` | 332 | 86.6 | register allocation and stack frame differ (same calls, offsets, refcount order) |
| `rel/rel_1914d8.cpp` | `fn_1_1914D8` | 340 | 76.3 | retail addi carries the 0x3F0 table offset; mwcc folds it into the reloc addend, same ops otherwise |
| `rel/rel_1921e4.cpp` | `fn_1_1921E4` | 340 | 76.3 | retail addi carries the table offset; mwcc folds it into the reloc addend, same ops otherwise |
| `rel/rel_191e0c.cpp` | `fn_1_191E0C` | 692 | 74.9 | retail addi carries the table offset; mwcc folds it into the reloc addend, same ops otherwise (three 0xB20/0x21C/0x230 table offsets) |
| `rel/rel_192b18.cpp` | `fn_1_192B18` | 704 | 75.3 | retail addi carries the table offset; mwcc folds it into the reloc addend, same ops otherwise (three 0x21C/0x230/0xB8C table offsets) |
| `rel/rel_1917f4.cpp` | `fn_1_1917F4` | 332 | 81.0 | register allocation and store order of the state flags differ; same calls and ref-count shuffle |
| `rel/rel_191bb0.cpp` | `fn_1_191BB0` | 332 | 80.6 | register allocation and store order of the state flags differ; same calls and ref-count shuffle |
| `rel/rel_192500.cpp` | `fn_1_192500` | 332 | 81.0 | register allocation and store order of the state flags differ; same calls and ref-count shuffle |
| `rel/rel_1928bc.cpp` | `fn_1_1928BC` | 332 | 80.6 | register allocation and store order of the state flags differ; same calls and ref-count shuffle |
| `rel/rel_191680.cpp` | `fn_1_191680` | 204 | 76.7 | retail reloads the cached entry through a register copy; same calls and stores |
| `rel/rel_19238c.cpp` | `fn_1_19238C` | 204 | 76.7 | retail reloads the cached entry through a register copy; same calls and stores |
| `auto/tu_18d9bc.cpp` | `fn_1_18D9BC` | 340 | 86.0 | helper build_meta keeps the once-guard and the fn_80057240 call inline in one frame; retail keeps the slot and the refcount tail in different registers (86 %) |
| `auto/tu_18db64.cpp` | `fn_1_18DB64` | 288 | 95.6 | same calls and stores; retail keeps the first field pointer in r28 across the second lookup, mwcc colours it differently (95.6 %) |
| `auto/tu_18dd2c.cpp` | `fn_1_18DD2C` | 332 | 90.7 | helper build_meta: same calls and arguments as retail, the frame and register colours of the refcount tail differ (90.7 %) |
| `auto/tu_18e0e8.cpp` | `fn_1_18E0E8` | 332 | 90.2 | helper build_meta: same calls and arguments as retail, the frame and register colours of the refcount tail differ (90.2 %) |
| `auto/tu_18e6a0.cpp` | `fn_1_18E6A0` | 332 | 90.7 | helper build_meta: same calls and arguments as retail, the frame and register colours of the refcount tail differ (90.7 %) |
| `auto/tu_18ea5c.cpp` | `fn_1_18EA5C` | 332 | 90.2 | helper build_meta: same calls and arguments as retail, the frame and register colours of the refcount tail differ (90.2 %) |
| `auto/tu_18ef30.cpp` | `fn_1_18EF30` | 332 | 90.7 | helper build_meta: same calls and arguments as retail, the frame and register colours of the refcount tail differ (90.7 %) |
| `auto/tu_18e344.cpp` | `fn_1_18E344` | 692 | 83.6 | three name blocks: the helper name_node is called per block, retail keeps one frame and recomputes the string pool per block; same calls, string offsets and kinds (83.6 %) |
| `auto/tu_18f0d0.cpp` | `fn_1_18F0D0` | 120 | 50.2 | retail keeps the base pointer in r31 across the calls and saves r29-r31 through _savegpr_29 with a 32-byte frame; mwcc recomputes the base per use in a 16-byte frame. Same calls and arguments (50.2 %) |
| `auto/tu_18f260.cpp` | `fn_1_18F260` | 340 | 86.0 |  (86.0 %) |
| `rel/rel_1ffa4c.cpp` | `fn_1_1FFA4C` | 824 | 75.6 | two bucket blocks inlined by mwcc with different register reuse (206 insns); same pool takes, bucket add/remove, hook calls and releases |
| `rel/rel_1ffeec.cpp` | `vvFireSFX2List_getMetaObject` | 332 | 97.6 | guard test and result reload differ in register use (84 vs 83 insns); same guard, same fn_80057240 arguments, same counted-reference copy |
| `rel/rel_20008c.cpp` | `fn_1_20008C` | 544 | 68.1 | teardown block-header load and dead vtable stores codegen differs (136 retail vs 104 ours insns); same allocation, vtables, zeroed fields, probe read and release order |
| `rel/rel_2002d4.cpp` | `vvFireSFX25_getMetaObject` | 348 | 97.7 | guard and counted-reference copy differ in register allocation; same fn_80057240 arguments and order |
| `rel/rel_200494.cpp` | `fn_1_200494` | 216 | 94.1 | field setup calls in retail order; register allocation differs |
| `rel/rel_20058c.cpp` | `fn_1_20058C` | 460 | 62.5 | same create, probe and teardown shape as fn_1_20008C; teardown block-header load codegen differs (115 retail vs 90 ours insns) |
| `rel/rel_200780.cpp` | `vvFireSFX2_getMetaObject` | 348 | 97.7 | register allocation of the guard and reference copy differs; same fn_80057240 arguments and order |
| `rel/rel_200930.cpp` | `fn_1_200930` | 444 | 97.1 | field setup calls, float constants and flags in retail order; register allocation differs |
| `rel/rel_2ba5fc.cpp` | `fn_1_2BA64C` | 472 | 20.9 | same cross product, normalisation and dot in the same order; retail sqrt is the inline frsqrte Newton expansion with a NaN classify path, here fake_tgmath sqrtf; scheduling differs |
| `rel/rel_2ba5fc.cpp` | `fn_1_2BA824` | 632 | 24.0 | same plane test per triangle and vertex loop; retail keeps the normal in registers across the loop and uses the inline sqrt; scheduling and register allocation differ |
| `rel/rel_2ba5fc.cpp` | `fn_1_2BAA9C` | 472 | 55.9 | same flow (set init, triangle copy with vertex marks, kept-vertex append and index remap, set free); the temporaries retail stores on the stack for the mark calls are not reproduced; register allocation differs |
| `rel/rel_2ba5fc.cpp` | `fn_1_2BAC74` | 728 | 49.4 | same packing, 2BB048 hull call, winding swap, object build and teardown; packing is not unrolled by four as in retail; instruction order differs |
| `rel/rel_2ba5fc.cpp` | `fn_1_2BAF4C` | 204 | 72.6 | same push loop, weld call and 2BAC74 call; eps and flag handling scheduled differently by mwcc |
| `rel/rel_192efc.cpp` | `fn_1_192EFC` | 340 | 77.7 | register allocation differs; the slot address is folded into the relocation (retail addi 0x420 missing); compiled code is 4 instructions longer |
| `rel/rel_1930a4.cpp` | `fn_1_1930A4` | 204 | 74.5 | register allocation differs; one extra instruction |
| `rel/rel_193218.cpp` | `fn_1_193218` | 332 | 81.7 | register allocation differs; compiled code is 4 instructions longer |
| `rel/rel_1935d4.cpp` | `fn_1_1935D4` | 332 | 81.1 | register allocation differs; compiled code is 4 instructions longer |
| `rel/rel_195124.cpp` | `fn_1_195124` | 204 | 93.7 | register allocation differs; mwcc rematerializes the lbl_1_data_20160 base (lis/addi) instead of keeping it in r30 |
| `rel/rel_195298.cpp` | `fn_1_195298` | 332 | 81.7 | register allocation and refcount sequence scheduling differ (same calls, args and stack slots as the 18d0a4 sibling) |
| `rel/rel_195654.cpp` | `fn_1_195654` | 332 | 81.1 | register allocation and refcount sequence scheduling differ (same calls, args and stack slots as the 18d460 sibling) |
| `rel/rel_183ccc.cpp` | `fn_1_183CCC` | 788 | 58.5 | register allocation and loop/branch layout differ from retail (197 vs 187 insns); null-owner and type-check-failure paths return 0 where retail reads lowmem |
| `rel/rel_183ccc.cpp` | `fn_1_183FE0` | 96 | 82.7 | register allocation differs (82.7 percent byte match); same lookup chain |
| `rel/rel_287bb4.cpp` | `fn_1_287BB4` | 128 | 55.2 | retail keeps self in r31 across the call to fn_1_2349E8; mwcc schedules the stores and the flag bit edits differently |
| `rel/rel_287bb4.cpp` | `fn_1_287C34` | 132 | 88.8 | mwcc orders the flag byte edit and the tail call differently from retail |
| `rel/rel_287bb4.cpp` | `fn_1_287CB8` | 168 | 64.2 | mwcc lays out the early-out branches differently from retail; vtable call slot matches |
| `rel/rel_286f28.cpp` | `fn_1_286F28` | 3164 | 22.3 | clean closest-point-on-triangle written from the retail edge, plane and sign tests; mwcc does not reproduce the retail schedule and register use, and out[3] is left unset on the interior branch |
| `rel/rel_150a6c.cpp` | `fn_1_150A6C` | 508 | 77.6 | retail keeps owner, drv and state in callee-saved locals across the allocator call (32-byte frame); ours reuses the register set differently; same paths, calls and vtable stores |
| `rel/rel_150a6c.cpp` | `fn_1_150C68` | 188 | 56.3 | same frame and register allocation difference as fn_1_150A6C; same single allocation path |
| `rel/rel_150a6c.cpp` | `fn_1_150D24` | 740 | 46.7 | cursor and loop paths compile with different register assignment and scheduling; same control flow and calls |
| `rel/rel_151148.cpp` | `fn_1_151148` | 308 | 67.2 | retail keeps the loop counters and state in callee-saved registers and reloads the drv pointer for the chain call; ours schedules the same calls with different registers |
| `sdk/sdk_801780bc.cpp` | `AXAcquireVoice` | 372 | 71.4 | loop and free-list tail update compile to different register allocation and block order than retail (stealing loop and slot update); logic verified against asm, behaviour equal |
| `rel/rel_182f04.cpp` | `fn_1_182F04` | 876 | 55.3 | mwcc lays out the slot-claim branches and the bit-set helper differently; register use differs across the release sequence (55 %) |
| `rel/rel_182f04.cpp` | `fn_1_183270` | 448 | 83.6 | three class-gated loops reload their list bases differently; register swaps in the calls (84 %) |
| `rel/rel_182f04.cpp` | `fn_1_183430` | 312 | 80.3 | vtable call and out-ref copy scheduled differently; register swaps (80 %) |
| `rel/rel_18356c.cpp` | `fn_1_18356C` | 592 | 72.6 | detach and list-removal loops written with helpers; mwcc orders the vtable loads and bit clears differently (73 %) |
| `rel/rel_18356c.cpp` | `fn_1_1837BC` | 652 | 69.6 | class-probe and owner branches laid out differently; the 64-bit scale is a helper; register swaps (70 %) |
| `rel/rel_18356c.cpp` | `fn_1_183A48` | 644 | 70.7 | loop keeps an index instead of retail byte offset and count, so one addi differs; retail r6 (clobbered by fn_1_18419C) is passed as 0; register swaps (71 %) |
| `rel/rel_2332e0.cpp` | `fn_1_2332E0` | 116 | 47.4 | ctor literal (vptr, AABB seed, call 233354); regalloc and scheduling differ |
| `rel/rel_2332e0.cpp` | `fn_1_233354` | 404 | 2.8 | retail store of unset f3 to +0x4c not reproduced; length uses sqrtf instead of frsqrte Newton |
| `rel/rel_2332e0.cpp` | `fn_1_2334E8` | 148 | 27.3 | AABB min/max literal; compare-select scheduling and regalloc differ |
| `rel/rel_2332e0.cpp` | `fn_1_23357C` | 768 | 68.2 | triangle-sphere test kept literal; regalloc and scheduling differ |
| `rel/rel_2332e0.cpp` | `fn_1_23387C` | 1172 | 39.3 | triangle plane test and hit branches kept literal; regalloc differs; retail f31 modelled as 0.0 |
| `rel/rel_2332e0.cpp` | `fn_1_233D10` | 2268 | 37.6 | entity sweep keeps the retail test order (group, mask bits, type, AABB, sphere BVH) but regalloc and fmadd contraction differ; retail f31 modelled as 0.0 |
| `rel/rel_17aea8.cpp` | `fn_1_17AEA8` | 156 | 54.9 | switch written as range check and index shift; retail branch layout differs |
| `rel/rel_17b098.cpp` | `vvSplineObjList_getMetaObject` | 332 | 80.9 | argument setup order of the lis/addi pairs differs; same calls and refcounts |
| `rel/rel_17b8c4.cpp` | `vvTransformSourceList_getMetaObject` | 332 | 80.9 | argument setup order of the lis/addi pairs differs; same calls and refcounts |
| `rel/rel_17b408.cpp` | `vvSplineObj_getMetaObject` | 340 | 81.4 | argument setup order of the lis/addi pairs differs; same calls and refcounts |
| `rel/rel_17bb88.cpp` | `vvTransformSource_getMetaObject` | 340 | 81.4 | argument setup order of the lis/addi pairs differs; same calls and refcounts |
| `rel/rel_17b248.cpp` | `fn_1_17B248` | 408 | 76.3 | null-path field load and counted-array release shape differ; same stores and releases |
| `rel/rel_17b69c.cpp` | `fn_1_17B69C` | 64 | 80.9 | signed compare (x < 2) written in C instead of the srwi/adde pair |
| `rel/rel_17af44.cpp` | `fn_1_17AF44` | 68 | 99.4 | register allocation of the held-pointer load differs; same calls and null result |
| `rel/rel_17ba64.cpp` | `fn_1_17BA64` | 252 | 83.7 | null-path field load before the test and release order of the record handles differ; same stores and releases |
| `rel/rel_17bf80.cpp` | `fn_1_17BF80` | 540 | 63.5 | vtable-store and release ordering of the record differ from retail codegen; same release sequence and free |
| `rel/rel_2b67b0.cpp` | `fn_1_2B67B0` | 1120 | 58.2 | if chain for the retail switch, f31 frame and register allocation differ |
| `rel/rel_2b67b0.cpp` | `fn_1_2B6C10` | 688 | 0.0 | axis loop not unrolled, float struct copies use lfs/stfs |
| `rel/rel_2b67b0.cpp` | `fn_1_2B6EC0` | 872 | 40.4 | stack pop/clear loops not unrolled as in retail |
| `rel/rel_2b67b0.cpp` | `fn_1_2B7228` | 608 | 76.5 | single loop body covers the retail popped-item entry path |
| `rel/rel_2b74e4.cpp` | `fn_1_2B74E4` | 68 | 99.4 | r4/r6 register choice in the vtable store |
| `rel/rel_2b75a0.cpp` | `fn_1_2B75A0` | 108 | 93.9 | rodata base register and constant load order differ |
| `rel/rel_2b763c.cpp` | `fn_1_2B763C` | 404 | 94.0 | scheduling of the pair construction (indexed lhzx) |
| `rel/rel_9ff2c.cpp` | `fn_1_9FF2C` | 108 | 84.3 | vtable slot 0x1C load and the r0 result copy are scheduled differently by mwcc; same virtual call, same arguments, same early return |
| `rel/rel_9ffe0.cpp` | `fn_1_9FFE0` | 148 | 87.4 | owner/parent/position stores and the fn_1_5792C flag are the retail ones; mwcc orders the register moves and the memset setup differently |
| `rel/rel_9ffe0.cpp` | `fn_1_A00D4` | 124 | 65.3 | ring-buffer timer step: same calls and stores; mwcc uses a signed range test and a different base register for the clock object |
| `rel/rel_9ffe0.cpp` | `fn_1_A0150` | 40 | 99.0 | indexed read with the same range test; mwcc picks different scratch registers for the shift |
| `rel/rel_a0214.cpp` | `fn_1_A0214` | 268 | 75.1 | three find_match lookups on the 4A07C/4A034/4A164 globals, same calls and stores; mwcc orders the blocks differently |
| `rel/rel_a0214.cpp` | `fn_1_A0320` | 456 | 44.9 | same position copy and cos/sin rotation as retail; the w components and the unset stack slot are written as 0; the psq FP save area is mwcc codegen |
| `rel/rel_a0214.cpp` | `fn_1_A04E8` | 852 | 53.0 | same iterator walk, distance threshold, cursor advance over the stage table and fn_1_9F264 update; nested walk restructured by mwcc; unset FP and stack slots written as 0 |
| `rel/rel_a0910.cpp` | `fn_1_A0910` | 332 | 42.4 | same stage-entry copy and cos/sin rotation as retail; unset w components and stack slot written as 0; mwcc FP save area differs |
| `rel/rel_a0910.cpp` | `fn_1_A0A5C` | 808 | 0.0 | same nearest-record search over the stage table and object list, same output block as A0910; mwcc restructures the nested walk and the record loop; unset slots written as 0 |
| `rel/rel_a0efc.cpp` | `fn_1_A0EFC` | 788 | 48.2 | same four-stage record search, list walk, max-distance choice and cos/sin output as retail; mwcc loop shape and register use differ; unset w components and stack slot written as 0 |
| `ig/ig_801270b0.cpp` | `fn_801270B0` | 308 | 99.9 | vtable call temporary in r6 where retail uses r12 (register choice only) |
| `ig/ig_801270b0.cpp` | `fn_801271E4` | 128 | 69.2 | virtual-call helper: register allocation differs, and the 64-bit result is passed as r4 twice (see source) |
| `ig/ig_801270b0.cpp` | `fn_80127264` | 60 | 84.0 | argument registers of the virtual forwarder differ (r3/r4/r5 shifted) |
| `ig/ig_80127380.cpp` | `fn_80127380` | 372 | 43.7 | bit loop compiled as a plain for loop: retail uses a count-down bdnz loop with the word address in registers (21 instructions short, many register swaps) |
| `ig/ig_80127504.cpp` | `fn_80127504` | 192 | 75.7 | the null check on the object before the default-slot read is compiled as a branch; retail reads the slot unconditionally and the register choice for the result differs |
| `ig/ig_8012776c.cpp` | `fn_8012776C` | 456 | 87.9 | register for the cached object (retail r28/r29 order) differs and the cache checks are folded slightly differently |
| `ig/ig_80127b08.cpp` | `fn_80127B08` | 528 | 72.3 | the constructor zero stores are visible to mwcc, which drops the release tests that retail repeats after them; register choice also differs |
| `rel/rel_17d794.cpp` | `fn_1_17D794` | 180 | 58.7 | retail keeps the lbl_1_data_1E678 base in r31 and reuses it for every call argument; mwcc rebuilds each lis/addi pair and clears the byte through r0 (register allocation, 27 of 47 insns exact) |
| `rel/rel_17daa8.cpp` | `fn_1_17DAA8` | 92 | 78.8 | retail materialises each table address as a lis/addi pair and keeps the store base in r4; mwcc reuses one pair and assigns r3/r4 differently (register allocation, 17 of 25 insns exact) |
| `rel/rel_17dc00.cpp` | `fn_1_17DC00` | 512 | 67.1 | retail tests each member pointer with addic. before the load and keeps the object in r30; mwcc loads the members into r3 and inlines the releases with different register choices (register allocation, 62 of 128 insns exact, same calls and stores) |
| `rel/rel_17dff8.cpp` | `fn_1_17DFF8` | 720 | 93.6 | retail reuses r28 for each slot and loads the cache globals directly; mwcc routes the cache lazy-init through an inline helper and picks other registers for the slot pointers (register allocation, 170 of 183 insns exact) |
| `rel/rel_17de9c.cpp` | `vvInstancedActor_getMetaObject` | 348 | 69.7 | same register plan as the list getter (blob base and sret temp kept in different registers), and the fn_80057240 argument moves are scheduled in another order (register allocation, 50 of 92 insns exact) |
| `rel/rel_17d908.cpp` | `vvInstancedActorList_getMetaObject` | 332 | 69.7 | retail keeps the blob pointer in r12 and the saved ref in r0; mwcc uses r31 for the blob and reorders the fn_80057240 argument moves (register allocation, 48 of 90 insns exact) |
| `rel/rel_dab4.cpp` | `fn_1_DAB4` | 456 | 69.3 | vtable calls via byte-offset casts; copy loop and 0x578 release branch in C order, same calls (69%) |
| `rel/rel_dab4.cpp` | `fn_1_DC7C` | 196 | 64.9 | same calls and order, codegen differs around the null test on lbl_34B8 (65%) |
| `rel/rel_dab4.cpp` | `fn_1_DD40` | 344 | 75.0 | same five owner calls, register allocation differs across the E768 pair (75%) |
| `rel/rel_dab4.cpp` | `fn_1_DE98` | 236 | 97.6 | n read as signed short (extsh), codegen order of the four teardown calls differs (98%) |
| `rel/rel_dab4.cpp` | `fn_1_DFC8` | 124 | 96.6 | same calls, key kept as u32 and reloaded from the node; codegen differs (97%) |
| `rel/rel_dab4.cpp` | `fn_1_E044` | 140 | 98.3 | same calls; the empty-stream branch is reordered by the compiler (98%) |
| `rel/rel_e174.cpp` | `fn_1_E174` | 132 | 91.8 | stream step compare kept as signed; compiler orders the E1F8/EF3C tail differently (92%) |
| `rel/rel_e174.cpp` | `fn_1_E1F8` | 328 | 87.3 | two equivalent format branches laid out in another order; the big-buffer test and E34C/E3C4 tail match (87%) |
| `rel/rel_e34c.cpp` | `fn_1_E34C` | 56 | 92.9 | EF18 value is the caller leftover r4 in retail, 0 here (93%) |
| `rel/rel_e4c4.cpp` | `fn_1_E594` | 276 | 67.7 | retail duplicates the 6DD8 call per state with two stack buffers; one shared call with the same arguments (68%) |
| `rel/rel_e4c4.cpp` | `fn_1_E6A8` | 144 | 59.4 | label name selection and buffer offsets laid out differently; same calls and stores (59%) |
| `rel/rel_e768.cpp` | `fn_1_E768` | 128 | 84.7 | base re-read and window computed from owner vtable call; codegen differs around EB38/EB08 (85%) |
| `rel/rel_e768.cpp` | `fn_1_E7E8` | 112 | 99.6 | same owner vtable call and free; register order differs (99.6%) |
| `rel/rel_e870.cpp` | `fn_1_E870` | 360 | 65.9 | record append and overflow checks in C order; same stores and cursor update, codegen differs (66%) |
| `rel/rel_e870.cpp` | `fn_1_E9F4` | 276 | 80.9 | same search and output stores, loop structure differs (81%) |
| `rel/rel_1dfe30.cpp` | `fn_1_1DFE30` | 240 | 68.8 | equivalent, not byte-matched: NULL allocation returns NULL instead of reading low memory; register allocation differs |
| `rel/rel_1dff48.cpp` | `vvAlphaInterpolator_getMetaObject` | 340 | 71.0 | equivalent, not byte-matched: variadic fn80057240 call and refcount ordering are written in C, register allocation differs |
| `rel/rel_1e00f0.cpp` | `fn_1_1E00F0` | 372 | 94.4 | equivalent, not byte-matched: compiler rematerialises lis/addi address constants instead of keeping the base in r31 |
| `rel/rel_1e03a8.cpp` | `fn_1_1E03A8` | 300 | 70.2 | equivalent, not byte-matched: temporaries and register order differ from retail |
| `rel/rel_1e09a0.cpp` | `fn_1_1E09A0` | 300 | 70.2 | equivalent, not byte-matched: same shape as fn_1_1E03A8, temporaries and register order differ |
| `rel/rel_1e0b24.cpp` | `fn_1_1E0B24` | 1140 | 84.9 | equivalent, not byte-matched: push/pop list helpers and register reuse across calls differ from retail |
| `rel/rel_1e052c.cpp` | `fn_1_1E052C` | 752 | 81.6 | equivalent, not byte-matched: push/pop list helpers and channel store order differ in register use |
| `rel/rel_1e052c.cpp` | `fn_1_1E081C` | 180 | 60.3 | equivalent, not byte-matched: s64 return pair built in C |
| `rel/rel_186eb0.cpp` | `fn_1_186EB0` | 68 | 75.2 | operand order of the rodata constant store differs from retail |
| `rel/rel_186eb0.cpp` | `fn_1_186F1C` | 84 | 75.4 | register allocation of the three float copies differs |
| `rel/rel_186eb0.cpp` | `fn_1_186FB8` | 12 | 96.0 | register allocation of the two stores differs |
| `rel/rel_186eb0.cpp` | `fn_1_186FC4` | 12 | 96.0 | register allocation of the two stores differs |
| `rel/rel_186eb0.cpp` | `fn_1_186FD0` | 88 | 50.5 | span computed with 32-bit borrow ops; scheduling differs from retail subfc/subfe |
| `rel/rel_187528.cpp` | `fn_1_187528` | 188 | 89.4 | vtable and holder-release store order differs from retail |
| `rel/rel_1877ac.cpp` | `fn_1_1877AC` | 120 | 50.2 | retail keeps the meta and the table pointer in other registers; the count is reused in a different order |
| `rel/rel_187ab0.cpp` | `fn_1_187AB0` | 204 | 93.7 | cached-global load and field store scheduling differ |
| `rel/rel_187ebc.cpp` | `fn_1_187EBC` | 188 | 89.4 | holder release inlined with a different register order |
| `rel/rel_188148.cpp` | `fn_1_188148` | 224 | 94.3 | field-5 and field-7 lookups scheduled in a different order |
| `rel/rel_1884b4.cpp` | `fn_1_1884B4` | 204 | 93.7 | cached-global load and field store scheduling differ |
| `rel/rel_2ad1e0.cpp` | `fn_1_2AD1E0` | 596 | 57.9 | register allocation and scheduling |
| `rel/rel_2ad1e0.cpp` | `fn_1_2AD434` | 976 | 51.4 | register allocation and scheduling; retail uninitialised w slots written as 0 |
| `rel/rel_2ad1e0.cpp` | `fn_1_2AD804` | 4784 | 38.7 | register allocation, block sharing and scheduling in the MOPP interpreter |
| `rel/rel_13a70c.cpp` | `fn_1_13A790` | 984 | 25.2 | three-axis loop instead of straight-line code; same normalize and slab math, retail scheduling differs |
| `rel/rel_13a70c.cpp` | `fn_1_13AB68` | 332 | 22.9 | retail branch arms per axis with stack spills; same squared slab excess |
| `rel/rel_13a70c.cpp` | `fn_1_13ACB4` | 212 | 29.7 | loop over the three slabs, retail is straight-line with the same tests |
| `rel/rel_13af40.cpp` | `fn_1_13AFBC` | 140 | 98.3 | 98 pct: same length, register and reload order differ from retail |
| `rel/rel_13af40.cpp` | `fn_1_13B048` | 104 | 91.9 | 92 pct: same length, scheduling of the list link stores differs |
| `rel/rel_13af40.cpp` | `fn_1_13B0B0` | 168 | 85.9 | 86 pct: one instruction short; the limit stores are placed after the matrix copy call in our code |
| `rel/rel_13b1e0.cpp` | `fn_1_13B1E0` | 244 | 93.2 | 93 pct: same 61 instructions; the identity/copy/inverse calls are kept, register use differs |
| `rel/rel_17ec08.cpp` | `fn_1_17EC08` | 220 | 99.6 | same instructions; r3/r4 swapped between the bit-array word pointer and the shift count |
| `ig/ig_801aab38.cpp` | `fn_801AAB38` | 436 | 79.2 | retail inlines the mode 0 and mode 1 bodies with their own register use; the shared chan_take helper orders the loads and stores differently |
| `ig/ig_801aadb4.cpp` | `fn_801AAE04` | 408 | 40.9 | retail unrolls the 256-entry free-slot search eight times and inlines the channel reset instead of calling fn_801AAD48, so the instruction stream differs |
| `ig/ig_801aadb4.cpp` | `fn_801AAFEC` | 100 | 92.0 | the retail loads lbl_801EAE64 into a dead register before the lock call; that read is dropped |
| `ig/ig_801ab078.cpp` | `fn_801AB114` | 532 | 32.1 | retail unrolls the seven-digit fold and the record loop; the C fold is a loop, so the instruction stream differs |
| `ig/ig_801ab078.cpp` | `fn_801AB328` | 100 | 59.6 | retail reloads the stored fields between the stores and clamps in a different order; same result, different schedule |
| `ig/ig_801ab3ac.cpp` | `fn_801AB3AC` | 276 | 84.0 | retail schedules the enter and leave guards around the flag store differently; same semantics |
| `ig/ig_801ab3ac.cpp` | `fn_801AB4C0` | 168 | 68.0 | retail clears the ctr words and the 0xB0 pair with separate memsets; the shared mc_clear helper changes the order |
| `ig/ig_801ab3ac.cpp` | `fn_801AB568` | 152 | 86.2 | retail clears the groups in the same order as fn_801AB4C0 without the 0xB0 memset; the shared helper changes the schedule |
| `ig/ig_801ab3ac.cpp` | `fn_801AB600` | 144 | 68.3 | retail repeats the six-pair loop body inline with constant offsets; the shared mc_run helper differs in register use |
| `ig/ig_801ab3ac.cpp` | `fn_801AB690` | 144 | 68.3 | retail repeats the six-pair loop body inline with constant offsets; the shared mc_run helper differs in register use |
| `ig/ig_801ab3ac.cpp` | `fn_801AB720` | 144 | 68.3 | retail repeats the six-pair loop body inline with constant offsets; the shared mc_run helper differs in register use |
| `ig/ig_801ab3ac.cpp` | `fn_801AB7B0` | 144 | 68.3 | retail repeats the six-pair loop body inline with constant offsets; the shared mc_run helper differs in register use |
| `ig/ig_801ab860.cpp` | `fn_801AB860` | 240 | 73.4 | retail stores the two arguments between the enter and leave guards in a different order; same semantics |
| `ig/ig_801ab860.cpp` | `fn_801AB950` | 68 | 72.4 | retail computes the pair address with a shift and an add; the C array index differs in code shape |
| `rel/rel_167960.cpp` | `fn_1_167960` | 140 | 88.0 | vtable slot loads use r4/r5 instead of retail r12 (register choice only; same virtual calls, same stores) |
| `rel/rel_167960.cpp` | `fn_1_1679EC` | 140 | 88.0 | vtable slot loads use r4/r5 instead of retail r12 (register choice only; same virtual calls, same stores) |
| `rel/rel_167a90.cpp` | `fn_1_167AA8` | 424 | 45.7 | retail glob loop and CARD scan are hand-scheduled; the compiled loop keeps different register and branch layout (equivalent: same CARDGetStatus scan, same disc-ID checks, same wildcard result) |
| `rel/rel_167a90.cpp` | `fn_1_167C50` | 132 | 90.2 | branch layout and a spare li r3,0 on the write path (equivalent: same CARDWriteAsync or fn_1_167D2C call and return values) |
| `rel/rel_167a90.cpp` | `fn_1_167CD4` | 88 | 99.5 | add operand order in the clear loop (register choice; same stores) |
| `rel/rel_167a90.cpp` | `fn_1_167D2C` | 2540 | 64.3 | 2540-byte CARD state machine rebuilt from the retail asm with m2c guidance; block layout and register use differ (equivalent: same states, same vtable slots, same CARD calls) |
| `rel/rel_14445c.cpp` | `fn_1_14445C` | 248 | 99.2 | buffer and status registers swapped (r30/r31), same calls and error codes |
| `rel/rel_14445c.cpp` | `fn_1_144554` | 476 | 85.9 | register allocation and block order differ; both tree calls and error paths are the same |
| `rel/rel_14445c.cpp` | `fn_1_144760` | 392 | 81.3 | flush_run helper order and register use differ; same arithmetic and checksum call |
| `rel/rel_144910.cpp` | `fn_1_144910` | 52 | 63.7 | compiler keeps a stack frame the retail leaf does not; same free call |
| `rel/rel_144b44.cpp` | `fn_1_144B44` | 76 | 96.8 | register use and frame layout differ; same call sequence and return value |
| `rel/rel_144b98.cpp` | `fn_1_144BDC` | 152 | 54.5 | branch layout and the discarded second fn_8003D81C result differ; same calls and return values |
| `rel/rel_144cc4.cpp` | `fn_1_144CC4` | 128 | 69.5 | argument register reuse differs; same two slot calls and the separator append |
| `rel/rel_144d74.cpp` | `fn_1_144D74` | 432 | 72.2 | loop and branch layout differ; same vtable calls, flag handling and sums |
| `rel/rel_144d74.cpp` | `fn_1_144F24` | 84 | 88.5 | register allocation differs; same two slot calls |
| `rel/rel_144d74.cpp` | `fn_1_144F78` | 188 | 72.1 | release order and register use differ; same calls and state updates |
| `rel/rel_145170.cpp` | `fn_1_145170` | 48 | 99.2 | one-slot forwarder, the frame differs by a few bytes of prologue; same call |
| `rel/rel_145170.cpp` | `fn_1_1451A0` | 48 | 99.2 | one-slot forwarder, prologue differs; same call |
| `rel/rel_145170.cpp` | `fn_1_1451D0` | 48 | 99.2 | one-slot forwarder, prologue differs; same call |
| `rel/rel_145170.cpp` | `fn_1_145200` | 48 | 99.2 | one-slot forwarder, prologue differs; same call |
| `rel/rel_145170.cpp` | `fn_1_145230` | 148 | 92.0 | loop rotation and the strcpy argument registers differ; same replacement |
| `rel/rel_145170.cpp` | `fn_1_1452C4` | 48 | 99.2 | one-slot forwarder, prologue differs; same call |
| `rel/rel_145170.cpp` | `fn_1_1452F4` | 172 | 87.8 | the strlen and fmt call order is kept; register use differs |
| `rel/rel_145170.cpp` | `fn_1_1453A0` | 56 | 99.3 | prologue differs; same counter reset and call |
| `rel/rel_145170.cpp` | `fn_1_1453D8` | 56 | 99.3 | prologue differs; same counter reset and call |
| `rel/rel_145170.cpp` | `fn_1_145410` | 84 | 87.0 | register use differs; same counter update and call |
| `rel/rel_145170.cpp` | `fn_1_145464` | 84 | 87.0 | register use differs; same counter update and call |
| `rel/rel_145170.cpp` | `fn_1_1454B8` | 112 | 99.3 | register use differs; same calls and stores |
| `cri/cri_801a15a4.cpp` | `fn_801A15A4` | 144 | 84.2 | vtable call results kept in different registers than retail (r29/r30, r3/r4 swaps), same semantics |
| `cri/cri_801a1644.cpp` | `fn_801A1660` | 124 | 58.9 | pending-word scan is the shared stmPump helper, so the loop layout differs |
| `cri/cri_801a1644.cpp` | `adxstmf_stat_exec` | 536 | 83.0 | slot state machine written with shared helpers; branch and temporary layout differs |
| `cri/cri_801a1644.cpp` | `fn_801A18F4` | 1016 | 87.7 | read pump written as early returns; branch order and temporaries differ |
| `cri/cri_801a1644.cpp` | `fn_801A1CEC` | 72 | 26.7 | negative-size branch uses C division for the sector count (same value as the retail shift and round sequence) |
| `cri/cri_801a1644.cpp` | `fn_801A1D40` | 300 | 82.6 | stop, reset and end sequence folded into helpers |
| `cri/cri_801a1644.cpp` | `fn_801A1EDC` | 136 | 75.9 | start code shared with fn_801A1F64 through stmStart |
| `cri/cri_801a1644.cpp` | `fn_801A1F64` | 132 | 39.8 | start code shared with fn_801A1EDC through stmStart with limit 0xFFFF |
| `cri/cri_801a1644.cpp` | `fn_801A1FE8` | 28 | 41.4 | null-file test written as an early return |
| `cri/cri_801a1644.cpp` | `fn_801A2004` | 80 | 53.5 | clamp sector count via C division (same value as the retail shift and round sequence) |
| `cri/cri_801a2060.cpp` | `fn_801A2060` | 508 | 81.1 | stop sequence written with shared helpers (stmReset, stmEnd, stmTail, stmPump); branch layout differs |
| `cri/cri_801a2060.cpp` | `fn_801A22F0` | 188 | 83.7 | open loop uses the shared stmPump helper; register layout differs |
| `rel/rel_1782e0.cpp` | `fn_1_1782E0` | 176 | 99.5 | same calls and offsets; mwcc picks r5/r12 for the vtable load differently (4 register swaps, 99.5 %) |
| `rel/rel_1783d0.cpp` | `fn_1_1783D0` | 332 | 8.4 | retail copies the word in byte-chunked shifts and masks, C copies bit by bit; same bytes and pos update (8.4 %) |
| `rel/rel_1783d0.cpp` | `fn_1_17851C` | 672 | 29.9 | same two reads and compare; retail chunks each read with shifts and masks, C reads bit by bit; the first read is zeroed here, retail leaves it unread when skipped (29.9 %) |
| `rel/rel_177758.cpp` | `fn_1_177758` | 324 | 10.4 | retail copies 32 bits in byte-chunked shifts, C copies bit by bit; same bytes and pos (10.4 %) |
| `rel/rel_177758.cpp` | `fn_1_1778AC` | 636 | 31.6 | same as fn_1_177758 for two words at +4 and +0x18 (31.6 %) |
| `rel/rel_177758.cpp` | `fn_1_177B28` | 400 | 20.6 | 512-bit read and fn_1_178244 call; retail unrolls the bit copy, C is bit by bit, stack block zeroed (20.6 %) |
| `rel/rel_177758.cpp` | `fn_1_177CB8` | 192 | 69.2 | same keygen flow (p, q, phi, n, gcd with e=3, d=phi-Y); register and branch layout differ (69.2 %) |
| `rel/rel_177758.cpp` | `fn_1_177D78` | 172 | 74.4 | same prime search and five Miller-Rabin rounds; register allocation and loop shape differ (74.4 %) |
| `rel/rel_177758.cpp` | `fn_1_177E24` | 164 | 81.9 | same 16-bit RNG chunks and mask; register allocation differs (81.9 %) |
| `rel/rel_177758.cpp` | `fn_1_177EC8` | 580 | 31.8 | same binary extended gcd state machine with the xor-swaps as temporaries; retail keeps the state in memory and registers (31.8 %) |
| `rel/rel_177758.cpp` | `fn_1_178154` | 240 | 68.0 | same Miller-Rabin logic with u32 products as retail; loop shape differs (68.0 %) |
| `rel/rel_177758.cpp` | `fn_1_178244` | 108 | 62.6 | same modular exponentiation per byte; words read big-endian; register allocation differs (62.6 %) |
| `rel/rel_4fe94.cpp` | `fn_1_4FE94` | 140 | 96.7 | dead zeroing store at +0x2C and a register choice differ |
| `rel/rel_4fe94.cpp` | `fn_1_4FF20` | 184 | 98.3 | loop register allocation (r27/r29 swapped), same calls |
| `rel/rel_4fe94.cpp` | `fn_1_4FFD8` | 128 | 70.0 | retail keeps self+idx*4 in r30 and loads +4 from it; C takes &a[idx] |
| `rel/rel_4fe94.cpp` | `fn_1_50058` | 108 | 90.7 | register and schedule differences only |
| `rel/rel_4fe94.cpp` | `fn_1_500C4` | 288 | 55.8 | two-phase slot search: retail loop shape (bdnz, r28 index) differs |
| `rel/rel_4fe94.cpp` | `fn_1_50238` | 1612 | 94.4 | retail CSEs the data addresses in different order (0x20c/0x1f0 addi) and one extra insn |
| `rel/rel_4f518.cpp` | `fn_1_4F518` | 364 | 40.1 | retail copies bits through a byte buffer and byte-swaps; C uses a per-bit loop |
| `rel/rel_4f844.cpp` | `fn_1_4F844` | 1260 | 34.0 | retail bit copy is chunked per byte with a 4-byte swap and aligned fast path; C uses per-bit reads |
| `rel/rel_4fdf0.cpp` | `fn_1_4FDF0` | 108 | 45.9 | retail reads the flag with lbz and branches to two stores; C merges them into one or/andc |
| `cri/cri_801ccfb4.cpp` | `fn_801CD008` | 148 | 80.4 | lock and vtable call ordering and register copies differ; same calls |
| `cri/cri_801ccfb4.cpp` | `fn_801CD09C` | 16 | 68.8 | mwcc folds idx*0x74+0x1174 into addi and lwzx; same load |
| `cri/cri_801ccfb4.cpp` | `fn_801CD0AC` | 16 | 68.8 | mwcc folds idx*0x74+0x115C into addi and lwzx; same load |
| `cri/cri_801ccfb4.cpp` | `fn_801CD0BC` | 92 | 57.1 | register copies of the arguments differ; same stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD118` | 100 | 60.6 | register copies and read order differ; same loads and stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD17C` | 588 | 88.1 | flag li 0/1 and the branch layout around the m1c calls differ; same vtable calls and stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD3C8` | 316 | 87.1 | branch layout and register copies differ; same calls and stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD504` | 364 | 84.6 | shared range_get body with a mode argument; zeroing and scheduling differ; same calls |
| `cri/cri_801ccfb4.cpp` | `fn_801CD670` | 364 | 84.6 | shared range_get body with a mode argument; zeroing and scheduling differ; same calls |
| `cri/cri_801ccfb4.cpp` | `fn_801CD7DC` | 52 | 66.3 | four word copy folded to other addressing; same loads and stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD810` | 52 | 64.6 | four word copy folded to other addressing; same loads and stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD844` | 440 | 75.0 | cfg copy and zeroing scheduled differently; same stores |
| `cri/cri_801ccfb4.cpp` | `fn_801CD9FC` | 204 | 86.1 | three vtable Destroy blocks; mwcc orders the li and cmpwi differently |
| `cri/cri_801ccfb4.cpp` | `fn_801CDAC8` | 1632 | 40.2 | stores and table clears are in source order, mwcc schedules the li/addi constants differently; same calls and stores |
| `ig/ig_80041cc4.cpp` | `fn_80041D10` | 212 | 95.2 | register allocation (r28/r29 and r4/r6 swaps) and the chunk reload order differ |
| `ig/ig_80041cc4.cpp` | `fn_80041DE4` | 612 | 79.1 | stack frame is 48 bytes in retail (ours 32), result temporaries and the release/branch layout differ |
| `ig/ig_80041cc4.cpp` | `fn_80042048` | 928 | 81.9 | loop body branch layout and slot-pointer register allocation differ |
| `ig/ig_80041cc4.cpp` | `fn_80042410` | 200 | 90.0 | register allocation of the cursor arithmetic differs |
| `ig/ig_80041cc4.cpp` | `fn_800424D8` | 96 | 99.6 | register allocation (r5/r12) differs |
| `ig/ig_80041cc4.cpp` | `fn_80042538` | 504 | 90.8 | register allocation and the name-table loop layout differ |
| `ig/ig_80041cc4.cpp` | `fn_80042838` | 888 | 84.9 | stack frame and branch layout differ; the literal 0x10 stored for an unmatched name is kept as in retail |
| `rel/rel_8908c.cpp` | `fn_1_8908C` | 124 | 86.1 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_891a0.cpp` | `fn_1_891A0` | 284 | 24.9 | retail calls fn_1_8931C directly; ours calls fn_1_8913C, which calls it and returns the same index |
| `rel/rel_892bc.cpp` | `fn_1_892BC` | 96 | 53.7 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_8931c.cpp` | `fn_1_8931C` | 96 | 53.7 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_8937c.cpp` | `fn_1_8937C` | 28 | 80.7 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_893c8.cpp` | `fn_1_893C8` | 84 | 77.1 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_894e4.cpp` | `fn_1_894E4` | 176 | 97.3 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_8959c.cpp` | `fn_1_8959C` | 420 | 36.5 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89740.cpp` | `fn_1_89740` | 48 | 99.2 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_897e8.cpp` | `fn_1_897E8` | 84 | 77.1 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89910.cpp` | `fn_1_89910` | 268 | 95.4 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89a1c.cpp` | `fn_1_89A1C` | 132 | 63.6 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89aa0.cpp` | `fn_1_89AA0` | 84 | 38.8 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89af4.cpp` | `fn_1_89AF4` | 180 | 99.3 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89ba8.cpp` | `fn_1_89BA8` | 160 | 69.6 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89c84.cpp` | `fn_1_89C84` | 84 | 77.1 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89dc0.cpp` | `fn_1_89DC0` | 168 | 94.5 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89e68.cpp` | `fn_1_89E68` | 104 | 87.3 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89ed0.cpp` | `fn_1_89ED0` | 112 | 83.4 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_89f7c.cpp` | `fn_1_89F7C` | 84 | 77.1 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_8a0a4.cpp` | `fn_1_8A0A4` | 344 | 54.0 | mwcc schedule and register use differ from retail; same calls, offsets and results |
| `rel/rel_1bf8b8.cpp` | `fn_1_1BF8B8` | 72 | 87.5 | same vtable dispatch; mwcc loads msg+8 after lis and uses r5 where retail uses r12 |
| `rel/rel_1bf924.cpp` | `fn_1_1BF924` | 676 | 61.8 | same calls and refcount sequence in retail order; mwcc register allocation and scheduling differ |
| `rel/rel_1bf924.cpp` | `fn_1_1BFBC8` | 112 | 73.2 | same list call with refcount pair; register allocation differs |
| `rel/rel_1bf924.cpp` | `fn_1_1BFC38` | 112 | 73.2 | same list call with refcount pair; register allocation differs |
| `rel/rel_1bf924.cpp` | `fn_1_1BFCA8` | 512 | 68.8 | same 4-slot scan; loop shape and register allocation differ |
| `rel/rel_1bfecc.cpp` | `fn_1_1BFECC` | 640 | 77.3 | same calls and refcount-free memset; r3 after the void fn_80112E94 is modelled as r18, register allocation differs |
| `rel/rel_1bfecc.cpp` | `fn_1_1C014C` | 72 | 81.9 | same linear search; loop shape and register allocation differ |
| `rel/rel_1bfecc.cpp` | `fn_1_1C02C0` | 192 | 69.8 | same vtable slot 0x78 call; the dead index search is dropped; register allocation differs |
| `rel/rel_1bfecc.cpp` | `fn_1_1C0380` | 268 | 77.2 | same vtable call and tail; the dead index search is dropped; register allocation differs |
| `rel/rel_1bfecc.cpp` | `fn_1_1C048C` | 264 | 79.4 | same rect hookup; float pair order and register allocation differ |
| `rel/rel_1bfecc.cpp` | `fn_1_1C0594` | 3148 | 52.0 | same slot acquisitions, calls and refcounts in retail order; the global at lbl_502AC is read once; register allocation and scheduling differ |
| `rel/rel_22d8e0.cpp` | `fn_1_22D8E0` | 920 | 71.6 | retail inlines frsqrte Newton sqrt (frsp round trip), sqrtf from fake_tgmath differs in shape; loop register allocation and the saved-register set differ |
| `rel/rel_22dd48.cpp` | `vvOcclusionAttr_getMetaObject` | 332 | 88.1 | same calls and data, but mwcc reuses r4 and r9 across the fn_80057240 call (register allocation), 88 % |
| `rel/rel_22dee8.cpp` | `fn_1_22DEE8` | 272 | 89.4 | same call sequence; retail keeps the index and field pointer in other saved registers, so the register allocation differs, 89 % |
| `rel/rel_22e12c.cpp` | `fn_1_22E12C` | 332 | 91.9 | same shape as vvOcclusionAttr_getMetaObject; register allocation of the once-flag block and of the argument setup differs, 92 % |
| `rel/rel_22e2cc.cpp` | `fn_1_22E2CC` | 120 | 50.2 | same three calls; retail keeps the object, descriptor and index in r29 to r31 and mwcc uses other registers with an extra address computation, 50 % |
| `rel/rel_22e42c.cpp` | `vvOcclusionGamecubeBeginAttr_getMetaObject` | 324 | 91.9 | same shape; register allocation of the once-flag block and argument setup differs, 92 % |
| `rel/rel_22e5c4.cpp` | `fn_1_22E5C4` | 240 | 83.2 | retail reads the layout word before its null test and reads low memory on a null allocation (not reproduced, returns 0); the vtable stores are compiled in a different order, 83 % |
| `rel/rel_22e6dc.cpp` | `vvOcclusionGamecubeAttr_getMetaObject` | 332 | 91.9 | same shape; register allocation of the once-flag block and argument setup differs, 92 % |
| `rel/rel_22e868.cpp` | `fn_1_22E868` | 124 | 84.5 | same flag test, virtual call and float return; register use in the flag test differs, 84 % |
| `rel/rel_22e904.cpp` | `fn_1_22E904` | 96 | 99.6 | 99.6 percent, one register swapped in the virtual call setup |
| `rel/rel_22e904.cpp` | `fn_1_22E964` | 348 | 73.7 | loop and reference counting are equivalent; register allocation and block layout differ, 74 percent |
| `sdk/sdk_80086020.cpp` | `ResetProc` | 72 | 96.7 | retail schedules the lis/addi table address before the mulli; compiled order differs by one pair |
| `sdk/sdk_80086020.cpp` | `SIResetSteeringAsync` | 180 | 84.9 | register assignment around the callback null check (retail reuses r31 for the callback) |
| `sdk/sdk_80086020.cpp` | `__SISteeringHandler` | 240 | 98.8 | register choice for the saved OSContext and the callback loads |
| `sdk/sdk_80086020.cpp` | `TypeAndStatusCallback` | 284 | 99.1 | register choice for the saved current context and the callback loads |
| `sdk/sdk_80086020.cpp` | `__SISteeringTransfer` | 116 | 95.2 | r30/r31 swap between the table entry and the interrupt level |
| `sdk/sdk_80086020.cpp` | `__SISteeringEnable` | 104 | 99.0 | retail builds 0x300680 as lis r3,0x30 + addi r4,r3,0x680 (constant split), compiled folds it into one addi |
| `sdk/sdk_80086020.cpp` | `SIReadSteering` | 368 | 88.3 | register assignment (r30/r31 swaps) and one extra move in the status-parse block |
| `sdk/sdk_80086020.cpp` | `SIControlSteering` | 160 | 77.9 | register assignment for the flags and the interrupt level (r30/r31 swaps) |
| `sdk/sdk_80086020.cpp` | `fn_800866C8` | 76 | 51.1 | retail prologue is stwu before mflr with a 16-byte frame, and the second lfs is scheduled before the second mr; compiled uses a 24-byte frame |
| `sdk/sdk_80086020.cpp` | `fn_80086714` | 136 | 51.7 | virtual slots are reached through a cast-based vtable access; the retail call sequence is the same but the prologue frame differs |
| `rel/rel_1c886c.cpp` | `fn_1_1C886C` | 288 | 98.8 | loop keeps the list and index in other registers (r26/r27 swapped), instruction order differs; same calls and stores |
| `rel/rel_1c8a20.cpp` | `fn_1_1C8A20` | 1804 | 84.6 | retail repeats the list build four times with its own locals and register assignment; ours shares one helper for the four passes, same calls, stores and reader close |
| `rel/rel_1c93f0.cpp` | `fn_1_1C93F0` | 528 | 63.2 | register allocation and branch layout differ; the retail dead block after the first null test is not emitted; same calls, refcount releases and order |
| `rel/rel_1c9658.cpp` | `fn_1_1C9658` | 336 | 57.8 | loop shape and register use differ (retail reloads the count per table, scans with a stride register); same lookups, same order and results |
| `rel/rel_1c9658.cpp` | `fn_1_1C97A8` | 84 | 68.1 | retail keeps the result in r31 and branches around it; the compare and strcmp are the same |
| `rel/rel_1c9658.cpp` | `fn_1_1C97FC` | 120 | 55.9 | retail has an unreachable store after its unconditional branch that is not emitted; the float limits, the zero store and the registration call are the same |
| `rel/rel_1c9874.cpp` | `fn_1_1C9874` | 384 | 78.5 | retail reads first+0x14 without a null check (shortcut, guarded here) and register allocation differs; same calls, tag and refcount releases |
| `rel/rel_26e7a4.cpp` | `fn_1_26E7A4` | 264 | 99.8 | every store is in retail order; mwcc swaps two register pairs (r6/r7, r0/r7) |
| `rel/rel_26e7a4.cpp` | `fn_1_26E8AC` | 108 | 96.3 | retail repeats the null test (second beq on the same cr0), mwcc folds it away |
| `rel/rel_26e990.cpp` | `fn_1_26E990` | 100 | 89.4 | twelve float copies, mwcc uses other FPR pairs than the retail lfs f1/f0 interleave |
| `rel/rel_26e990.cpp` | `fn_1_26E9F4` | 120 | 71.0 | same vtable slot call and tail call, mwcc picks other registers and frame |
| `rel/rel_26e990.cpp` | `fn_1_26EA6C` | 2788 | 3.0 | retail three triangle loops are one helper here (tri_contact, tri_step, sweep_hits/list/pairs): same callees and argument order, frame and register allocation differ |
| `rel/rel_26e990.cpp` | `fn_1_26F550` | 224 | 57.4 | same callback test and pair push, branch layout and registers differ |
| `cri/cri_801b0984.cpp` | `fn_801B0984` | 1936 | 1.4 | retail keeps a 64-bit bit window in registers; C reads the PES fields with an MSB-first bit reader (same values, different schedule) |
| `cri/cri_801b0984.cpp` | `fn_801B1114` | 856 | 11.7 | same bit-reader restatement of the system header; padding check kept |
| `cri/cri_801b0984.cpp` | `fn_801B146C` | 596 | 0.0 | same bit-reader restatement of the pack header (always 12 bytes) |
| `cri/cri_801b0984.cpp` | `fn_801B16C0` | 440 | 41.0 | dispatch loop and ctx copy written as plain loops, same stores |
| `cri/cri_801dc750.cpp` | `fn_801DC750` | 396 | 43.5 | record gate, slot search and 12-bit field split use byte loads; retail branch chain differs (same semantics) |
| `cri/cri_801dc750.cpp` | `fn_801DC8DC` | 368 | 45.4 | record gate and slot search same; halfword read done as two byte loads, retail sign-extend/bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DCA4C` | 328 | 46.3 | record gate and slot search same; class test as range compare, retail branch chain differs |
| `cri/cri_801dc750.cpp` | `fn_801DCB94` | 344 | 47.4 | word read done as four byte loads (endian-neutral), retail bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DCCEC` | 328 | 46.2 | record gate and slot search same; class test as range compare, retail branch chain differs |
| `cri/cri_801dc750.cpp` | `fn_801DCE34` | 348 | 49.3 | record gate and slot search same; class test as range compare; extra check on byte 0x19 kept |
| `cri/cri_801dc750.cpp` | `fn_801DCF90` | 328 | 46.2 | record gate and slot search same; class test as range compare, retail branch chain differs |
| `cri/cri_801dc750.cpp` | `fn_801DD0D8` | 152 | 43.1 | word read done as four byte loads (endian-neutral), retail bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DD170` | 152 | 43.1 | word read done as four byte loads (endian-neutral), retail bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DD208` | 152 | 43.1 | word read done as four byte loads (endian-neutral), retail bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DD2A0` | 172 | 47.5 | word read done as four byte loads (endian-neutral), retail bswap chain not reproduced |
| `cri/cri_801dc750.cpp` | `fn_801DD34C` | 136 | 48.8 | gate compiles to a shorter branch chain than retail (same semantics) |
| `cri/cri_801dc750.cpp` | `fn_801DD3D4` | 136 | 48.8 | gate compiles to a shorter branch chain than retail (same semantics) |
| `cri/cri_801dc750.cpp` | `fn_801DD45C` | 136 | 48.8 | gate compiles to a shorter branch chain than retail (same semantics) |
| `cri/cri_801dc750.cpp` | `fn_801DD4E4` | 136 | 48.8 | gate compiles to a shorter branch chain than retail (same semantics) |
| `zlib/zlib_801643a8.cpp` | `fn_80164420` | 128 | 87.5 | inflateEnd: same logic, mwcc orders the zfree call and state store differently (2 insns) |
| `zlib/zlib_801643a8.cpp` | `fn_801644A0` | 384 | 33.7 | inflateInit2_: version byte is the literal ZLIB_VERSION[0] instead of retail lbl_802973A0; inflateReset and the ZALLOC path are inlined, 152 insns vs 96 |
| `zlib/zlib_801643a8.cpp` | `fn_80164620` | 44 | 81.8 | inflateInit_: link-register save and arg moves scheduled differently (wrapper over fn_801644A0) |
| `zlib/zlib_801643a8.cpp` | `inflate` | 1492 | 91.1 | zlib 1.1.3 inflate state machine: error messages are string literals, retail uses lbl_80223060 offsets; codegen of the BLOCKS/CHECK cases differs |
| `zlib/zlib_801643a8.cpp` | `fn_80164C20` | 1360 | 81.9 | huft_build: same zlib 1.1.3 inftrees algorithm as the REL copy fn_1_143FA0; register allocation and subi/addi forms differ |
| `rel/rel_2698a4.cpp` | `fn_1_2698A4` | 1756 | 61.2 | mwcc lays out the flag-selected erase loops and the 3 pointer-loop tails differently than retail (about 61 % instruction alignment); the erase/unlink sequence is the same |
| `rel/rel_269098.cpp` | `fn_1_269098` | 1552 | 49.9 | retail keeps no-op address checks (addic.) and a different branch layout; instruction alignment about 28 % (the vtable stores, owner unlinks and field frees are the same calls in the same order) |
| `rel/rel_274530.cpp` | `fn_1_274530` | 336 | 27.2 | mwcc keeps the copy loop rolled where retail unrolls it 8x, and the no-op destructor walk over the vacated tail is not reproduced |
| `rel/rel_274794.cpp` | `fn_1_274794` | 388 | 64.5 | mwcc keeps the element copy loop rolled where retail unrolls it, and the local swap order differs |
| `rel/rel_274794.cpp` | `fn_1_274918` | 392 | 37.1 | mwcc keeps the 0x80-byte body copy rolled and schedules the field loads differently; the vtable call and the flag -1 match |
| `rel/rel_274794.cpp` | `fn_1_274AA0` | 2776 | 0.0 | mwcc keeps the 0x80-byte element copies rolled where retail unrolls them 8x and the fill and tail loops are compiled in another order |
| `rel/rel_2d809c.cpp` | `fn_1_2D809C` | 864 | 70.7 | retail keeps the global bases in r21-r30 and re-reads the set/facet pointers from registers; C re-derives the global addresses, so the li/addi operands and the register order differ. Same loops, same calls and argument values |
| `rel/rel_2d809c.cpp` | `fn_1_2D83FC` | 396 | 84.9 | register allocation and branch layout differ (84.9 % of bytes); same loops, same calls and flag updates |
| `rel/rel_2d809c.cpp` | `fn_1_2D8588` | 416 | 18.9 | retail keeps the facet pointer and the set bases in registers; C re-derives the global field addresses, so the addi operands differ. Same control flow and calls |
| `rel/rel_2d809c.cpp` | `fn_1_2D8728` | 532 | 79.3 | register allocation differs (79.3 % of bytes); same loops, same calls and the same sum and max updates |
| `rel/rel_2d809c.cpp` | `fn_1_2D893C` | 592 | 77.2 | retail keeps the visit counter address in r30; C reloads it at each use, so the addi operand differs. Same control flow and calls |
| `rel/rel_2d809c.cpp` | `fn_1_2D8B8C` | 716 | 92.2 | register allocation and float spill slots differ (92.2 % of bytes); same loops, same qhull calls and the same accumulators |
| `ig/ig_800ef240.cpp` | `fn_800EF240` | 868 | 95.1 | same logic; register allocation and block layout differ |
| `ig/ig_800ef700.cpp` | `fn_800EF730` | 100 | 64.1 | retail addresses both handles off one bss base; C names each symbol. audit_equiv flags the retail stw as missing: false positive, ours stores the same word with stwu |
| `ig/ig_800efb44.cpp` | `fn_800EFB44` | 340 | 96.2 | retail keeps the string table base in r31; C rematerialises it |
| `rel/rel_1cd754.cpp` | `fn_1_1CD790` | 460 | 99.7 | the clear loops keep the count in a different register, so the order of the 0x38 release and store differs slightly |
| `rel/rel_1cd450.cpp` | `fn_1_1CD450` | 348 | 90.2 | the 4-slot release loop and the 0x8C flag loop are unrolled differently; same calls, offsets and order |
| `rel/rel_1cd178.cpp` | `fn_1_1CD178` | 352 | 88.4 | the strcmp/table loop and the virtual call through the reader are shaped differently (same calls and slots) |
| `rel/rel_1cc97c.cpp` | `fn_1_1CCBD8` | 100 | 89.4 | the vec4 is built in another order and the vtable call is scheduled differently |
| `rel/rel_1cc97c.cpp` | `fn_1_1CCC54` | 180 | 42.6 | mwcc keeps the product in a separate register; fp contraction is off here, but the operand order of the adds still differs |
| `rel/rel_1cc97c.cpp` | `fn_1_1CCD08` | 924 | 71.4 | the record pool push is a helper and the slot loop is shaped differently; same calls, pool indices and offsets |
| `rel/rel_1cc97c.cpp` | `fn_1_1CD0EC` | 140 | 72.7 | the static-constructor store order differs; same vtable slots, float limits and __register_global_object call |
| `rel/rel_21ab94.cpp` | `fn_1_21ABCC` | 684 | 0.0 | mwcc inlines the static emit_node helper (375 insns vs 171 retail); same list walk, vtable slots and merge order |
| `rel/rel_21ab94.cpp` | `fn_1_21AE78` | 328 | 81.6 | register allocation of the r31 chain loop (81.6 percent); same calls and stores |
| `rel/rel_21ab94.cpp` | `fn_1_21AFC0` | 116 | 74.8 | self is forwarded in r3 to fn_8005A8B4 explicitly and the global load is folded into lwz; same calls |
| `rel/rel_21ab94.cpp` | `fn_1_21B034` | 104 | 88.1 | retail keeps the decremented refcount in a register for the mask test, mwcc reloads it (88 percent); same calls and effect |
| `rel/rel_21b16c.cpp` | `fn_1_21B16C` | 484 | 77.4 | retail reuses r28 and r31 in another order (9 register swaps, 77.4 percent); same calls and pool update |
| `rel/rel_21b16c.cpp` | `fn_1_21B3B8` | 1964 | 76.0 | mwcc emits fmadds where the C is a multiply then add, and the normalise tests differ in register use (76 percent); same branches and frame |
| `rel/rel_1ee4a4.cpp` | `fn_1_1EE4A4` | 976 | 66.4 | refcount header release (p-8/p-4) and list walk scheduled in different registers, same calls |
| `rel/rel_1ee4a4.cpp` | `fn_1_1EE874` | 228 | 78.8 | same stores and releases, register allocation differs (r28/r31 swaps) |
| `rel/rel_1ee960.cpp` | `fn_1_1EE960` | 304 | 54.2 | return and vtable-call register schedule differs, same calls and fields |
| `rel/rel_1eeab4.cpp` | `fn_1_1EEAB4` | 48 | 99.2 | register allocation differs, same call and offsets |
| `rel/rel_1eeb38.cpp` | `fn_1_1EEB38` | 172 | 90.0 | loop scheduling and register choice differ, same releases and zeroing |
| `rel/rel_1eebf4.cpp` | `fn_1_1EEBF4` | 180 | 96.7 | register allocation differs in the vtable loop, same calls |
| `rel/rel_1eecb8.cpp` | `fn_1_1EECB8` | 828 | 67.7 | slot clear loop indexes with an induction pointer in retail, here indexed, same stores |
| `rel/rel_1eecb8.cpp` | `fn_1_1EEFF4` | 104 | 88.1 | register allocation differs, same calls |
| `rel/rel_1ef064.cpp` | `fn_1_1EF064` | 428 | 67.4 | branch layout and register allocation differ, same calls and vtable slots |
| `rel/rel_1ef064.cpp` | `fn_1_1EF210` | 416 | 58.8 | register allocation differs, same calls and result test |
| `ig/ig_8014e7e4.cpp` | `fn_8014E7E4` | 76 | 99.5 | vtable pointer kept in r5 not r12 (register allocation) |
| `ig/ig_8014e7e4.cpp` | `fn_8014E830` | 304 | 70.3 | six slot calls scheduled with a different li/register order |
| `ig/ig_8014e7e4.cpp` | `fn_8014E960` | 300 | 82.6 | list release loop and register allocation differ |
| `ig/ig_8014e7e4.cpp` | `fn_8014EA8C` | 260 | 81.6 | flag stores and call setup scheduled differently |
| `ig/ig_8014ebe0.cpp` | `fn_8014EBE0` | 324 | 84.0 | probe vtable stores and destruction chain are scheduled differently |
| `ig/ig_8014eecc.cpp` | `fn_8014EECC` | 244 | 87.0 | meta and field pointer register allocation differs |
| `ig/ig_8014efd0.cpp` | `fn_8014EFD0` | 268 | 35.8 | search and append loop layout differs |
| `ig/ig_8014efd0.cpp` | `fn_8014F0DC` | 216 | 65.9 | search loop layout differs |
| `ig/ig_8014efd0.cpp` | `fn_8014F1B4` | 136 | 99.7 | loop register use differs around the slot 0x54 call |
| `ig/ig_8014efd0.cpp` | `fn_8014F23C` | 112 | 89.1 | loop register use differs |
| `ig/ig_8014f2bc.cpp` | `fn_8014F2BC` | 188 | 85.1 | probe stores scheduled differently |
| `ig/ig_8014f510.cpp` | `fn_8014F510` | 204 | 76.7 | meta pointer register allocation differs |
| `ig/ig_8014f510.cpp` | `fn_8014F5DC` | 244 | 79.8 | probe vtable stores scheduled differently |
| `ig/ig_8014f8e8.cpp` | `fn_8014F8E8` | 396 | 76.7 | float register use for the six vec builds differs |
| `ig/ig_8014fa74.cpp` | `fn_8014FA74` | 228 | 88.8 | flag and vec setup scheduled differently |
| `ig/ig_80140ab8.cpp` | `fn_80140AB8` | 140 | 71.1 | retail keeps the data pointer in r31 and orders the loads differently (71 percent best); field registration is the same |
| `ig/ig_80140d98.cpp` | `fn_80140D98` | 140 | 71.1 | same register-order difference as fn_80140AB8 |
| `ig/ig_80140e28.cpp` | `fn_80140E28` | 80 | 48.5 | retail dead store after the unconditional branch is dropped; the store and register call match semantically |
| `ig/ig_801414a4.cpp` | `fn_801414A4` | 284 | 61.7 | retail reads the field through a null object when new fails (garbage); the C returns 0 there, and the vtable store order differs |
| `ig/ig_80140e98.cpp` | `fn_80140EA8` | 44 | 80.0 | retail branchless select differs in the compare (srawi/andc) form |
| `ig/ig_80140e98.cpp` | `fn_80140F28` | 196 | 85.0 | loop shape and the vertex-block index differ from retail register use (85 percent) |
| `ig/ig_80140e98.cpp` | `fn_80140FEC` | 180 | 92.0 | same layout as fn_80140F28 with a u16 string; register use differs (92 percent) |
| `ig/ig_80140e98.cpp` | `fn_801410A0` | 692 | 24.7 | vtable call sequence is right (6 positions, 6 uv pairs) but float temporaries and their stack slots are arranged differently (25 percent) |
| `ig/ig_80140e98.cpp` | `fn_80141354` | 56 | 99.7 | retail frame is 48 bytes (key and function pointer temporaries); the body is the same (99.7 percent) |
| `ig/ig_80140e98.cpp` | `fn_8014138C` | 264 | 67.8 | ref-release tail and list relink order match, register allocation differs (68 percent) |
| `ig/ig_8014180c.cpp` | `fn_8014180C` | 1328 | 69.0 | six add-named blocks match in order and flags; retail reloads the pool and the name per block with extra temporaries (69 percent) |
| `rel/rel_19c58c.cpp` | `fn_1_19C58C` | 120 | 50.2 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19c7e0.cpp` | `fn_1_19C7E0` | 332 | 84.3 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19c980.cpp` | `fn_1_19C980` | 120 | 50.2 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19cbd4.cpp` | `fn_1_19CBD4` | 332 | 84.3 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19cd74.cpp` | `fn_1_19CD74` | 120 | 50.2 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19cfc8.cpp` | `fn_1_19CFC8` | 332 | 84.3 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d168.cpp` | `fn_1_19D168` | 120 | 50.2 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d3bc.cpp` | `fn_1_19D3BC` | 332 | 84.3 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d55c.cpp` | `fn_1_19D55C` | 120 | 50.2 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d614.cpp` | `fn_1_19D614` | 268 | 89.4 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d7bc.cpp` | `fn_1_19D7BC` | 324 | 83.9 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19d9a4.cpp` | `fn_1_19D9A4` | 452 | 89.4 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19db90.cpp` | `fn_1_19DB90` | 340 | 84.7 | register allocation and instruction order differ; same calls, arguments and stores |
| `rel/rel_19dd48.cpp` | `fn_1_19DD48` | 344 | 96.3 | register allocation and instruction order differ; same calls, arguments and stores |
| `ig/ig_8003d11c.cpp` | `fn_8003D264` | 208 | 98.0 | retail keeps one extra register move around the current-thread call |
| `ig/ig_8003d6d4.cpp` | `fn_8003D6D4` | 204 | 63.6 | retail keeps the data block base in a saved register; register allocation and prologue differ |
| `auto/tu_1a0b04.cpp` | `fn_1_1A0B04` | 436 | 58.5 | same calls and branch structure as retail, register allocation and frame differ |
| `auto/tu_1a0b04.cpp` | `fn_1_1A0CB8` | 112 | 64.8 | same calls and dispatch shape, register allocation and frame differ |
| `auto/tu_1a0d2c.cpp` | `fn_1_1A0D2C` | 48 | 77.5 | same strcmp call, register allocation differs |
| `auto/tu_1a0d2c.cpp` | `fn_1_1A0D5C` | 440 | 57.1 | same calls and branch structure, sscanf argument order and packing as retail, register allocation and frame differ |
| `auto/tu_1a0f44.cpp` | `fn_1_1A0F44` | 928 | 21.5 | same switch targets, vtable stores and release calls, the null checks and the type range test are compiled differently |
| `auto/tu_1a13f0.cpp` | `fn_1_1A13F0` | 700 | 69.0 | same alloc calls, vtable stores, kind switch and visitor slot, the payload copies are ordered differently, register allocation differs |
| `auto/tu_1a13f0.cpp` | `fn_1_1A16AC` | 300 | 53.4 | same comparator slot and append copy, the vtable slot load and the boolean are compiled differently |
| `auto/tu_1a1810.cpp` | `fn_1_1A1810` | 992 | 61.1 | same case bodies in retail address order with the same calls and refcount ops, the rule search and the kind tests are compiled differently |
| `ig/ig_8016a3a0.cpp` | `fn_8016A3F4` | 92 | 48.4 | loop registers differ (retail keeps the items pointer in r5 and counts with bdnz; mwcc allocates r0/r4 differently) |
| `ig/ig_80169d30.cpp` | `fn_80169D30` | 48 | 81.9 | register allocation differs (mwcc keeps the object in r4, retail reuses r3 and r12); same calls |
| `ig/ig_80169f50.cpp` | `fn_80169F50` | 188 | 95.7 | order of the release test and the vtable store in the destructor branch (same calls, same stores) |
| `ig/ig_8016a4dc.cpp` | `fn_8016A4DC` | 252 | 93.7 | register allocation in the release branch (same calls and stores) |
| `ig/ig_8016a734.cpp` | `fn_8016A734` | 288 | 95.6 | mwcc reloads the default-value global for the stores instead of keeping it in a register (same values) |
| `ig/ig_8016a864.cpp` | `fn_8016A864` | 496 | 52.0 | the float loads are scheduled in a different order (retail interleaves lfs with the stores); the 0x280-byte block holds the same values at the same offsets |
| `ig/ig_8016aa54.cpp` | `fn_8016AA54` | 1652 | 55.2 | register order of the field loop (retail keeps the meta and the table in r28 and r29 across calls); same calls and arguments, guards on the constant name addresses dropped |
| `ig/ig_80069c44.cpp` | `fn_80069C44` | 96 | 86.6 | caller r4 passed through; register numbering differs (r3 vs r5 for the held pointer) |
| `ig/ig_8006a100.cpp` | `fn_8006A100` | 204 | 60.8 | temp object: the default-slot read and the null return are ordered differently, and the register numbering differs; null allocation returns 0 instead of a read at the slot offset |
| `ig/ig_8006a32c.cpp` | `fn_8006A32C` | 380 | 74.8 | the two field-list searches are a helper here, retail inlines them as CTR loops (+10 instructions); register numbering differs |
| `ig/ig_8006a894.cpp` | `fn_8006A894` | 188 | 43.5 | retail keeps the name in r6 and selects the default per branch with a different block layout; register numbering differs |
| `sdk/sdk_8019145c.cpp` | `__GXSetTmemConfig` | 576 | 99.3 | switch branch layout and constant building differ; values match the retail BP writes |
| `sdk/sdk_8019145c.cpp` | `fn_8019169C` | 156 | 92.8 | field inserts in a different order; the retail addi for tev+0x10 is scheduled early, the BP word is packed with rlwimi |
| `sdk/sdk_8019145c.cpp` | `fn_80191738` | 352 | 19.2 | float-to-int temporaries and register choice differ (retail spills via 0x6C..0x74 stack slots in a fixed order) |
| `rel/rel_2eb680.cpp` | `fn_1_2EB680` | 788 | 22.1 | straight-line stores in retail order; mwcc register allocation and scheduling differ, not byte-matching |
| `rel/rel_2eb680.cpp` | `fn_1_2EB994` | 1140 | 13.6 | straight-line stores in retail order; mwcc register allocation and scheduling differ, not byte-matching |
| `rel/rel_2eb680.cpp` | `fn_1_2EBE08` | 684 | 15.9 | straight-line stores in retail order; mwcc register allocation and scheduling differ, not byte-matching |
| `rel/rel_2eb680.cpp` | `fn_1_2EC0B4` | 520 | 8.4 | straight-line stores in retail order; mwcc register allocation and scheduling differ, not byte-matching |
| `rel/rel_2eb680.cpp` | `fn_1_2EC2BC` | 936 | 9.8 | straight-line stores in retail order; mwcc register allocation and scheduling differ, not byte-matching |
| `rel/rel_1b1714.cpp` | `fn_1_1B1714` | 412 | 99.4 | mwcc emits rlwinm with a byte mask for the flag store where retail uses srwi; three compare forms tried, none matched |
| `rel/rel_1b1714.cpp` | `fn_1_1B196C` | 148 | 88.8 | the .tga/.png cut branches are laid out differently from retail (extra compare blocks), not chased |
| `rel/rel_1b1ac4.cpp` | `fn_1_1B1AC4` | 320 | 78.8 | the switch on the record kind is ordered differently (retail tests 6 then the 2/10 arms) and the 0x1040 buffer block is scheduled apart; not chased |
| `rel/rel_1b1ac4.cpp` | `fn_1_1B1C04` | 116 | 91.4 | the cache store and the p==NULL path are merged differently by mwcc than retail; not chased |
| `ig/ig_8014fb58.cpp` | `fn_8014FB58` | 96 | 73.0 | loop codegen differs (register choice and vcall order), same calls and arguments |
| `ig/ig_8014fc08.cpp` | `fn_8014FC08` | 324 | 90.1 | loop-free factory: same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_8014ffb0.cpp` | `fn_8014FFB0` | 184 | 94.0 | loop-free factory: same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_8014ffb0.cpp` | `fn_80150068` | 148 | 91.1 | loop-free factory: same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_8014ffb0.cpp` | `fn_801500FC` | 56 | 41.8 | loop-free factory: same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_801502dc.cpp` | `fn_801502DC` | 192 | 77.4 | same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_80150624.cpp` | `fn_80150624` | 400 | 83.8 | same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_80150994.cpp` | `fn_80150994` | 216 | 90.6 | same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_801512f0.cpp` | `fn_801512F0` | 488 | 86.0 | same calls, vtable stores and release order; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150BFC` | 120 | 50.2 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150C74` | 40 | 84.7 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150C9C` | 432 | 77.9 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150E4C` | 208 | 82.8 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150F1C` | 176 | 0.0 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150FCC` | 44 | 0.0 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80150FF8` | 140 | 56.3 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80151084` | 256 | 67.3 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80151184` | 144 | 74.9 | same calls, loops and message tags; register and stack-slot allocation differ |
| `ig/ig_80150bfc.cpp` | `fn_80151214` | 92 | 43.8 | same calls, loops and message tags; register and stack-slot allocation differ |
| `rel/rel_31d00.cpp` | `fn_1_31D00` | 60 | 86.0 | li r6,7 and the stores to +4 are scheduled differently (12 of 16 insns exact, same stores and values) |
| `rel/rel_31da8.cpp` | `fn_1_31DA8` | 4752 | 29.3 | retail inlines a generic n-bit copy loop through a byte-swapped stack word (1188 insns); ours is a per-bit read helper (464 insns), same bit order, positions, field offsets and call sequence |
| `ig/ig_80042bb0.cpp` | `fn_80042BB0` | 508 | 31.6 | vtable calls go through VFN casts and the list walk is a helper, retail inlines it; not byte-matched |
| `ig/ig_80042bb0.cpp` | `fn_80042DAC` | 368 | 26.7 | same walk shape as fn_80042BB0 with the inverted match test |
| `ig/ig_80042bb0.cpp` | `fn_80042F48` | 320 | 99.9 | retail double release of +0xA8 kept, release helper shape differs |
| `ig/ig_80042bb0.cpp` | `fn_80043088` | 232 | 77.7 | table walk through VFN 0x5C, release order matches, frame differs |
| `ig/ig_80042bb0.cpp` | `fn_80043170` | 284 | 77.2 | handler calls and chunk slot swap match, register allocation differs |
| `ig/ig_80042bb0.cpp` | `fn_8004328C` | 948 | 55.2 | large header and name rebuild, stack temps and pool init shape differ |
| `ig/ig_80042bb0.cpp` | `fn_80043684` | 148 | 70.0 | flag loop, vslot 0x74 call; loop scheduling differs |
| `ig/ig_80042bb0.cpp` | `fn_80043718` | 120 | 82.8 | vslot 0x78 loop; loop scheduling differs |
| `ig/ig_80042bb0.cpp` | `igIGBFile::readFile` | 1156 | 0.0 | STEP macro and member form; retail order kept, frame and register use differ |
| `cri/cri_801db820.cpp` | `fn_801DB820` | 128 | 99.1 | register assignment only (arg words in r7/r8 swapped); same 64-bit product and __div2i |
| `cri/cri_801db918.cpp` | `fn_801DB918` | 464 | 45.2 | only non-zero stores (memset covers the zeros), the 0x19c counter net 0 dropped, name copy as a byte loop |
| `cri/cri_801db918.cpp` | `fn_801DBAE8` | 404 | 58.8 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DBC7C` | 404 | 58.8 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DBE10` | 384 | 56.6 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DBF90` | 388 | 57.1 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DC114` | 388 | 57.1 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DC298` | 384 | 56.6 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DC418` | 384 | 56.6 | gate, 13-slot walk and E0 category moved into a helper; same branches and result, different layout |
| `cri/cri_801db918.cpp` | `fn_801DC598` | 440 | 53.4 | rate table as an if-chain instead of the retail jump table (its .rodata is not in splits); same values |
| `rel/rel_2bd100.cpp` | `fn_1_2BD100` | 284 | 71.4 | qh_getcenter written from the field semantics; retail codegen (register allocation, float-to-int tricks) differs |
| `rel/rel_2bd100.cpp` | `fn_1_2BD21C` | 364 | 44.3 | dot product with RANDOMdist jitter; retail uses different load scheduling and a 2^52 conversion, C casts used instead |
| `rel/rel_2bd100.cpp` | `fn_1_2BD388` | 804 | 59.4 | qh_gausselem; pivot swap and elimination loop same, instruction order and addressing differ |
| `rel/rel_2bd100.cpp` | `fn_1_2BD6AC` | 736 | 38.5 | qh_backnormal; same back substitution, retail register and loop shape differs |
| `rel/rel_2bd100.cpp` | `fn_1_2BD98C` | 1032 | 69.0 | qh_findbestnew; control flow matches, retail constants and branch layout differ |
| `rel/rel_2bd100.cpp` | `fn_1_2BDD94` | 912 | 62.5 | neighbour search helper; control flow matches, set-update addressing differs |
| `runtime/runtime_8007b74c.cpp` | `__sformatter` | 2476 | 26.1 | equivalent C: same scanf state machine and side effects, but register allocation, branch layout and the order of the conversion compares differ |
| `runtime/runtime_8007b74c.cpp` | `fn_8007C0F8` | 1352 | 32.8 | equivalent C spec parser: same jump-table groups and char-set construction, the default spec is a literal instead of the lbl_801E6790 copy, switch order differs |
| `rel/rel_1c76d4.cpp` | `fn_1_1C76D4` | 676 | 86.0 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `rel/rel_1c76d4.cpp` | `fn_1_1C7978` | 244 | 94.1 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `rel/rel_1c76d4.cpp` | `fn_1_1C7A6C` | 96 | 99.2 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `rel/rel_1c76d4.cpp` | `fn_1_1C7ACC` | 96 | 99.2 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `rel/rel_1c76d4.cpp` | `fn_1_1C7BA8` | 228 | 93.7 | retail reads lbl_1_data_2643C x4 through a different base; ours uses the named accessor |
| `rel/rel_1c7ca0.cpp` | `fn_1_1C7CC0` | 180 | 85.7 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `rel/rel_1c7ca0.cpp` | `fn_1_1C7E10` | 1552 | 78.6 | retail reads lbl_1_data_26370 and lbl_1_rodata_17190 directly and orders the string/list allocations differently; ours is the same logic |
| `rel/rel_1c858c.cpp` | `fn_1_1C858C` | 588 | 74.8 | same behavior, not byte-identical (register allocation and instruction order differ) |
| `auto/tu_1cb888.cpp` | `fn_1_1CB888` | 244 | 40.1 | retail stores NULL/0 then re-reads and emits dead AddRef/Release branches; those reads are dropped, regalloc differs |
| `auto/tu_1cb888.cpp` | `fn_1_1CB97C` | 268 | 61.2 | dead re-release of the just-cleared +0x18/+0x14 refs in retail is omitted; scheduling differs |
| `auto/tu_1cb888.cpp` | `fn_1_1CBA88` | 844 | 70.2 | loop and vertex pass match in calls and offsets; the kind-switch is written as ternaries so mwcc schedules the float chain differently |
| `auto/tu_1cb888.cpp` | `fn_1_1CBDD4` | 732 | 93.9 | same vertex pass as fn_1_1CBA88; only the parity branch is ordered differently |
| `auto/tu_1cb888.cpp` | `fn_1_1CC0B0` | 516 | 73.7 | flag-to-mode mapping and calls match; r28 unset-register read documented, mode defaults to 0; scheduling differs |
| `auto/tu_1cb888.cpp` | `fn_1_1CC2B4` | 436 | 77.3 | calls and stores match; redundant zero-stores and final refs written in a different order |
| `auto/tu_1cb888.cpp` | `fn_1_1CC468` | 1300 | 70.8 | 12 vtable calls and 8 releases in retail order; redundant NULL re-reads dropped; scheduling differs |
