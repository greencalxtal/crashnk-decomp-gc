# mweppc cross-check: compiler behaviour behind the F2 findings

Source used: [doldecomp/mweppc](https://github.com/doldecomp/mweppc) (CC0),
cloned to `/tmp/opencode/mweppc`, commit of 2026-12-07. It is a decompilation
of `mwcceppc.exe` for GameCube with five targets built from one source tree:

| mweppc version | retail | internal | gate |
|---|---|---|---|
| `GC_2_0`   | 2.0   | 2.4.7 build 92  | `VERSION == VERSION_GC_2_0` |
| `GC_2_0p2` | —     | BFBB-specific patched 2.0 | `VERSION == VERSION_GC_2_0P2` |
| `GC_2_5`   | 2.5   | 2.4.7 build 105 | `VERSION == VERSION_GC_2_5` |
| `GC_2_6`   | 2.6   | 2.4.7 build 107 | `VERSION == VERSION_GC_2_6` |
| `GC_2_7`   | 2.7   | 2.4.7 build 108 | `VERSION >= VERSION_GC_2_7` |

Version numbers are in `include/version.h`; differences between versions are
`#if VERSION ...` blocks in the otherwise shared sources (121 `#if` lines
reference the 2.5 boundary alone). 1.0–1.3.2 and the 3.0 alphas are **not**
modelled yet (`README.md`, "Future work"), so anything said below about
1.3.x is inherited from our own sweeps, not from mweppc.

Every claim in §1–§3 was also re-verified against our own compilers in
`build/compilers/GC/` with small probes (commands in each section).

---

## 1. `.comment`: what the version byte really is (F2 tie, confirmed)

**Emission site:** `src/compiler/backend/BE_elf.c:637`
`write_codewarrior_version_record()`, called from `BackEnd_WriteElf()`
(`BE_elf.c:773`) unless `-no_comment_records` is set.
The section itself is declared in `src/compiler/backend/ObjGen_PPC_EABI.c:779`
(`DoElfSystemSection(".comment", SectionKind_Comment, 1, 0x40)`).

Record layout (`#pragma pack` default, 44 bytes = `recordSize` 0x2c):

| byte | field | value source |
|---|---|---|
| 0–10 | `name[11]` = `"CodeWarrior"` | literal |
| 11 | `majorVersion` | **11 if `VERSION >= VERSION_GC_2_7`, else 10** (`BE_elf.c:671`) |
| 12 | `minorVersion` | 2 |
| 13 | `patchVersion` | 4 |
| 14 | `reservedVersion` | 7 |
| 15 | `versionFormat` | 1 |
| 16 | `abiOption` | `copts.pool_data ? 1 : 0` |
| 17 | `returnConvention` | 0 = no FP, 1 = soft float, 2 = hardware FP |
| 18–19 | `processor` (big-endian u16) | `copts.processor` |
| 20 | `recordSize` | 0x2c |
| 21 | `options` | bit0 `incompatible_return_small_structs`, bit1 `incompatible_sfpe_double_params`, bit2 `unsafe_global_reg_vars` |

`WriteSsymtab()` (`BE_elf.c:588`) additionally appends 8 bytes of symbol
alignment data per symbol to the same section, so the total `.comment` size
varies with the symbol count — only the first 44 bytes are the version record.

Observed first bytes of a real `-O4,p -proc gekko -fp hardware -pool on`
object from `build/compilers/GC/` (same probe source for all versions):

```
2.0      43 6f 64 65 57 61 72 72 69 6f 72 0a 02 04 07 01 01 02 00 16 2c 00
2.0p1    ... identical to 2.0 ...
2.5      ... 0a 02 04 07 01 01 02 00 16 2c 00 ...
2.6      ... 0a 02 04 07 01 01 02 00 16 2c 00 ...
2.7      ... 0b 02 04 07 01 01 02 00 16 2c 00 ...
```

So, exactly as our round-5 sweep found, and now explained by the source:

- **2.6 vs 2.7 differ by one byte**, `majorVersion` 10 (`'\n'`, printed) vs 11
  (`'\v'`). Nothing else in the record changes. mweppc also has **no codegen
  gate** on `VERSION_GC_2_7` outside `BE_elf.c`/`BE_symbol.c`/`DWARF.c`/
  `PCodeAssembly.c` (all metadata/DWARF) — 2.7 codegen is 2.6 codegen.
- **2.5 and 2.6 emit an identical version record.** `.comment` can never
  separate them; and since the DOL/REL is a linked image with no `.comment`
  contents from the compiler, this field is not usable for identifying the
  compiler of the game at all. It is only useful when we get an original
  `.o` for some file (e.g. a leaked/archived build), or to confirm our *flag
  set* (`abiOption` = pool data, `returnConvention` = hardware FP, `processor`
  id 0x0016 for `-proc gekko`, `options` = 0) indirectly.

---

## 2. The three codegen quirks

### 2a. By-value struct arguments: always a hidden pointer to a caller copy

Confirmed, and it is stronger than we assumed — it holds for **every**
struct/class size, including 1/2/4/8-byte ones.

Front end:

- `src/compiler/frontend/CFunc.c:2459` (`CFunc_AdjustOldStyleArgs`) and
  `:2491` (`CFunc_SetupNewFuncArgs`):
  ```c
  if ((IS_TYPE_CLASS(type) && CClass_ReferenceArgument(...)) ||
      CMach_PassResultInHiddenArg(type)) {
      obj->type = CDecl_NewPointerType(obj->type);
      TPTR_QUAL(obj->type) = Q_REFERENCE | Q_RESTRICT;
  }
  ```
  i.e. in the **callee** a by-value struct parameter becomes a
  `T*` with `restrict`, so the body reads and writes the caller's copy
  directly (no copy-down prologue, unlike the SysV/AIX convention).
- `src/compiler/backend/CMachine.c:1879` `CMach_PassResultInHiddenArg()`:
  returns TRUE for `TYPESTRUCT` (all non-vector structs, any size),
  `TYPECLASS`, and member pointers whose size != 4.
- `src/compiler/frontend/CExpr.c:817` `argumentpromotion()`: on the **caller**
  side, when `CMach_PassResultInHiddenArg(param_type)` holds, the argument is
  rewritten as `((T tmp = expr), tmp)` — a materialised temporary — and, since
  the parameter is now a pointer, the temp's address is what is passed.
- `src/compiler/optimizer/FunctionCalls.c:242`: the IR-level argument
  classifier has `CError_FATAL(398)` in the struct/class/array case — the
  struct branch below it is dead code. A struct-typed argument expression can
  never reach instruction selection; the lowering above is the only path.

Empirical check (2.5 and 2.7, identical):

```c
typedef struct { float x, y, z; } Vec3;
void c12(Vec3* p, int a) { f12(*p, a); }
```
```
stwu   r1,-32(r1)      ; frame for the copy
lwz    r5,0(r3)        ; copy of *p ...
lwz    r0,4(r3)
stw    r5,8(r1)
stw    r0,12(r1)
lwz    r0,8(r3)
addi   r3,r1,8         ; hidden pointer in r3, NOT the struct in r3,r4,r5
stw    r0,16(r1)
bl     f12             ; a moved to r4
```
and the callee (`void g(Vec3 v, int a) { v.x += 1.0f; }`, 2.7):
```
lfs f1,0(r3)           ; reads through the hidden pointer
lfs f0,K(r4)           ; (float constant)
fadds f0,f1,f0
stfs f0,0(r3)          ; writes the caller's copy in place
blr                    ; no prologue at all
```

Consequences for matching (all consistent with what we reconstructed):

1. A by-value struct parameter consumes **one GPR** (the hidden pointer) at
   its position in the register argument sequence, so every later argument
   shifts by one register. This is why retail `fn_800A70F4(float* m, V3 s)`
   reads the scale through `r4` offsets 0/4/8 and never from `r4,r5,r6`.
2. The call site must contain a *whole-object copy into a stack temp* followed
   by `addi rX, r1, off`. Seeing that in retail asm is proof of a by-value
   struct argument; seeing `lwz` of parameter slots is proof of scalars.
   This is what refuted the "12-byte struct by value on the stack" reading of
   `fn_801A60C0` in round 4.
3. Because the callee aliases the caller's temporary, any *store* through the
   parameter must be visible; do not model it as a local copy.
4. The Q_RESTRICT on the synthesised parameter is load-bearing for alias
   analysis (see 2b): a by-value struct parameter is treated as
   non-overlapping, which is why 2.5+ can hoist its member loads.

### 2b. `-O4,p` scheduling: two loads in flight is the 750 model, not a copy routine

Confirmed as a scheduler property; the "16-byte FP copy" is the *list
scheduler* on a member-wise float copy, not `StructMoves.c`.

- Pipeline order in code generation (`src/compiler/backend/CodeGen.c`):
  statement-wise PCode emission → `globallyoptimizepcode()` →
  `peepholemergeblocks()` → `scheduleinstructions(FALSE)` (`CodeGen.c:1474`)
  → peephole forward → **`colorinstructions()`** (`:1493`, register
  allocation happens *after* scheduling, on virtual registers) → …
  → a second `scheduleinstructions(TRUE)` pass that also schedules the
  prologue/epilogue (`:1533`). `schedule_factor` 0/1/2 comes from
  `-O4` (`CodeGenOptPPC.c:372`) and `#pragma scheduling on/off/once/twice`
  (`CodeGen.c:2156` keeps the same 0/1/2/2 mapping): 2 = schedule,
  0/1 = no scheduling.
- `src/compiler/backend/Scheduler.c:515` `scheduleinstructions()` maps
  `-proc gekko` (→ `copts.scheduling = 4`, `CodeGenOptPPC.c:354`) to
  `machine750`, i.e. `MachineSimulation750.c`.
- `machine750` is a 2-wide in-order model (`issue_width = 2`): loads occupy
  `LSU1` with latency 2 (`instruction_timing` LSU1 rows), and `can_issue()`
  (`MachineSimulation750.c:632`) only blocks a second *store* while the LSU2
  stage holds one. Two independent `lfs` can therefore be issued back to back
  while the first `stfs` waits — exactly the retail `fn_8008AB80` shape
  (`lfs f1 / lfs f0 / stfs f1 / lfs f1 / stfs f0 / …`).
  `selectinstruction()` (`Scheduler.c:385`) picks by deadline
  (`latest = criticalpath - height`) and, on ties, by list order / opcode
  rank, which is why source-level statement order and virtual-register
  numbering still shift the final schedule.
- The struct-copy emitters are separate and worth knowing:
  `src/compiler/optimizer/StructMoves.c:92` `move_block_via_load_store()`
  (single `LFD`/`STFD` for len 8) and `:205`
  `move_block_via_load_store_sequence()` which, for `len >= 16` with
  8-byte alignment, emits **two `LFD` then two `STFD`** — this is the
  "pipelined 16-byte FP copy" pattern we saw in round 4, but it produces
  `LFD/STFD` (8-byte) not `LFS/STFS`; the `LFS` retail shape is the
  scheduler's doing on four separate float member copies.
- Why `const` on the source pointer unlocks the 2.x pipelining:
  `src/compiler/optimizer/Alias.c:38` `is_safe_const()` returns TRUE for
  const scalars/floats/structs, and `Alias.c:942`/`:1265` use it to treat
  loads through such pointers as not clobbered by stores through other
  pointers. `Alias.c:65` gates a *stronger* scheme on
  `VERSION >= VERSION_GC_2_5` (`make_distinct_virtual_alias()` with
  `Q_RESTRICT` / read-only targets, using `CParser_IsReadOnly`), replacing
  the coarser pre-2.5 version. mweppc lists this as a *known compiler bug*
  (`README.md`, "Code generation"): a load through a pointer to const is
  reused across stores through other pointers and, in 2.5 and later, hoisted
  out of loops. That is the documented mechanism behind our round-4
  observation that `const struct Src*` is what makes 2.x pipeline the copy
  while 1.3.x does not.

Practical: when a loop/copy function mis-schedules, add `const` to the source
pointer (2.5+ only), and expect two loads in flight before any store for
float copies. Do not expect `LFD`-pair block copies unless the source really
copies a >=16-byte object *as a block* (struct assignment / memcpy idiom).

### 2c. `-fp_contract`: instruction selection, and it is a valid `#pragma`

Confirmed. The fusing happens only in instruction selection:

- `src/compiler/backend/InstrSelection.c:952` `gen_ADD` (and `:1060`
  `gen_SUB`, `:332` `gen_MONMIN`) test `copts.fp_contract` before turning
  `a*b + c` into `PC_FMADDS` (`fp_multiply_add`); with `fp_contract` off the
  same expression becomes `fmuls` + `fadds` with the multiply materialised
  into its own register.
- `copts.fp_contract` is only set from the file's preferences when hardware
  FP is on (`src/compiler/driver/CodeGenOptPPC.c:394-401`); default is FALSE
  and `-fp_contract on` is what turns it on (our flag set has it).
- `fp_contract` is registered in the *pragma-able* option table
  (`src/compiler/frontend/CPrep.c:85`, no `OPT_FLAG_NOPRAGMA`), so
  `#pragma fp_contract off` is legal and takes effect from that point in the
  file. Verified with 2.7:

```c
float dot1(float* a, float* b) { return a[0]*b[0] + a[1]*b[1]; }  /* fmadds   */
#pragma fp_contract off
float dot2(float* a, float* b) { return a[0]*b[0] + a[1]*b[1]; }  /* fmuls+fadds */
#pragma fp_contract on
float dot3(float* a, float* b) { return a[0]*b[0] + a[1]*b[1]; }  /* fmadds   */
```

Implication for the matrix family (`fn_800D23C4` et al., no `fmadds`
anywhere while `fn_800A9F60` in the same engine does use `fmadds`): a
per-file `-fp_contract off` is *not* required. The retail build can be
explained by **`#pragma fp_contract off` in the source, scoped to the
matrix helper functions**, with the rest of the TU (and the same global flag
set) still contracting. Prefer the pragma in reconstructed sources: it is
the only mechanism that lets one TU mix both styles under one command line,
and it is what the retail code looks like.

---

## 3. Bonus finding: 2.5 and 2.6 are **not** code-identical for bitfields

Round 5 concluded that 2.5/2.6/2.7 emit identical code on every source we
tried. mweppc shows the one place where that is false:

- `src/compiler/backend/CMachine.c:1763`
  ```c
  #if VERSION >= VERSION_GC_2_6
      if (!copts.old_style_bitfields) {
          return CMach_StructLayoutPackedBitfield(basesize, tbitfield, unit_align, align);
      }
  #endif
  ```
  2.6 introduced a new bitfield packing routine
  (`CMach_StructLayoutPackedBitfield`, `CMachine.c:1435`), used unless
  `-old_style_bitfields` is given. 2.5 uses the old path in the same
  function.

Reproduced with a probe (`-O4,p -proc gekko`, 2.5 vs 2.6 vs 2.7):

```c
struct B4 { int n; u32 a:3; u8 b:2; u16 c:15; u32 d:1; };
int f3(struct B4* p){ return p->a + p->b + p->c + p->d + p->n; }
int sz(void){ return sizeof(struct B4); }
```
- 2.5: `c` at byte 5, `sizeof` total (sum with the other probe structs) 48
- 2.6 / 2.7: `c` at byte 6, total 44 (byte-identical to each other)

So `{2.5, 2.6, 2.7}` is still a single codegen group for **bitfield-free**
code (which is all we have tested so far), but a struct with mixed
bitfield-unit widths is a 2.5-vs-2.6 discriminator. If a reconstructed unit
mismatches *only* in bitfield access offsets/masks, test 2.5 separately
before blaming the source. Note that `2.6 == 2.7` also on this probe, which
keeps 2.7 as the safe default.

The only other 2.5/2.6/2.7-visible difference in mweppc is the AltiVec
scheduling table (`src/compiler/backend/MachineSimulationAltiVec.c:581`,
version-gated garbage-read bytes); it only applies with `-altivec`/`#pragma
scheduling altivec`, which the engine does not use.

Probe source kept at `tools/seeds/mwcc_bitfield_layout.c`; compile it with
each version and diff the `.text` (see the header comment in that file).

---

## 4. Practical implications for this project

1. **Engine units: keep GC/2.7.** mweppc independently confirms 2.7 has no
   codegen changes over 2.6 and no reason to expect any over 2.5 outside
   bitfield layout, so picking 2.7 (same version as the REL `mwld`) cannot
   cost matches on the code shapes we have. If a bitfield-heavy unit ever
   fails to converge, retry it with 2.5.
2. **Write `#pragma fp_contract off` in reconstructed matrix sources**
   instead of relying on a per-file command-line flag; the engine clearly
   mixes contracted and non-contracted functions, and the pragma is the only
   mechanism for that in a single TU.
3. **By-value struct arguments** are a one-GPR hidden pointer to a caller
   temporary, for every size. When a signature "does not fit", check whether
   the retail call site contains the copy+`addi rX,r1,off` sequence; if it
   does, the parameter is a struct by value, otherwise it is scalars.
4. **Scheduling ties are not source bugs by default.** Both the pre-coloring
   and the prologue-inclusive scheduling passes are deadline-driven with
   list-order tie-breaks, so a 1-instruction rotation inside a basic block
   can be caused by a different *virtual register numbering* upstream, which
   no amount of C-visible reordering may reproduce. Consider such functions
   matched-for-now (byte-identical is not achievable from C in every case)
   and prioritise functions where the first mismatch is structural.
5. **Version detection from the image is code-only.** `.comment` is not in
   the DOL/REL, and the fields it carries would only describe our own
   compile. The useful discriminators remain: (a) 2.5+ alias analysis
   (const-pointer load hoisting, by-value struct scheduling), (b) 2.0's
   serialised by-value argument expansion, (c) 2.6+ bitfield packing,
   (d) the `-O4` scheduler presence. Retail engine code is definitely
   scheduled: in `fn_801A60C0` retail hoists `lis r11, lbl@ha` above the LR
   save and uses a single nonvolatile register (r31), while the unscheduled
   `-O3` build emits `lis` after the argument loads and needs two (r30/r31).
   Note that dropping the scheduler does not simply lower the word score
   (`-O3` still scores 20/25 on a *different* instruction order), so diff
   the disassembly, not just the count.
6. **Permuter setup**: `tools/perm_setup.py` (added with this round) turns a
   DOL VA+size into a decomp-permuter input directory, rebuilding `target.o`
   from the retail bytes and restoring `@ha`/`@l`/`REL24` symbol forms from
   `config/GCNE7D/symbols.txt`. See §5 below and the header of that script.
   `tools/perm_rank.py` ranks a run's saved candidates by retail word count.
7. mweppc's `README.md` "Known bugs" list is a cheap oracle for weird
   retail code: the const-pointer load hoisting, the 7450/601/821 scheduler
   table overruns, the dropped `bool` conversion for targets ending in `00`,
   and the 64/65-character filename bug are all things that can explain a
   one-off mismatch; none of them should be "fixed" in the source.

---

## 5. decomp-permuter: setup status

Now installed by `scripts/fetch_tools.sh` (`build/tools/decomp-permuter`, run
with `build/tools/venv/bin/python`). The setup of the original round:
Installed in `/tmp/opencode/permuter` (clone of
`simonlindholm/decomp-permuter`) and driven with the retail compilers:
`python3 -m venv /tmp/opencode/permvenv && permvenv/bin/pip install toml`
(the system Python is PEP-668 managed; `Levenshtein` is optional).

- compiler: `build/compilers/GC/2.7/mwcceppc.exe` through `build/tools/wibo`
  (~7 ms per compile, so the search runs at thousands of candidates/minute
  with `-j`);
- `settings.toml`: `compiler_type = "mwcc"` (selects the mwcc randomization
  weights) plus `func_name`;
- `target.o`: re-assembled from the retail disassembly with
  `powerpc-eabi-as -be -mregnames`; `powerpc-eabi-objdump` (2.42) is put on
  `PATH`, which the permuter finds automatically (`-dr -EB -mpowerpc
  -M broadway`);
- `compile.sh`: `wibo mwcceppc.exe <flags> -o "$3" "$1"` with the engine
  flag set plus `-sdata 0 -sdata2 0` (and `-fp_contract off` for the matrix
  target).

`tools/perm_setup.py` builds exactly this layout from a VA/size, e.g.

```sh
python3 tools/perm_setup.py --name fn_800D23C4 --va 0x800D23C4 --size 0xA0 \
    --base tools/seeds/fn_800D23C4_mat.c --out /tmp/opencode/perm/fn_800D23C4 \
    --flags "-fp_contract off"
```

Results of the first runs are in §6.

---

## 6. Permuter runs (first pass)

Baselines reproduce the round-5 numbers exactly. "words" is the masked
retail-word count used by `scripts/mwcc_sweep.py`; "permuter score" is
decomp-permuter's own diff-alignment metric (lower is better, 0 = perfect):

| target | flags | words | permuter score |
|---|---|---|---|
| `fn_801A60C0` | `-fp_contract on` | 20/25 | 295 |
| `fn_800D23C4` | `-fp_contract off` | 3/40 | 2700 |

`fn_801A60C0`: ~150k iterations, no improvement (best stayed 20/25). The
5-word gap is a rotation of the pre-branch loads that is immune to every
source variant we and the permuter tried: branch polarity, early return,
local copies of the condition and of the stack arguments, `int` vs `short`
parameters, `-O1`…`-O4,p`, `-opt speed/full`, and `#pragma scheduling`.
`#pragma scheduling once` / `off` (which remove the scheduling passes
entirely) fall to 4/25 and 3/25, confirming that the retail order is a
scheduled one, but none of the alternative models that 2.7 accepts
(`PPC403GA`, `PPC403GB`) changes the result (`603e`/`604e` are rejected on
the command line here). Conclusion: a scheduler tie, not a source-shape
problem; leave it as matched-for-now.

`fn_800D23C4`: the permuter *did* move the structure. Warm-started rounds
(each seeded with the best candidate of the previous one) took the word score
from 3/40 to 8/40, then 14/40, then **16/40**, with the size staying at the
correct 0xA0:

| round | seed | best words | candidate shape |
|---|---|---|---|
| 1 | `tools/seeds/fn_800D23C4_mat.c` | 8/40 | hoists `m[6]`, splits `m` through a local pointer, reorders the `o1` stores |
| 2 | 8/40 candidate | 14/40 | also hoists `m[7]`, `o1` stores emitted z, x, y |
| 3 | 14/40 candidate | **16/40** | also hoists `m[8] * f2` into a temp between the `t.y`/`t.z` stores |
| 4 | 16/40 candidate | 16/40 (no gain) | plateau; the run was then stopped |

The 16/40 candidate is saved as `tools/seeds/fn_800D23C4_mat_permuted.c`
(the permuter's raw output read an uninitialised local; the saved file has
the pointer initialised at its declaration and reproduces the same 16/40).
It ties across 1.3–2.7, so it is still not a version discriminator. The
remaining mismatch is FP register allocation — retail multiplies in place
into the load register and keeps the first partial in `f9` across the `o2`
block; since mwcc schedules *before* coloring, that is the coloring pass's
decision rather than the scheduler's, so further source permutations can only
influence it indirectly. `tools/perm_rank.py` ranks candidates by this word
metric (the permuter's own score is a diff-alignment metric and reports
"improvements" that do not add matching instructions).

---

## 7. Files added by this round

| file | purpose |
|---|---|
| `docs/MWEPPC_NOTES.md` | this document |
| `tools/perm_setup.py` | build a decomp-permuter input directory from a DOL VA/size: extract bytes, disassemble, restore `@ha`/`@l`/`REL24`/local-label forms from `config/GCNE7D/symbols.txt`, assemble `target.o`, write `compile.sh`/`settings.toml`, verify the re-assembled target against the retail bytes |
| `tools/perm_rank.py` | rank a permuter run's `output-*/source.c` by masked retail word count (uses the run's own `compile.sh`) |
| `tools/seeds/mwcc_bitfield_layout.c` | 2.5-vs-2.6/2.7 bitfield packing discriminator (see §3) |
| `tools/seeds/fn_800D23C4_mat_permuted.c` | 16/40 reconstruction of `fn_800D23C4` (§6), still a tie, kept for F4 |

Nothing under `tools/seeds/` that existed before was modified, and no game
bytes are stored in the repository (the permuter work lives in
`/tmp/opencode/perm*`, and `tools/perm_setup.py` writes only disassembly and
a re-assembled object into its output directory).
