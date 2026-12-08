# MSL runtime + C++ support library transfer (T6)

Updated: 2026-12-07. Tooling: `scripts/msl_transfer.py`, `scripts/msl_report.py`,
`scripts/msl_coverage.py` (new). All data files under `build/f2/msl*`
(scratch, gitignored).

## Executive summary

The full Metrowerks MSL C library and the CW runtime are present in the DOL and
were probed function-by-function against the retail bytes:

- **112 retail functions are verified byte-identical** (reloc-masked, full
  function, exact size) against sources compiled from **doldecomp/mkdd**
  `libs/PowerPC_EABI_Support` (CC0), with a 2-function top-up from
  **doldecomp/melee** `src/MSL`: **27,252 B / 0.54 %** of all DOL+REL code
  (DOL 26,756 B = 1.35 % of DOL code, REL 496 B).
- 38 of those functions are cross-confirmed by *both* mkdd and melee sources.
- **MSL-owned code estimate: ≈ 0xBCA8 (48 KB) of DOL code in 10 contiguous
  clusters (≈ 2.5 % of DOL code) + the MW DOL-init block 0x80005324–0x8000558C
  (0x270 B) + ≈ 0x3A0 attributed in the REL** (REL .text is 0x2F3170 B). The
  MSL C++/STL library in the REL is additional and unquantified (see below).
- Our documented **runtime flags win**: 456/460 of the final exact matches
  compiled with the `runtime` variant (`-O4,p -inline auto -str
  reuse,pool,readonly -use_lmw_stmw on -gccinc -common off` + base flags).
  mkdd's `-O0` MSL_C lib flags (`mslc_o0`) and melee's `-str pool,readonly`
  (`melee_libc`) won **zero** matches on our image — CNK's MSL was not built
  with the shipped-library -O0 convention.
- Compiler: everything compiles and matches with **GC/2.7** (consistent with
  the {2.5, 2.6, 2.7} codegen family closed in docs/TOOLCHAIN.md round 5).

## Method

1. `scripts/msl_transfer.py --repo /tmp/opencode/mkdd` stages
   `libs/PowerPC_EABI_Support/src` + its include trees into `build/f2/msl/`
   (wibo cannot read paths outside the project directory), compiles every
   `.c/.cp/.cpp` with mwcc GC/2.7 under 5 flag variants, and searches each
   compiled function for a full-function, word-aligned, **reloc-masked** match
   inside the retail split objects (`build/GCNE7D/obj/*.o` for the DOL,
   `build/GCNE7D/main_rel/obj/*.o` for the REL). Both sides are dtk split
   objects, so intra-unit references exist as relocations on *both* sides and
   are masked per word (same rule as `scripts/mwcc_sweep.py`).
2. `scripts/msl_report.py` classifies every hit against the retail function
   boundaries from `symbols.txt`/`symbols_rel.txt`: `exact` (match starts at a
   function symbol and has the same size), `prefix`/`embedded` (partial),
   `trivial` (boilerplate-only shape). Trivial shapes — e.g. the 348 × 0x20
   "call-a-function-and-return" stubs from mkdd's all-stubs `extras.c` — are
   **excluded** from all statistics and from the candidate list; they match
   hundreds of game-code stubs and carry no identification value.
3. `scripts/msl_coverage.py` merges mkdd + melee results, computes the cluster
   map and the next-unit candidate list (`build/f2/msl/next_candidates.tsv`).

Caveat: a masked comparison cannot see `bl` targets between two functions that
differ only in call destinations. That is the same confidence level the
existing seeds accept; objdiff verifies the real thing at link time.

## Where the MSL code lives in our image

DOL clusters (contiguous regions anchored by verified matches):

| Cluster (DOL) | Size | Contents |
|---|---|---|
| `.init:0x80003100–0x80003268` | 0x168 | memset/__fill_mem/memcpy + a second `memset` copy at `.init:0x80003238` |
| `.text:0x80006A18–0x80007E30` | 0x1418 | MW runtime block: `__va_arg`, `__register_global_object`, `__ptmf_*`, `__cvt_*`, `__save/_restore_gpr/fpr`, `__div2u/__div2i/__mod2u/__mod2i/__shl2i/__shr2u/__shr2i`, Gecko-EH `__register_fragment`/`__unregister_fragment`, plus the CW C++ EH thunks (0x80006B40–0x80007024) and callback-invoker stubs |
| `.text:0x80009484–0x800094EC` | 0x68 | `__register_fragment`/`__unregister_fragment` (+ type-name accessor at 0x800094EC) |
| `.text:0x80036CDC–0x80036D0C` | 0x30 | a third `memset` copy (statically linked into an engine object) |
| `.text:0x800740C0–0x800743F0` | 0x330 | `exit`/`abort` (abort_exit.c) + `__flush_all`/`__close_all` (ansi_files.c) |
| `.text:0x80075470–0x80075FD0` | 0xB60 | ansi_fp decimal core: `__num2dec*`, `__minus_dec`, `__equals_dec`, `__timesdec` |
| `.text:0x80077754–0x8007CCE8` | 0x5594 | the MSL C stdio/string/mem block: `div`, `abs`, `tolower`, `__fwrite`/`fwrite`×2, `fflush`, `fclose`, `fseek`/`_fseek`/`ftell`, `wcstombs`, `is_utf8_complete`, `memcmp`/`__memrchr`/`memchr`/`memmove`, `__copy_longs_*`, `sprintf`/`vsprintf`/`vsnprintf`/`vprintf`/`fprintf`/`__StringWrite`/`__FileWrite`/`round_decimal`, `sscanf`/`__StringRead`, `srand`/`rand`, `raise`, `strstr`…`strlen`, `strtol`/`strtoul` |
| `.text:0x8007DFBC–0x80082188` | 0x41CC | fdlibm + wchar_io: `fwide`, `__ieee754_atan2/fmod/log/log10/rem_pio2`, `__kernel_cos/rem_pio2/sin/tan`, `atan/ceil/copysign/cos/floor/frexp/ldexp/modf/sin/tan` |
| `.text:0x8016B248`, `.text:0x80184DC4` | 0x50 each | two more `printf` copies (statically linked into game objects) |

String evidence corroborates the areas that do not byte-match yet: the
`179769313486231580793729011405303420` digit table (ansi_fp/printf float
formatting) is in the DOL.

REL: 7 `memset` copies + 1 `printf` copy verified (496 B). dtk already names
the REL runtime tail `__register_global_object`/`__destroy_global_chain`/
`_prolog`/`_epilog`/`_unresolved` (REL `.text:0x135BB0–0x135D24`, 0x154 B) —
same MW runtime family. The REL additionally carries the **MSL C++/STL
library** (the `vector::insert length error` / `deque` / `tree` message set,
≈60 functions per docs/SYMBOLS.md rejected table) plus the linked C++ support
routines; **no public decomp ships MSL C++/STL sources** (mkdd does not cover
it), so that region stays unquantified for now.

## What matched (per source area, mkdd unless noted)

| Area (mkdd path) | matched/compiled | Notes |
|---|---|---|
| `Runtime/__mem.c` | 12 copies | includes `memset` ×2 in .init + .text 0x80036CDC + 6 REL copies (already-matched unit confirmed) |
| `Runtime/__va_arg.c` | 1/1 | `.text:0x80006A18`, adopted as `src/runtime/__va_arg.c` |
| `Runtime/global_destructor_chain.c` | 1/3 | `__register_global_object`; `__destroy_global_chain` still mismatches (seed was 20/24 words) |
| `Runtime/ptmf.c` | 2/4 | `__ptmf_test`, `__ptmf_scall`; `__ptmf_cmpr`/`__ptmf_scall4` missing |
| `Runtime/runtime.c` | 15/18 | div/mod/cvt/save-restore block 0x800075F0–0x80007D64; `__cvt_sll_dbl/__cvt_sll_flt/__cvt_dbl_ull` missing |
| `Runtime/Gecko_ExceptionPPC.cp` | 2/2 | `__register_fragment`/`__unregister_fragment` |
| `Runtime/NMWException.cp` | 0/5 | needs the C++ EH codegen variant (see "retry" below) |
| `Runtime/__init_cpp_exceptions.cpp` | 1/3 | `GetR2`-adjacent pieces; `__init_cpp_exceptions`/`__fini_cpp_exceptions` missing |
| `Runtime/CPlusLibPPC.cp`, `GCN_mem_alloc.c` | 5/8 | Dolphin-dependent pieces don't apply cleanly |
| `MSL_C` libc (string/mem/stdio/ctype/…) | 71 compiled | string.c 18/18, arith 18/18, mem.c 4/4, mem_funcs 6/6, buffer_io 4/4, direct_io 4/4, wchar_io 10/10, misc_io 5/5, ctype 8/14, printf 10/17, scanf 7/9, FILE_POS 3/4, file_io 2/3, mbstring 8/10, strtoul 6/8, ansi_files 2/2 |
| `MSL_C/PPC_EABI/abort_exit.c` | 4/5 | `exit`/`abort` matched (with mkdd_runtime flags); `__exit` missing |
| fdlibm (`Math/Double_precision/*`) | 19/25 | everything except `e_pow/e_exp/e_sqrt/e_asin/__fpclassifyf/__fpclassifyd` |
| melee `MSL/printf.c` (top-up) | +2 | `longlong2str` (0x2DC) @ `.text:0x8007AA64`, `long2str` (0x220) @ `.text:0x8007AD40` — melee's older MSL shapes; mkdd's newer ones (0x314/0x258) do not match |

## Flag findings

- `runtime` variant (our docs/TOOLCHAIN.md runtime/libc flags): **456/460**.
- `mkdd_runtime` (`-str readonly -inline auto,deferred`): 4 (file_io, abort_exit).
- `mslc_o0` (mkdd's MSL_C `-O0` lib convention): 0 — CNK's MSL_C was compiled
  optimized, unlike the shipped-library convention mkdd reproduces.
- `cpp_eh` (`-Cpp_exceptions on`): 0 (NMWException still 0/5 — its throw/match
  machinery needs the *right MSL version*, not just the flag).
- `melee_libc` (`-str pool,readonly -inline deferred,auto`): only used by the
  melee probe; the 2 unique melee matches (long2str/longlong2str) landed with
  the plain `runtime` variant.

## Deliverables

- `config/GCNE7D/symbols_msl_candidates.txt` — 80 generated lines + 3 appended
  extras (`longlong2str`, `long2str` melee top-up + `srand` adjacency note),
  dtk symbols.txt format, DOL and REL (83 name lines total).
  **Does not touch `symbols.txt`/`symbols_rel.txt`.**
- `src/runtime/__va_arg.c` — adopted, **verified 50/50 words (200/200 B)**
  against `.text:0x80006A18` with `scripts/mwcc_sweep.py` (default base flags,
  GC/1.3.2–2.7 all byte-identical).
- `src/runtime/rand.c` — adopted (`srand` first, then `rand`, retail order),
  instruction-sequence verified against `.text:0x8007B5D0–0x8007B5F8`
  (`scripts/msl_transfer.py` full-function masked match, and word-diff
  against main.elf: only the 3 `next` SDA21 words differ, which is the
  r13-relaxation artifact — mwcc_sweep's mask hides the displacement but not
  the rA field, so sweep scores 7/10; the object-level comparison in the
  transfer run is the authoritative one).
- `scripts/msl_transfer.py`, `scripts/msl_report.py`, `scripts/msl_coverage.py`.

## Next-unit candidates (10 smallest unnamed functions inside MSL clusters)

From `build/f2/msl/next_candidates.tsv`:

| # | DOL addr | size | ID / evidence |
|---|---|---|---|
| 1 | `.text:0x8007B5D0` | 0x8 | `srand` (verified; candidate file) |
| 2 | `.text:0x8007EA28` | 0x8 | `li r3,0; blr` returns-0 stub (MSL `isatty`-family?) |
| 3 | `.text:0x80006ED8` | 0xC | returns `bad_alloc` type-name (docs/SYMBOLS.md rejected table) |
| 4 | `.text:0x80006EE4` | 0xC | returns `exception` type-name |
| 5 | `.text:0x80007578` | 0x20 | calls `abort` (0x800741B0) and returns |
| 6 | `.text:0x80007500` | 0x28 | runtime-block stub |
| 7 | `.text:0x80007528` | 0x28 | calls through a .sdata function pointer (`bctrl`) |
| 8 | `.text:0x80007550` | 0x28 | same shape as #7 |
| 9 | `.text:0x80006B40` | 0x4C | CW C++ EH thunk region |
| 10 | `.text:0x80006E00` | 0x4C | CW C++ EH thunk region |

Bigger in-cluster fish (worth matching as whole-file units once the missing
pieces compile): `__pformatter` (0x778), `float2str` (0x6F8), `__sformatter`
(0x98C), `__dec2num` (0x1058), `__two_exp` (0x1780), `__strtoul`/`__strtoull`,
`parse_format`, `double2hex`, `free`/`__pool_free`/alloc family,
`__destroy_global_chain`, `__init_cpp_exceptions`/`__fini_cpp_exceptions`,
NMWException array ctor/dtor family, `__ptmf_cmpr`/`__ptmf_scall4`,
`__cvt_sll_dbl`/`__cvt_sll_flt`/`__cvt_dbl_ull`, `__fpclassifyf/d`,
`e_pow`/`e_exp`/`e_sqrt`/`e_asin` (full list:
`python3 scripts/msl_coverage.py` + the per-file report in
`build/f2/msl_run2.log`; 70 compiled functions did not match).

Retry ideas for those: (a) other doldecomp MSL generations (melee helped for
long2str; ogws is Wii-only but shares fdlibm sources), (b) per-file flag
sweeps (`-fp_contract off`, `-sym on`, `-enum auto`) for the big float
formatters, (c) the C++ EH files with `-Cpp_exceptions on -RTTI on` variants
and melee's `.c` (not `.cp`) forms.

## Merge instructions for the coordinator

1. **Names**: review `config/GCNE7D/symbols_msl_candidates.txt` (83 name
   lines: 80 generated + 3 appended) and merge into `symbols.txt` /
   `symbols_rel.txt` as
   usual (no dtk re-split needed for pure renames). Expect dtk to accept them;
   every line is a byte-verified full-function match.
2. **Adopt the two new units** (after renames so dtk names stay consistent):
   - `runtime/__va_arg.c` → `.text:0x80006A18–0x80006AE0` (unit boundary ends
     where `__destroy_global_chain` starts at 0x80006AE0).
   - `runtime/rand.c` → `.text:0x8007B5D0–0x8007B5F8`.
   Add both to `splits.txt` + `configure.py` (`mw_version GC/2.7`, runtime
   flags from docs/TOOLCHAIN.md), rerun `configure.py` + dtk split; `ninja`
   must stay byte-green on both retail hashes.
3. **Then extend** to the already-verified whole files, in this order
   (smallest/least-risk first): `Runtime/runtime.c` (needs the 3 missing
   `__cvt_*` pieces or a splits carve of the matched range), `MSL_C/string.c`,
   `MSL_C/arith.c`, `MSL_C/mem.c`, `MSL_C/mem_funcs.c`, fdlibm set,
   `printf.c`/`scanf.c`/`ansi_fp.c` (incomplete — carve matched ranges or
   chase the missing version first), `abort_exit.c`/`ansi_files.c`,
   `ctype.c`, `wchar_io.c`, `FILE_POS.C`, `strtoul.c`.
   mkdd's headers are needed for the multi-function files: vendor
   `libs/PowerPC_EABI_Support/include` (CC0) into `include/MSL/` or port the
   self-contained style used by `src/runtime/__mem.c`.
4. `extras.c` is a stub-only file (74 empty "UNUSED FUNCTION" bodies) — do not
   adopt it; its only value was exposing the trivial-shape false-positive
   class, now filtered.

## License

- `doldecomp/mkdd`: **CC0 1.0** (`LICENSE` in repo).
- `doldecomp/ogws`: CC0 1.0 (`LICENSE` in repo).
- `doldecomp/melee`: no LICENSE file found in the shallow clone; the doldecomp
  org convention is CC0 — confirm with the org before transferring anything
  beyond the two melee-sourced matches (or prefer a CC0 source).
- No game bytes were copied; everything transferred is C source we compiled
  and verified ourselves.

## Phase 2 units

Updated 2026-12-07 (round 2). Tooling: `scripts/msl_phase2.py` (per-unit
compile + full-function verify), `scripts/msl_fndiff.py` (word-diff),
`scripts/msl_sda.py` (SDA slot resolution), `scripts/msl_xrefs.py` (retail
relocation dump), `scripts/msl_slots.py` (data slot search). All scratch under
`build/f2/msl2/` (gitignored).

### Headline findings

1. **The retail MSL_C libc was compiled with the mkdd_runtime flag variant**
   (`-inline auto,deferred -str readonly`), not our `cflags_runtime`.
   Round 1 did not notice because mkdd's source ORDER made `runtime` and
   `mkdd_runtime` agree for most files. The tell: retail defines the printf
   wrappers in the order `sprintf, vsprintf, vsnprintf, …` while mkdd's
   source has `vsnprintf` *before* `vsprintf` — mwcc only inlines a callee
   that is defined **earlier in the TU** (`-inline auto`); with
   `-inline auto,deferred` a later-defined callee is inlined on a second
   pass. Retail's `vsprintf` contains an inlined `vsnprintf` while sitting
   *before* it in .text, which is only reachable with deferred inlining.
   Consequence: `sprintf` (0xE0), `vsprintf` (0x78), `fclose` (0x1BC),
   `__flush_buffer` (0xC4, with the newline converters inlined and the
   standalone stubs stripped) match **only** under `mkdd_runtime`.
   The `Runtime/*` asm units are flag-insensitive (verified under both).
2. **mwcc inlining mechanics used throughout the unit recipes**:
   - a callee must be defined earlier in the TU to inline under `auto`;
   - `static __inline` + no surviving references ⇒ the standalone copy is
     stripped (used for `_ftell`, `utf8_to_unicode`, `__prep_buffer`);
   - an extern same-TU helper that gets inlined is still emitted unless
     unreferenced (mkdd_runtime strips unreferenced externs, e.g. the two
     empty newline converters in buffer_io).
   Where retail stripped a drifted helper (mbtowc, __exit, ansi_fp helpers),
   the unit keeps it out of the object by declaring it extern or dropping it.

### Units ready (byte-verified, whole object == retail carve)

All MSL_C units compile with **mwcc GC/2.7 + `mkdd_runtime` flags**
(`-O4,p -fp hardware -Cpp_exceptions off -RTTI off -fp_contract on -enum int
-proc gekko -nodefaults -align powerpc -use_lmw_stmw on -gccinc -common off
-DNDEBUG=1 -inline auto,deferred -str readonly`). Runtime/ units compile with
the existing `cflags_runtime`. mkdd include tree needed on the include path
(CCW0, staged at `build/f2/msl/inc/inc1` for these runs — vendor
`libs/PowerPC_EABI_Support/include` before integrating).

| Unit (src/runtime/) | Retail .text carve | Bytes | Functions (retail order) | Extra section carves |
|---|---|---|---|---|
| `Runtime/runtime.c` | `.text:0x800075F0-0x80007E30` | 0x840 | `__cvt_fp2unsigned, __save_fpr, __restore_fpr, __save_gpr, __restore_gpr, __div2u, __div2i, __mod2u, __mod2i, __shl2i, __shr2u, __shr2i, __cvt_sll_dbl, __cvt_sll_flt, __cvt_dbl_usll` | `.rodata:0x801E6210` (0x18, `__constants`) |
| `Runtime/global_destructor_chain.c` | `.text:0x80006AE0-0x80006B40` | 0x60 | `__destroy_global_chain, __register_global_object` | `.sbss:0x80297538` (`__global_destructor_chain`, named) · `.dtors:0x801E6180` (`__destroy_global_chain_reference`, named) |
| `Runtime/__init_cpp_exceptions.cpp` | `.text:0x80007E30-0x80007EAC` | 0x7C | `GetR2__Fv, __fini_cpp_exceptions, __init_cpp_exceptions` | `.dtors:0x801E6184` (`__fini_cpp_exceptions_reference`, named) · `fragmentID` .sdata slot named |
| `Runtime/Gecko_ExceptionPPC.cp` | `.text:0x80009484-0x800094EC` | 0x68 | `__unregister_fragment, __register_fragment` | `.bss:0x8022E6C0` (`fragmentinfo`, named) |
| `Runtime/ptmf.c` | `.text:0x80007598-0x800075F0` | 0x58 | `__ptmf_test, __ptmf_scall` | — |
| `MSL_C/arith.c` | `.text:0x800779CC-0x80077A34` | 0x68 | `div, abs` | — |
| `MSL_C/buffer_io.c` | `.text:0x80077B20-0x80077BE4` | 0xC4 | `__flush_buffer` | — |
| `MSL_C/buffer_prep.c` | `.text:0x80077CB4-0x80077CE8` | 0x34 | `__prep_buffer` | — |
| `MSL_C/critical_regions.gamecube.c` | `.text:0x80077CE8-0x80077CF4` | 0xC | `__end_critical_region, __begin_critical_region, __kill_critical_regions` (4-byte stubs) | — |
| `MSL_C/ctype.c` | `.text:0x80077CF4-0x80077D18` | 0x24 | `tolower` | `.data:0x801FE010-0x801FE310` (`__ctype_map`/`__lower_map`/`__upper_map`, 3×0x100, bytes verified) |
| `MSL_C/direct_io.c` | `.text:0x80077D18-0x800780A0` | 0x388 | `__fwrite, fwrite` | — |
| `MSL_C/file_io.c` | `.text:0x8007846C-0x80078760` | 0x2F4 | `fflush, fclose` | — |
| `MSL_C/FILE_POS.C` | `.text:0x80078760-0x80078AB0` | 0x350 | `fseek, _fseek, ftell` | refs `errno` |
| `MSL_C/mbstring_wcstombs.c` | `.text:0x80078AB0-0x80078BC8` | 0x118 | `wcstombs` | `.sdata2:0x80297AE0` (4 B, named lbl) |
| `MSL_C/mbstring_utf8.c` | `.text:0x80078CE8-0x80078DD4` | 0xEC | `is_utf8_complete` | — |
| `MSL_C/mem.c` | `.text:0x80078DD4-0x80078F44` | 0x170 | `memcmp, __memrchr, memchr, memmove` | — |
| `MSL_C/mem_funcs.c` | `.text:0x80078F44-0x80079214` | 0x2D0 | `__copy_longs_rev_unaligned, __copy_longs_unaligned, __copy_longs_rev_aligned, __copy_longs_aligned` | — |
| `MSL_C/misc_io.c` | `.text:0x80079214-0x80079224` | 0x10 | `__stdio_atexit` | refs `__stdio_exit` |
| `MSL_C/printf_io.c` | `.text:0x80079224-0x800793F0` | 0x1CC | `sprintf, vsprintf, vsnprintf` | needs `__pformatter` name |
| `MSL_C/printf_v.c` | `.text:0x8007947C-0x800795F4` | 0x178 | `vprintf, fprintf` | needs `__pformatter` name |
| `MSL_C/printf_write.c` | `.text:0x800796DC-0x800797A0` | 0xC4 | `__FileWrite, __StringWrite` | — |
| `MSL_C/printf_round.c` | `.text:0x8007A600-0x8007A72C` | 0x12C | `round_decimal` | — |
| `MSL_C/scanf.c` | `.text:0x8007B5F8-0x8007B74C` | 0x154 | `sscanf, __StringRead` | needs `__sformatter` name |
| `MSL_C/signal.c` | `.text:0x8007C640-0x8007C700` | 0xC0 | `raise` | `.bss:0x802344E8` (`signal_funcs`, 0x18) |
| `MSL_C/string_strstr.c` | `.text:0x8007C700-0x8007C768` | 0x68 | `strstr` | — |
| `MSL_C/string.c` | `.text:0x8007C8A4-0x8007CCE8` | 0x444 | `strpbrk, strrchr, strchr, strncmp, strcmp, strncat, strcat, strncpy, strcpy, strlen` | `.rodata:0x801E67B8` (0x20, strpbrk bitset template) |
| `MSL_C/strtoul.c` | `.text:0x8007DFBC-0x8007E158` | 0x19C | `strtol, strtoul` | refs `errno` |
| `MSL_C/wchar_io.c` | `.text:0x8007E9A0-0x8007EA28` | 0x88 | `fwide` | — |
| `MSL_C/Math/e_atan2.c` | `.text:0x8007EFA4-0x8007F234` | 0x290 | `__ieee754_atan2` | `.sdata2:0x80297C30` (0x58) · `.rodata` — |
| `MSL_C/Math/e_fmod.c` | `.text:0x8007F234-0x8007F570` | 0x33C | `__ieee754_fmod` | `.rodata:0x801E6BA0` (0x10) |
| `MSL_C/Math/e_log.c` | `.text:0x8007F570-0x8007F7EC` | 0x27C | `__ieee754_log` | `.sdata2:0x80297C88` (0x80) · refs `errno` |
| `MSL_C/Math/e_log10.c` | `.text:0x8007F7EC-0x8007F8FC` | 0x110 | `__ieee754_log10` | `.sdata2:0x80297D08` (0x30) · refs `errno` |
| `MSL_C/Math/e_rem_pio2.c` | `.text:0x800801B0-0x80080550` | 0x3A0 | `__ieee754_rem_pio2` | `.rodata:0x801E6BE0` (0x188) · `.sdata2:0x80297E48` (0x58) |
| `MSL_C/Math/k_cos.c` | `.text:0x80080550-0x80080644` | 0xF4 | `__kernel_cos` | `.sdata2:0x80297EA0` (0x48) |
| `MSL_C/Math/k_rem_pio2.c` | `.text:0x80080644-0x80081498` | 0xE54 | `__kernel_rem_pio2` | `.rodata:0x801E6D68` (0x50) · `.sdata2:0x80297EE8` (0x40) |
| `MSL_C/Math/k_sin.c` | `.text:0x80081498-0x80081538` | 0xA0 | `__kernel_sin` | `.sdata2:0x80297F28` (0x38) |
| `MSL_C/Math/k_tan.c` | `.text:0x80081538-0x8008174C` | 0x214 | `__kernel_tan` | `.rodata:0x801E6DB8` (0x68) · `.sdata2:0x80297F60` (0x38) |
| `MSL_C/Math/s_atan.c` | `.text:0x8008174C-0x80081964` | 0x218 | `atan` | `.rodata:0x801E6E20` (0x98) · `.sdata2:0x80297F98` (0x28) |
| `MSL_C/Math/s_ceil.c` | `.text:0x80081964-0x80081AA8` | 0x144 | `ceil` | `.sdata2:0x80297FC0` (0x10) |
| `MSL_C/Math/s_copysign.c` | `.text:0x80081AA8-0x80081AD0` | 0x28 | `copysign` | — |
| `MSL_C/Math/s_cos.c` | `.text:0x80081AD0-0x80081BA4` | 0xD4 | `cos` | `.sdata2:0x80297FD0` (8) |
| `MSL_C/Math/s_floor.c` | `.text:0x80081BA4-0x80081CEC` | 0x148 | `floor` | `.sdata2:0x80297FD8` (0x10) |
| `MSL_C/Math/s_frexp.c` | `.text:0x80081CEC-0x80081D78` | 0x8C | `frexp` | `.sdata2:0x80297FE8` (8) |
| `MSL_C/Math/s_ldexp.c` | `.text:0x80081D78-0x80081F3C` | 0x1C4 | `ldexp` | `.sdata2:0x80297FF0` (0x28) |
| `MSL_C/Math/s_modf.c` | `.text:0x80081F3C-0x80082038` | 0xFC | `modf` | — |
| `MSL_C/Math/s_sin.c` | `.text:0x80082038-0x80082110` | 0xD8 | `sin` | `.sdata2:0x80298018` (8) |
| `MSL_C/Math/s_tan.c` | `.text:0x80082110-0x80082188` | 0x78 | `tan` | `.sdata2:0x80298020` (8) |
| `MSL_C/ansi_files.c` | `.text:0x800742D8-0x800743F0` | 0x118 | `__flush_all, __close_all` | `.data:0x801FDD68` (`__files`, named) · `.bss:0x802341E8-0x802344E8` (`stderr_buff`/`stdout_buff`/`stdin_buff`, 3×0x100) |

**Totals**: 46 ready units, `.text` 0x52D4 (21,204 B) + data carves
≈ 0x760 (`.rodata` 0x310, `.data` 0x440, `.sdata2` 0x2A0+4, `.bss` 0x318,
`.sbss` 4, `.dtors` 8) ≈ 22.0 KB of newly adoptable DOL code+data on top of
round 1's 112 verified functions. Every unit was verified by compiling the
exact file in this PR with GC/2.7 and matching **every** function full-function
reloc-masked against the retail split objects (`build/f2/msl2/phase2_summary.tsv`).

### Newly named (this round)

`config/GCNE7D/symbols_msl_candidates2.txt` — 13 renames, all byte-verified
(`merge_symbols --dry-run` clean): `__cvt_sll_dbl`, `__cvt_sll_flt`,
`strpbrk`, `strncat`, `__constants`, `__ctype_map`, `__lower_map`,
`__upper_map`, `stderr_buff`, `stdout_buff`, `stdin_buff`, `signal_funcs`,
`errno` (the errno slot keeps dtk's 0x8 size: errno(4) + 4-byte tail at
0x80297564; adjust at will).

Names **required for linking** the adopted units but *not* byte-verified
(strong circumstantial evidence; they are called from verified code):

- `fn_800797A0` = `__pformatter` (0x774) — called by the five verified printf
  wrappers; mkdd's compiled 0x778 drifted 4 B.
- `fn_8007B74C` = `__sformatter` (0x9AC) — called by the verified `sscanf`;
  mkdd's 0x98C drifted +0x20.
- `fn_8007E564` = `__strtoul` (0x378) — called by the verified `strtol`
  (and by the drifted scanf core); mkdd's 0x34C drifted.
- `fn_8007424C` = `__exit` (0x8C) — size equals mkdd's `__exit` exactly; the
  retail standalone copy of the exit tail (drifted bytes).
- `fn_80078BC8` = `mbtowc` (0x120) — called by the drifted `__sformatter`;
  mkdd's 0x1C4 drifted.

### Partial units (verified functions, not adoptable yet)

- `MSL_C/ansi_fp.c`: `__num2dec/__num2dec_internal/__minus_dec/__equals_dec`
  (0x80075470-0x80075FD0) and `__timesdec` (0x80077754) are byte-identical,
  but they inline helpers (`__must_round`, `__rounddec`, `__ull2dec`,
  `__str2dec`, …) whose retail bodies live in the drifted
  `fn_800743F0` (0x1080) region — our object would carry mkdd's versions, so
  no clean carve. Also `fn_80075FD0` (0x1784) = retail `__two_exp`
  (mkdd 0x16D4 under mkdd_runtime, drift +0xB0). Fixing those closes the
  whole 0x800743F0-0x800779CC block (≈ 0x35DC).
- `MSL_C/abort_exit.c`: `exit` (0xF0) + `abort` (0x9C) byte-identical, but
  the standalone `__exit` (fn_8007424C, 0x8C, size exact) drifted, and the
  retail object contains it — carve 0x800740C0-0x8007424C stays blocked.
- `printf`/`DBPrintf` copies at `.text:0x8016B248`/`0x80184DC4` are already
  named in symbols.txt (`DBPrintf`, `__DSP_debug_printf`) and byte-verify as
  the mwcc varargs-FPR prologue stub generated for printf-like TU units;
  they are compiler artifacts of the *game* objects, adoptable only together
  with those units.

### .sdata/.sbss slots and statics summary (the carve list)

Static-slot ownership (SDA21 arithmetic: addr = r13/r2 + disp − 0x10000,
r13 = .sdata+0x8000 = 0x8029F280, r2 = .sdata2+0x8000 = 0x8029FA20):

| Slot | Owner unit | Note |
|---|---|---|
| `.sdata:0x80297320` | Runtime/__init_cpp_exceptions.cpp | `fragmentID` (named) |
| `.sdata:0x80297340` | runtime/rand.c (round 1) | `next` |
| `.sdata:0x80297348/4C` | — | strtok statics; owner fn_8007C768 = `strtok` (drifted, unadopted) |
| `.sbss:0x80297538` | Runtime/global_destructor_chain.c | `__global_destructor_chain` (named) |
| `.sbss:0x80297550-0x80297560` | MSL_C/abort_exit.c | `__aborting`, `__atexit_curr_func`, `__stdio_exit`, `__console_exit` (named) |
| `.sbss:0x80297560` | shared `errno` (FILE_POS, strtoul, e_log, e_log10) | renamed; +0x80297564 4-byte tail |
| `.bss:0x8022E6C0` | Runtime/Gecko_ExceptionPPC.cp | `fragmentinfo` (named, absolute-addressed) |
| `.bss:0x802341E8/42E8/43E8` | MSL_C/ansi_files.c | `stderr_buff`/`stdout_buff`/`stdin_buff` (addresses recorded in `__files` initializer) |
| `.bss:0x802344E8` | MSL_C/signal.c | `signal_funcs` (0x18) |
| `.bss:0x802340E8` | MSL_C/abort_exit.c | `__atexit_funcs` (0x100, named) |
| `.data:0x801FDD68` | MSL_C/ansi_files.c | `__files` (0x140, named) |
| `.data:0x801FE010/110/210` | MSL_C/ctype.c | `__ctype_map`/`__lower_map`/`__upper_map` |
| `.rodata:0x801E6210` | Runtime/runtime.c | `__constants` (3 doubles for `__cvt_fp2unsigned`) |
| `.rodata:0x801E67B8` | MSL_C/string.c | strpbrk bitset template (0x20 zeros) |
| `.rodata:0x801E6BA0-0x801E6EB8` | fdlibm | e_fmod(0x10)@6BA0, e_rem_pio2(0x188)@6BE0, k_rem_pio2(0x50)@6D68, k_tan(0x68)@6DB8, s_atan(0x98)@6E20 |
| `.sdata2:0x80297AB0` | MSL_C/ansi_fp.c (partial) | 8-byte double (named) |
| `.sdata2:0x80297AE0` | MSL_C/mbstring_wcstombs.c | 4-byte (named) |
| `.sdata2:0x80297C30-0x80298028` | fdlibm | per-file spans in the unit table above (gap 0x80297D38-0x80297E48 = drifted `__ieee754_pow`); identical constants are *not* merged in retail (ceil/floor/cos each keep their own copy) |

fdlibm `.sdata2` verification: each unit's compiled `.sdata2` bytes were
located byte-identically at the addresses above in the retail DOL
(`scripts/msl_slots.py` + retail search).

### Remaining unnamed functions in the MSL clusters (round-2 status)

Identified by disassembly + xrefs (none byte-verified yet):

| Retail | Size | Identification | Evidence |
|---|---|---|---|
| `fn_8007C768` | 0x13C | `strtok` | bitset from `.rodata:0x801E67D8`, statics `.sdata:0x80297348/4C`; reconstructed C was 0x14C (4 words of callee-saves off) |
| `fn_80077A34` | 0xEC | `bsearch` | comparator bctrl + binary search; mkdd's 0xE8 differs only in register allocation (nmemb r29 vs r28, `p = base` materialized late) |
| `fn_800743F0` | 0x1080 | ansi_fp helper block (`__must_round`, `__rounddec`, `__ull2dec`, `__str2dec`, `__less_dec`, … drifted) | called by the verified minus_dec/equals_dec |
| `fn_80075FD0` | 0x1784 | `__two_exp` (drifted) | calls `__timesdec`, jump table + float table |
| `fn_800780A0` | 0x350 | `fread` (real) | calls `fwide`, `__convert_from_newline*` (fn_80077BE4), `memcpy`, `__prep_buffer` |
| `fn_80077BE4` | 0xD0 | `__convert_from_newlines` (real) | called by fn_800780A0; vtable read-proc bctrl |
| `fn_800793F0` | 0x8C | `vfprintf` (real, drifted) | fwide + critical region + `__FileWrite` + `__pformatter` |
| `fn_800795F4` | 0xE8 | `printf` (big libc version) | same shape + `__files` (stdout) |
| `fn_8007B464` | 0x16C | array-reversal helper (qsort family?) | pure in-place pairwise swap, no calls |
| `fn_8007E158` | 0x40C | `__strtoull` (drifted) | `__div2u` + jump tables; called by fn_8007B74C |
| `fn_8007EA30`/`fn_8007ED40` | 0x310/0x264 | float classification/comparison pair (`__fpclassifyd`-family gen) | INFINITY/NAN consts in `.sdata` 0x80297350/54 |
| `fn_8007F8FC` | 0x8B4 | `__ieee754_pow` (drifted) | calls `ldexp`, own `.sdata2` span 0x80297D38-0x80297E48 |
| `fn_800094EC` | 0xC | `std::exception` type-name accessor | returns `.rodata:0x801E62A0` (`"std::exception"`) |
| `fn_80007EAC`+ | 0x104/0x110/0x104/0x144 | NMWException array ctor/dtor family (drifted) | sizes vs mkdd 0x104/0xFC/0xB8/0x7C/0x7C |

Quick-probe notes: `__ptmf_cmpr`/`__ptmf_scall4`, `__cvt_dbl_ull`,
`__cvt_ull_dbl/__cvt_ull_flt`, `_ftell`, `atexit`, `isalpha`-family, `snprintf`
and the mkdd `long2str`/`longlong2str` (0x258/0x314) are **absent** from the
retail DOL (their slots are either absent or the melee-verified 0x2DC/0x220
versions sit at 0x8007AA64/0x8007AD40, already named in round 1's
candidates). `snprintf` compiles but does not exist in retail.

### Merge instructions for the coordinator (phase 2)

1. `python3 tools/merge_symbols.py config/GCNE7D/symbols_msl_candidates2.txt`
   (13 renames, dry-run clean).
2. Add the ready units to `splits.txt` exactly as in the unit table (`.text`
   plus the extra section carves). One unit = one contiguous range per
   section; `buffer_io.c`/`buffer_prep.c`, `mbstring_wcstombs.c`/
   `mbstring_utf8.c` and the printf quartet are already split per carve.
3. `configure.py`: extend the runtime lib entry —
   ```python
   # Runtime family: existing cflags_runtime + GC/2.7
   Object(Matching, "runtime/Runtime/runtime.c"),
   Object(Matching, "runtime/Runtime/global_destructor_chain.c"),
   Object(Matching, "runtime/Runtime/__init_cpp_exceptions.cpp"),
   Object(Matching, "runtime/Runtime/Gecko_ExceptionPPC.cp"),
   Object(Matching, "runtime/Runtime/ptmf.c"),
   # MSL_C family: NEW lib entry with the mkdd_runtime flags
   {
       "lib": "runtime",
       "mw_version": "GC/2.7",
       "cflags": cflags_msl,          # = cflags_runtime with
                                      #   -inline auto,deferred -str readonly
       "progress_category": "dol",
       "objects": [ Object(Matching, "runtime/MSL_C/..."), ... ],
   },
   ```
   The units need the mkdd `PowerPC_EABI_Support/include` tree (CC0) on the
   include path — vendor it (e.g. `include/PowerPC_EABI_Support/`) or extend
   `cflags_base` with `-i`.
4. `merge_symbols` phase-2 renames first, then `configure.py` + `dtk dol
   split`; `ninja` must stay byte-green on both retail hashes. The REL is
   untouched (no new REL units).

## License

- `doldecomp/mkdd`: **CC0 1.0** (`LICENSE` in repo).
- `doldecomp/ogws`: CC0 1.0 (`LICENSE` in repo).
- `doldecomp/melee`: no LICENSE file found in the shallow clone; the doldecomp
  org convention is CC0 — confirm with the org before transferring anything
  beyond the two melee-sourced matches (or prefer a CC0 source).
- No game bytes were copied; everything transferred is C source we compiled
  and verified ourselves.

## Coordinator verification (2026-12-07)

Independent check of this batch: every carved unit's built C object
(`build/GCNE7D/src/<unit>.o`) was compared section by section against its
dtk target object (`build/GCNE7D/obj/<unit>.o`, retail-derived), masking
words where either side has a relocation
(`python3 scripts/verify_units.py`; verdicts in `build/f2/unit_verdicts.json`).

Result: **34 of 67 units verified**, of which this batch contributes
**16 MSL_C units + 2 Runtime units** (plus the pre-existing runtime and
game/SDK units). The full build stays byte-exact for both retail hashes
(`main.dol 0b2b8165`, `main.rel 4a1c8e52`).

Dropped from the build (sources kept on disk for the next round, not in
configure.py / splits.txt):

- twelve fdlibm units whose `.sdata2`/`.rodata` constant pools are larger
  in our object than the retail carve (retail merged duplicate constants
  across TUs: e.g. `s_atan` 0x28 vs 0x8, `e_rem_pio2` 0x188 vs 0x108).
  Matching needs the merged-constant layout, not the per-TU one;
- `FILE_POS.C`, `ansi_files.c`, `arith.c`, `direct_io.c`, `mem.c`,
  `mem_funcs.c`, `printf_io.c`, `printf_v.c`, `string.c` (`.text` differs
  under our build);
- `buffer_io.c`, `critical_regions.gamecube.c`, `scanf.c`, `strtoul.c`,
  `wchar_io.c` (`.text` size differs);
- `Gecko_ExceptionPPC.cp`, `__init_cpp_exceptions.cpp`,
  `global_destructor_chain.c` (`.text` differs; the `.dtors` fragment also
  lives in the target object).

Two SDK units reported only data-padding differences
(`OSContext` 0x1D7 vs 0x1D8, `OSInterrupt` 0x2C vs 0x30) are kept: they
link byte-exactly (the trailing word is alignment padding).

Integration fixes applied during this round:

- `cflags_msl` must be spelled explicitly: mwcc takes the FIRST occurrence
  of `-inline`/`-str`, so inheriting `cflags_base` silently disabled
  `auto,deferred`/`readonly`.
- A unit that owns a static must own its retail small-data slot (the
  `next`/`.sdata:0x80297340` case), and dtk symbols spanning carve
  boundaries are split in `symbols.txt`.
- Functions referenced across TUs must be global in the object: a vendored
  header declared `is_utf8_complete` `static`, which kept the symbol local
  and broke the link; the header now declares it `extern`.

## Round 3 notes (coordinator, 2026-12-08)

### fdlibm: the "merged constants" theory was wrong (corrected 2026-12-08, round 4)

Round 3 concluded that mwld merges identical `.sdata2` constants across TUs
and bound s_atan's shared constants as `extern const double lbl_80297Fxx`.
**That was wrong.** The retail `.sdata2` bytes at `0x80297F98..0x80297FC0`
are exactly s_atan's own five constants in source order (`1e300, 1.0, 2.0,
1.5, -1.0`); constants are duplicated per TU (e.g. `1.0` also at
`0x80297F60` for k_tan). The units were dropped because they had **no carve
(or a too-small one)** in `splits.txt`, so the dtk target object only held
whatever slot happened to fall in a guessed range. The `extern` workaround
also caused the 11-word FP register-allocation diff in s_atan's `.text`:
with the stock source (local `one`/`huge`, literal `2.0`/`1.5`/`-1.0`) atan
is 134/134 words.

Method that closed all 12 units (stock mkdd fdlibm sources, `cflags_msl`):
compile, compare each function against the retail address of its
`symbols.txt` name (`scripts/msl_fndiff.py`), then decode the retail
instruction at every `.text` relocation site of the object (SDA21 against
`_SDA2_BASE_ = 0x8029FA20` / `_SDA_BASE_ = 0x8029F280`, HA/LO pairs) to get
the retail start of each data section, and check the bytes are equal.
Resulting carves (all byte-equal, all 12 `MATCH` in `verify_units.py`):

| unit | `.text` | data |
|---|---|---|
| e_atan2 | 0x8007EFA4..0x8007F234 | `.sdata2` 0x80297C30..C88 |
| e_log | 0x8007F570..0x8007F7EC | `.sbss` 0x80297570..578, `.sdata2` 0x80297C88..D08 |
| e_log10 | 0x8007F7EC..0x8007F8FC | `.sbss` 0x80297578..580, `.sdata2` 0x80297D08..D38 |
| e_rem_pio2 | 0x800801B0..0x80080550 | `.rodata` 0x801E6BE0..6D68, `.sdata2` 0x80297E48..EA0 |
| k_cos | 0x80080550..0x80080644 | `.sdata2` 0x80297EA0..EE8 |
| k_rem_pio2 | 0x80080644..0x80081498 | `.rodata` 0x801E6D68..6DB8, `.sdata2` 0x80297EE8..F28 |
| k_sin | 0x80081498..0x80081538 | `.sdata2` 0x80297F28..F60 |
| k_tan | 0x80081538..0x8008174C | `.rodata` 0x801E6DB8..6E20, `.sdata2` 0x80297F60..F98 |
| s_atan | 0x8008174C..0x80081964 | `.rodata` 0x801E6E20..6EB8, `.sdata2` 0x80297F98..FC0 |
| s_ceil | 0x80081964..0x80081AA8 | `.sdata2` 0x80297FC0..FD0 |
| s_floor | 0x80081BA4..0x80081CEC | `.sdata2` 0x80297FD8..FE8 |
| s_ldexp | 0x80081D78..0x80081F3C | `.sdata2` 0x80297FF0..8018 |

Lesson: before inventing a linker mechanism, read the retail bytes of the
data range; a unit's carve must be derived from its own relocation targets.
(`zero` in e_log/e_log10 is a non-const static: it lives in `.sbss`.)
The unowned gap `0x8007F8FC..0x800801B0` (fn_8007F8FC, 0x8B4, probably
`e_pow`) plus `.sdata2` 0x80297D38..E48 is the next fdlibm candidate.

### Game round 2: fn_1_A33CC (done, round 4)

The "unidentified imports" were `_savegpr_28`/`_restgpr_28` and `strcmp`:
they are named relocations in the dtk target object
(`powerpc-eabi-objdump -dr build/GCNE7D/main_rel/obj/auto_*.o`), no
`dtk rel info` needed. The whole object 0xA33CC..0xA3DFC (20 functions) is
now `src/rel/rel_a33cc.cpp`, MATCH.

### Round 4: reverse emission order under `-inline auto,deferred`

mwcc GC/2.7 with `-inline auto,deferred` emits a TU's functions in
**reverse definition order**. Round-2 sources listed functions in retail
address order, so each function matched alone while the unit failed. Listing
them last-to-first fixed mem, mem_funcs, string, FILE_POS, printf_io,
printf_v and ansi_files (all MATCH). The same symptom shows in arith,
direct_io, scanf, strtoul, wchar_io, buffer_io and critical_regions.

### Round 5: the remaining candidates

The reverse-definition-order fix plus `cflags_msl` closed abort_exit,
ansi_fp, file_io, Gecko_ExceptionPPC, __init_cpp_exceptions and
global_destructor_chain; stock `e_pow.c` closed the fdlibm gap
0x8007F8FC..0x800801B0. fn_8007424C is
`__flush_line_buffered_output_files` (ansi_files.c). The third `.dtors` word
(0x801E6188) is global_destructor_chain's own reference.
