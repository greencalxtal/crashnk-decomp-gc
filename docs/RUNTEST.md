# Runtime verification of the Equivalent units

Equivalent units do not byte-match retail, so the normal build links the
retail objects and their C never runs. `tools/runtest` (see its README)
links them (`configure.py --non-matching`), boots the result in Dolphin
from a copy of the disc, drives the census pad script (boot, main menu,
Single Player -> Quick Race -> first track, race) and bisects a failure to
the unit that causes it. This file records what has been found and which
units have been exercised without failing.

## Loop

```sh
python3 tools/runtest/hunt.py --out /var/tmp/cnk-rv/huntN   # build, run, bisect
python3 tools/runtest/stop.py /var/tmp/cnk-rv/huntN         # stop it cleanly
python3 configure.py && ninja                               # back to matching
```

`hunt.py` leaves `build.ninja` in `--non-matching` mode; run
`python3 configure.py` before checking the hashes. Do not edit sources
while a hunt or a bisection runs: every test recompiles.

A bisection names the unit that makes *a* run fail, which is not always the
unit behind the first crash: when several units are broken, the subsets
crash in different places. Fix the named unit, rerun, repeat.

## Static checks: `tools/audit_equiv.py`

The audit aligns each Equivalent function with retail and scores the
differences that change behaviour rather than codegen. The checks that
found real bugs, by kind:

| detail | what it means |
|---|---|
| `arg_reg_diff` | retail sets (or passes through) an argument register before a call and ours does not, or the reverse |
| `arg_value_diff` | the register holds something else: the same value in r3 and r4 (object passed twice), an address where retail loads the global, a constant where retail loads |
| `global access` | retail loads a global and ours takes its address, or the reverse |
| `vslot` | a virtual call through another slot or with another argument count |
| `unused param` | retail reads an incoming parameter that ours never uses |
| `no store via r3` | retail stores through `this`, ours never does |

The rows are leads, not verdicts: register temporaries left over from
address computations (`r8 = &lbl` before a call that takes seven
arguments) and float constants loaded through a base register score too.

## Bug classes found

Every fix is its own commit on `greencalxtal/runtime-verify`, with the
retail instructions that show the bug in its message. The classes, most
common first:

1. **Missing or shifted call arguments.** m2c drafts declare callees with
   too few parameters, or read a leftover `lis rN, sym@ha` as an argument.
   Retail often passes a value straight through (r4 untouched since entry),
   which C has to write explicitly. A callee declared `f()` (no prototype)
   makes it worse: the compiler is free to leave any register in r3, e.g.
   `self->len` loaded for a bounds check. Declare every argument and pass it.
2. **`&global` where retail loads the global.** A pointer global declared
   `extern char lbl[]` and used as `lbl + off`; the fix is
   `*(char**)lbl + off`. A quick check: a symbol declared as an array
   in one unit and as a pointer in others, with retail only reading word 0.
3. **The object passed twice to a virtual call.** `igObjectVtN` methods
   already pass `this`; `((igObjectVtN*)o)->vX(o, ...)` shifts every
   argument one register up.
4. **Struct padding.** A missing field moves every later member.
5. **fn_8006BD54(block, header).** The string release helper takes the
   header in r4 as well as the block; 78 units passed only the block.
6. **Constructors called on the manager instead of the allocation**, and
   callbacks declared as `void*` variables (the call passes the code word,
   not the function address).
7. **Wrong constants and masks**: `0x30` for `lis r4, 0x30` (0x300000),
   `0x1FF` for `clrlwi 9` (0x7FFFFF), `0x3FFF4` for `rlwinm 14,29`
   (0x3FFFC).
8. **A vtable call missing its last argument.** `vf_144` takes the size
   (`fn_80019A34` stores r5 at `self+0x58`); when the C call has fewer
   arguments the compiler leaves the vtable address loaded for the call in
   r5, so the pool is sized with that. `igA_4ff48.cpp` did this for
   `defaultPoolPreSize` and `nonTrackedPoolPreSize`: the default pool's
   first 4-byte allocation returned null and the boot crashed in
   `fn_80039148`. Check every `SlotResult1Fn`-style call against the retail
   `lwz r5` before the `bctrl`.
9. **A one-star function-pointer cast on a vtable slot.** `(T (*)(...))(vt + N)`
   is a function pointer to the *slot address*; `(*fp)(...)` is `fp(...)` in
   C, so the call enters the vtable data. Cast to a pointer to function
   pointer (`T (**)(...)`) or index the vtable. Found in rel_1449e8 and then
   in 8 more REL units in one sweep; grep for `(*(` with a single `(*)(` in
   the type.

## Merging main

Other agents keep editing Equivalent units on main. Resolve conflicts hunk
by hunk and check every change main brings to a unit this branch fixed
against the retail asm: a merge that took main's whole file reintroduced
three fixed bugs (rel_8, igMeta_8005606C, rel_238660).

## Open anomaly: igObject_d548

`igObject_d548.cpp` links a `.text` section of the same size with the same
relocations as retail; the final `main.dol` differs from the all-retail one
in 5 bytes, all register-allocation choices in `fn_8005D5B8`
(`r4/r3` where retail uses `r5/r4`; the refcount increment is the same).
The build with those 5 bytes crashes deterministically in `memcpy`
(bad source pointer while `igIGBFile::readFile` parses a file), the
all-retail build passes. The interpreter is too slow to test the same
binary (it hangs in `__div2i` before the REL loads). Until this is
understood the unit is kept on its retail object (`--equiv-retail`).

## Open anomaly: rel_13b304
The VV file-device unit compiles to the same `.text` size as retail and
its four functions read as equivalent to the retail asm, but linking it
from source deadlocks the boot: all threads idle in `SelectThread`
after the device state machine ran. It is kept on retail as well while
the cause is unknown.

## Open anomaly: igA_800A1328
The unit is 0x70 bytes shorter than the retail object (0x350 vs 0x3C0),
which shifts every later main.dol address; the audit finds no semantic
difference in its three functions.  Linked from source, the boot crashes
calling `fn_800B0BFC` with a garbage value read from `lbl_80239928`
(0x7E26B258, an unmapped address).  Kept on retail until the layout
sensitivity is understood.

## Open anomaly: igA_80086FB4
Three faithful rewritings of the igRef choreography (simplified, scoped
and explicit-release) all crash identically (jump to a heap address in
fn_800561D8) in the single-unit test, and the audit aligns the function
with retail except for leftover-register noise.  Treated like the
layout anomalies above: kept on retail until the cause is found.

## Open anomaly: rel_22f00
The SI pad translation matches retail instruction by instruction in
the spots checked (probe codes 0x08000000/0x09000000/0x8B100000,
field offsets, dispatch), and with the probe-code fix the boot gets
past the `booted` milestone but crashes later in retail audio code.
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_182448
Fixed against retail asm: byte stores at +0x34/+0x60, the missing
+0x24 word in Obj448/Node448/ObjF04 (all offsets were -4),
ObjBF0's first field is at +0xC, fn_800EE400 takes (created, f10),
and the child50 cleanup dereferences +0xC twice.  The single-unit
boot still crashes in fn_1_182F04 reading obj+0x2C with obj=0x40
loaded from *(obj+0x18) in fn_1_182B94, a path whose audits are
clean and whose preceding fn_1_182448 executes only three stores.
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_1b1ac4
lbl_1_data_26880 is an array of 45 words, not a pointer variable
(double dereference crashed at fn_1_1B1C78 entry; fixed).  With
that fixed, the boot reaches `booted` but crashes later in retail
meta teardown (fn_800591E4 via fn_800561D8) on an object whose
items[] are garbage; call/store sequences match retail exactly.
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_1b03f4
fn_1_1B06CC's second argument is the FixList itself, not a
pointer to it (dereferencing it read the capacity word as a
pointer).  With that fixed the evaluator runs but the boot
stalls downstream in retail code (fn_1_1C0380 never returns;
fn_1_1B045C and friends never entered), suggesting the returned
byte still differs in some underflow/leftover case.  Kept on
retail until the remaining divergence is found.

## Open anomaly: rel_21569c
The ARQ wait in fn_1_215A44 spins forever in the single-unit
test (the fn_1_2159F4 callback fires once, then a later request
never completes).  Call registers, header copy offsets and loop
bounds all match retail; remaining audit diffs are unrolling
artifacts.  Kept on retail until the cause is found.

## Open anomaly: rel_1b8f28
The node interpreter fn_1_1B93A4 (and its case-1 fixup scan)
matches retail case by case; the single-unit boot still crashes
downstream in fn_1_1A7140 (via fn_1_1BC3AC) and never reaches
the fn_1_1B06CC evaluator call that the retail boot makes.
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_1bc5b4
Fixed: fn_1_1BDA20 passed 0 instead of arg0 to fn_8005A5AC,
fn_1_1C7C8C returns the object directly (all call sites
dereferenced it once too many), and the slot90 third argument
is the u64 high word.  The boot still crashes in fn_1_1BD8B8
inside fn_8005A5AC on a list entry whose vtable slot 0x4C is
null; fn_1_1BCAD8 also has unresolved offset diffs (+0x4C).
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_1c9a88
fn_1_1CA240 matches retail allocation-for-allocation, but in
the single-unit boot the AID interrupt fires during it and
fn_1_2152B0 crashes reading the owner table at
lbl_1_bss_5D550+0x38 (still null at that point).  Looks like a
timing shift from the preceding config-reader code.
Kept on retail until the cause is found.

## Open anomaly: rel_1cabd0
pushCCD08 overflows the pool array (idx reaches 100+) in the
single-unit boot before fn_1_1CA958 (the reset) is ever entered;
fn_1_1CCD08/fn_1_1CAC08 match retail branch for branch.  The
boot timeline diverges seconds earlier than the retail run.
Kept on retail until the cause is found.

## Open anomaly: rel_23e1c4
Fixed: fn_1_23E3A4 returns the pool buffer (memset target was
NULL).  In the bisect the boot still diverges in the ADXF
cluster: retail fn_1_23E090 crashes on the still-null singleton
after the main menu, and the full hunt dies in fn_1_218310 on a
null stream — both look like init-order/timing shifts from this
unit's stream-open path.  Kept on retail until the cause is found.

## Open anomaly: rel_23ee14
Fixed: lbl_1_bss_65944 is void* (slot 0x20 in the frame pump
indexed the vtable through an extra dereference).  The boot
still crashes inside retail fn_80056688 while looking up the
first frame buffer from fn_1_23EE14; the gate object from
fn_1_10598/slot 0x8C matches retail registers.
Kept on retail until the remaining divergence is found.

## Open anomaly: rel_218310
fn_1_218310 dereferences the stream at *(arg0+8), which is null
when fn_1_217090 reaches it in the full hunt (but set in
single-unit tests).  The ADXF/stream init order differs
somewhere upstream; the same crash recurs across hunts
104/111/114/117 while bisect singles pass or hang.
Kept on retail until the cause is found.

## Open anomaly: rel_1b0ebc
fn_1_1B1168/fn_1_1B1A00/fn_1_1B18D4 match retail (registration
offsets, list search, comparator); the bisect single still
crashes downstream in retail fn_1_1D0E24 reading the object
returned by fn_1_1B18D4.  Kept on retail until the cause is found.

## Open anomaly: rel_1c5340
All 15 functions are implemented and audit against retail with
only scheduling/leftover-register diffs; the bisect single still
crashes later with a jump to 0x3f800000 (a float used as a code
pointer) inside the render chain after fn_1_1C5340.  The entered
trace diverges from the passing run right after fn_1_1C5340.
Kept on retail until the cause is found.

## Open anomaly: rel_2282ac
fn_1_2282AC's append/retire pairs, callback tests and pool
growth match retail branch for branch (audit clean apart from
leftover registers).  The single-unit boot still crashes deep in
engine code reached through fn_801362B8(arg0, arg1), which gets
the same arguments as retail.  Kept on retail until the cause
is found.

## Open anomaly: rel_1c7ca0
fn_1_1C7E10 has the same instruction count as retail and the
audit only reports scheduling/reload noise, but the boot still
crashes later in fn_800A67F4 (matrix helper) via fn_1_1FF7A8.
The bisect can be non-deterministic here: a same-size subset
passed once and failed the next run, so the culprit assignment
is not fully trustworthy.  Kept on retail until the cause is
found.

## Recurring crash chain: fn_800A67F4 via fn_1_1FF7A8
Several hunts crash in the matrix multiply fn_800A67F4 (ours,
igA_800A66FC) reading the second matrix, called by fn_1_1FF7A8
(rel_1fec74) with pointers identical to retail
(r3=mat, r4=node+0xC, r5=arg1+0x110).  The bisect names a
different unit each run (rel_1c7ca0, rel_1f9964, rel_1e8fec,
rel_201218...), so no single unit is proven guilty; the resolved
chunk node (or arg1+0x110) is garbage in some runs.  Units named
so far are kept on retail; the chain needs a targeted repro.

## Open anomaly: igA_800B3740
The pool-entry loop matches retail (elem copy is 0x1C bytes with
flag at +0x19; audit diffs are stack-base artifacts), but the
boot crashes inside retail fn_800B461C+0x6C reading
*(*(self+0x42C)+8)+4.  Kept on retail until the cause is found.

## Open anomaly: rel/equiv_1495b4
Generated twin (gen_equiv_twins.py, template 149144.tpl) that
matches retail instruction for instruction, yet the allocator
slot call jumps to 0x00083130 (= 0x80083130 minus its DOL base
bit) in the single-unit boot.  Something stores a truncated
function pointer into that vtable; the twin itself is correct.
Kept on retail until the cause is found.

## Exercised units

Units a passing run entered with every Equivalent unit linked from source
(`ours_entered_units` in its `result.json`). Filled in from the last
passing run.

_Pending: the boot does not reach the main menu with every unit ours yet._
