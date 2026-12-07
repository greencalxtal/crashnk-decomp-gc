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
