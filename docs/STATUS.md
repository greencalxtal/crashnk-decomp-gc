# Project Status

Updated: 2026-12-07 (F0/F1 complete; F2 in progress).

## Verified Hashes

| File | SHA-1 | Status |
| --- | --- | --- |
| `orig/GCNE7D/sys/main.dol` | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` | retail |
| `orig/GCNE7D/sys/main.rel` | `4a1c8e528035f18103d27bf77ce25026c8748e25` | retail |
| `build/GCNE7D/main.dol` | `0b2b8165a8cbc8770a47bf3d7c732072a61233ef` | **match** |
| `build/GCNE7D/main_rel/main_rel.rel` | `4a1c8e528035f18103d27bf77ce25026c8748e25` | **match** |

## Installed Toolchain (`build/`, gitignored)

| Tool | Version |
| --- | --- |
| dtk | 1.9.1 (`3eb7314`) |
| gc-wii-binutils | 2.42 |
| CodeWarrior GC | `compilers_20251118` (`build/compilers/GC/*`) |
| wibo | 1.0.0 |
| objdiff-cli | 3.5.1 |

Reproducible setup: `scripts/fetch_tools.sh` (uses `tools/download_tool.py`).

## Pipeline

- `scripts/extract_iso.py`: stdlib FST parser for the NKit ISO; writes `orig/GCNE7D/sys/main.dol`, `main.rel`, and `files.txt` (6,357 entries), validates SHA-1s.
- `dtk dol config` + `dtk dol split`: 22,049 functions, 1,285 objects (78 DOL + 1,207 REL). 100% byte coverage in splits, zero overlaps.
- `python3 configure.py` + `ninja`: generates `build.ninja`, `objdiff.json`, `compile_commands.json`, `build/GCNE7D/report.json`, and `build/GCNE7D/ok`.

## Baseline Findings (F1)

1. **`mwld` 1.3.2 cannot link the REL:** Above ~1,170 objects it fails with `'<obj>.o' is not a valid library file` (`mwld` 2.7 and 3.0a5 succeed). Fix: `linker_version_by_module = {1: "GC/2.7"}` in `configure.py` (DOL stays on `1.3.2`, which matches).
2. **REL section indices:** Retail REL places `.text` at section index 3 (`.ctors` 4 ... `.bss` 8), whereas `mwld` ELF placed them at 1..6. `dtk` 1.9.1 does not remap indices (`match_section_index` is a TODO). Fix: `asm/pad_sections.s` + `config/GCNE7D/module_ldscript.tpl` add two empty pad sections before `.text`.
3. **2 recovered HA/LO relocations:** Retail REL has them at `.text:0x135D2A`/`0x135D32` targeting section 2 + addend `0x24F0` (empty section-table entry artifact). `add_relocations` in `config.yml` recreates them pointing to `dtk_pad2 + 0x24F0`.

With these fixes, both `main.dol` and `main.rel` match retail byte-for-byte (header, section table, imports, and 79,853 relocation records).

## Next Step

F2: Disambiguate `mwcc` 1.3.2–2.7 family and compiler flags on seed functions; lock the winning configuration in `configure.py` and `docs/TOOLCHAIN.md`.
