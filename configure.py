#!/usr/bin/env python3

###
# Generates build files for Crash Nitro Kart (GCNE7D).
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path

from tools.find_twins import write_sources as write_twin_sources
from tools.normalize_splits import (
    sync_generated_splits_back,
    write_generated_config,
    write_normalized_splits,
)
from tools.project import (
    Object,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GCNE7D",  # 0 - Crash Nitro Kart (USA)
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--toolchain",
    choices=["mw"],
    default="mw",
    help="compiler/linker profile (default: mw)",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()


def _needs_regen(output_path: Path, *input_paths: Path) -> bool:
    if not output_path.exists():
        return True
    output_mtime = output_path.stat().st_mtime_ns
    for input_path in input_paths:
        if input_path.exists() and input_path.stat().st_mtime_ns > output_mtime:
            return True
    return False


config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
config.objdiff_build_target = True
config.objdiff_build_base = True
if not is_windows():
    config.wrapper = args.wrapper

# Use the toolchain fetched by scripts/fetch_tools.sh when present.
_tools = Path("build") / "tools"
if config.dtk_path is None and (_tools / "dtk").is_file():
    config.dtk_path = _tools / "dtk"
if config.objdiff_path is None and (_tools / "objdiff-cli").is_file():
    config.objdiff_path = _tools / "objdiff-cli"
if config.binutils_path is None and (_tools / "binutils").is_dir():
    config.binutils_path = _tools / "binutils"
if config.compilers_path is None and (Path("build") / "compilers").is_dir():
    config.compilers_path = Path("build") / "compilers"
if not is_windows() and config.wrapper is None and (_tools / "wibo").is_file():
    config.wrapper = _tools / "wibo"

# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions (pinned; see scripts/fetch_tools.sh)
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.9.1"
config.objdiff_tag = "v3.5.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
source_config_path = Path("config") / config.version / "config.yml"
source_splits_path = Path("config") / config.version / "splits.txt"
generated_config_path = Path("config") / config.version / "config.generated.yml"
generated_splits_path = Path("config") / config.version / "splits.generated.txt"
normalize_tool_path = Path("tools") / "normalize_splits.py"
if generated_splits_path.exists() and source_splits_path.exists():
    if generated_splits_path.stat().st_mtime_ns > source_splits_path.stat().st_mtime_ns:
        sync_generated_splits_back(source_splits_path, generated_splits_path)
if _needs_regen(generated_splits_path, source_splits_path, normalize_tool_path):
    write_normalized_splits(source_splits_path, generated_splits_path)
if _needs_regen(generated_config_path, source_config_path, generated_splits_path, normalize_tool_path):
    write_generated_config(source_config_path, generated_config_path, generated_splits_path)

config.config_path = generated_config_path
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")
if args.map:
    config.ldflags.append("-mapunused")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = [
    source_config_path,
    source_splits_path,
    normalize_tool_path,
]

# Optional numeric ID for decomp.me preset
config.scratch_preset_id = None

project_root = Path(__file__).resolve().parent
project_include_dir = project_root / "include"
project_build_include_dir = project_root / "build" / config.version / "include"

# Base flags, common to most GC/Wii games.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    # NOTE: no -i include dirs here: the SDK/MSL units use the vendored
    # include/sdk tree (-I- -Iinclude/sdk ...) and the repo include/ tree
    # conflicts with it (double size_t). Libraries that need repo headers
    # add their own -i/-I flags.
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks runtime/library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
    "-I-",
    "-Iinclude/sdk",
    "-Iinclude/sdk/msl",
]

# MSL C library (mkdd_runtime variant): CNK's MSL_C was built with deferred
# inlining and -str readonly (docs/MSL_TRANSFER.md "Phase 2 units" —
# vsprintf inlines the later-defined vsnprintf, only possible with
# auto,deferred). Explicit list: mwcc takes the FIRST occurrence of a flag,
# so duplicating -inline/-str from cflags_base would disable the variant.
cflags_msl = [
    "-O4,p",
    "-fp", "hardware",
    "-Cpp_exceptions", "off",
    "-RTTI", "off",
    "-fp_contract", "on",
    "-enum", "int",
    "-proc", "gekko",
    "-nodefaults",
    "-align", "powerpc",
    "-use_lmw_stmw", "on",
    "-gccinc",
    "-common", "off",
    "-DNDEBUG=1",
    "-inline", "auto,deferred",
    "-str", "readonly",
    "-I-",
    "-Iinclude/sdk",
    "-Iinclude/sdk/msl",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

# Alchemy engine (DOL): the DOL base flags without small data (no engine code
# uses r13). `-O4` instead of `-O4,p`: with ,p mwcc saves three callee
# registers with plain `stw`, retail uses `_savegpr_29` (ig/igArenaMemoryPool_c.cpp).
# mwcc takes the first -O flag, so the base one is removed here. E2's units
# were matched with `-O4,s` (size); the flag is kept per lib if they need it.
cflags_engine = [
    *[flag for flag in cflags_base if flag != "-O4,p"],
    "-O4",
    "-sdata 0",
    "-sdata2 0",
    "-Iinclude",
]

# Dolphin SDK (2003 drop). Objects compiled by Nintendo with the 1.2.5n
# family, *not* with the game's {2.5,2.6,2.7} compiler: the SDK pre-dates it
# (see docs/SDK_TRANSFER.md "Phase 2 units"). Include dirs must be spelled
# `-I- -I<dir>` (attached); `-i`/`-I <dir>` are ignored by mwcceppc GC.
cflags_sdk = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    "-RTTI off",
    "-maxerrors 1",
    "-fp fmadd",
    "-fp_contract off",
    "-str reuse",
    "-char signed",
    "-common off",
    "-use_lmw_stmw on",
    "-nosyspath",
    "-I-",
    "-Iinclude/sdk",
    "-Iinclude/sdk/msl",
]

# Linker (Metrowerks mwldeppc)
# The DOL matches byte-exactly with GC/1.3.2. mwld 1.3.2 cannot link the REL
# (fails past ~1170 objects), so the REL module uses mwld 2.7 instead.
config.linker_version = "GC/1.3.2"
config.linker_version_by_module = {
    1: "GC/2.7",  # main.rel
}

Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked


# Functionally decompiled but not byte-matching (docs/EQUIVALENT.md). The unit
# must define all of its functions: it links only with --non-matching, and
# `ninja progress` counts it as functionally decompiled in both modes.
def Equivalent(name, **options):
    return Object(config.non_matching, name, equivalent=True, **options)


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


# Progress categories: tools/project.py already adds "DOL" and "Modules" (the
# REL) and tags every unit. Do not set progress_category on a lib: tagging a
# unit "dol" again counts its bytes twice.
config.warn_missing_config = False
config.warn_missing_source = False
config.rel_strip_partial = True
config.shift_jis = False

# C/C++ objects go here as they are written. Until then every unit links from
# the original objects extracted by `dtk dol split`.
#
# Example:
#   {
#       "lib": "runtime",
#       "mw_version": "GC/1.3.2",
#       "cflags": cflags_runtime,
#       "objects": [
#           Object(NonMatching, "runtime/__start.c"),
#       ],
#   },
config.libs = [
    {
        "lib": "runtime",
        # F2 round 5: engine/runtime code is mwcc {2.5,2.6,2.7} (2.0 and older
        # refuted on retail bytes); GC/2.7 is the chosen representative and
        # matches the REL's mwld GC/2.7. runtime/__mem.c ties family-wide.
        "mw_version": "GC/2.7",
        "cflags": cflags_runtime,
        "objects": [
            Object(Matching, "runtime/__mem.c"),
            Object(Matching, "runtime/__va_arg.c"),
            Object(Matching, "runtime/rand.c"),
            Object(Matching, "runtime/Runtime/ptmf.c"),
            Object(Matching, "runtime/Runtime/runtime.c"),
        ],
    },
    {
        "lib": "msl_c",
        # CNK's MSL_C libc: mkdd_runtime flags (deferred inlining,
        # -str readonly) — see docs/MSL_TRANSFER.md "Phase 2 units".
        "mw_version": "GC/2.7",
        "cflags": cflags_msl,
        "objects": [
            Object(Matching, "runtime/MSL_C/buffer_prep.c"),
            Object(Matching, "runtime/MSL_C/ctype.c"),
            Object(Matching, "runtime/MSL_C/mbstring_wcstombs.c"),
            Object(Matching, "runtime/MSL_C/mbstring_utf8.c"),
            Object(Matching, "runtime/MSL_C/ansi_files.c"),
            Object(Matching, "runtime/MSL_C/FILE_POS.C"),
            Object(Matching, "runtime/MSL_C/mem.c"),
            Object(Matching, "runtime/MSL_C/mem_funcs.c"),
            Object(Matching, "runtime/MSL_C/printf_io.c"),
            Object(Matching, "runtime/MSL_C/printf_v.c"),
            Object(Matching, "runtime/MSL_C/string.c"),
            Object(Matching, "runtime/MSL_C/arith.c"),
            Object(Matching, "runtime/MSL_C/buffer_io.c"),
            Object(Matching, "runtime/MSL_C/critical_regions.gamecube.c"),
            Object(Matching, "runtime/MSL_C/direct_io.c"),
            Object(Matching, "runtime/MSL_C/scanf.c"),
            Object(Matching, "runtime/MSL_C/strtoul.c"),
            Object(Matching, "runtime/MSL_C/wchar_io.c"),
            Object(Matching, "runtime/MSL_C/misc_io.c"),
            Object(Matching, "runtime/MSL_C/printf_write.c"),
            Object(Matching, "runtime/MSL_C/printf_round.c"),
            Object(Matching, "runtime/MSL_C/signal.c"),
            Object(Matching, "runtime/MSL_C/string_strstr.c"),
            Object(Matching, "runtime/MSL_C/Math/e_atan2.c"),
            Object(Matching, "runtime/MSL_C/Math/e_fmod.c"),
            Object(Matching, "runtime/MSL_C/Math/e_log.c"),
            Object(Matching, "runtime/MSL_C/Math/e_log10.c"),
            Object(Matching, "runtime/MSL_C/Math/e_rem_pio2.c"),
            Object(Matching, "runtime/MSL_C/Math/k_cos.c"),
            Object(Matching, "runtime/MSL_C/Math/k_rem_pio2.c"),
            Object(Matching, "runtime/MSL_C/Math/k_sin.c"),
            Object(Matching, "runtime/MSL_C/Math/k_tan.c"),
            Object(Matching, "runtime/MSL_C/Math/s_atan.c"),
            Object(Matching, "runtime/MSL_C/Math/s_ceil.c"),
            Object(Matching, "runtime/MSL_C/Math/s_copysign.c"),
            Object(Matching, "runtime/MSL_C/Math/s_cos.c"),
            Object(Matching, "runtime/MSL_C/Math/s_floor.c"),
            Object(Matching, "runtime/MSL_C/Math/s_frexp.c"),
            Object(Matching, "runtime/MSL_C/Math/s_ldexp.c"),
            Object(Matching, "runtime/MSL_C/Math/s_modf.c"),
            Object(Matching, "runtime/MSL_C/Math/e_pow.c"),
            Object(Matching, "runtime/MSL_C/abort_exit.c"),
            Object(Matching, "runtime/MSL_C/ansi_fp.c"),
            Object(Matching, "runtime/MSL_C/file_io.c"),
            Object(Matching, "runtime/Runtime/global_destructor_chain.c"),
            Object(Matching, "runtime/Runtime/__init_cpp_exceptions.cpp"),
            Object(Matching, "runtime/Runtime/Gecko_ExceptionPPC.cp"),
            Object(Matching, "runtime/MSL_C/Math/s_sin.c"),
            Object(Matching, "runtime/MSL_C/Math/s_tan.c"),
        ],
    },
    {
        "lib": "engine",
        "mw_version": "GC/2.7",
        "cflags": cflags_engine,
        "objects": [
            Object(Matching, "ig/igArenaMemoryPool_b.cpp"),
            Object(Matching, "ig/igArenaMemoryPool_c.cpp"),
            Object(Matching, "ig/igArenaMemoryPool.cpp"),
            Object(Matching, "ig/igMeta_80010750.cpp"),
            Object(Matching, "ig/igMeta_8001C37C.cpp"),
            Equivalent("ig/igMeta_800130FC.cpp"),
            Object(Matching, "ig/igMeta_80101E10.cpp"),
            Object(Matching, "ig/igMeta_80114F34.cpp"),
            Object(Matching, "ig/igMeta_80135F80.cpp"),
            Object(Matching, "ig/igMeta_80067AB8.cpp"),
            Object(Matching, "ig/igMeta_8009F94C.cpp"),
            Object(Matching, "ig/igMeta_80127310.cpp"),
            Object(Matching, "ig/igMeta_8008E524.cpp"),
            Object(Matching, "ig/igMeta_800959EC.cpp"),
            Object(Matching, "ig/igMeta_801483D8.cpp"),
            Object(Matching, "ig/igMeta_800877DC.cpp"),
            Object(Matching, "ig/igMeta_800936D8.cpp"),
            Object(Matching, "ig/igMeta_800FCEE4.cpp"),
            Object(Matching, "ig/igMeta_80101DC4.cpp"),
            Object(Matching, "ig/igMeta_8010CDDC.cpp"),
            Object(Matching, "ig/igMeta_80115008.cpp"),
            Object(Matching, "ig/igMeta_80136034.cpp"),
            Object(Matching, "ig/igMeta_80090938.cpp"),
            Object(Matching, "ig/igMeta_80096B48.cpp"),
            Object(Matching, "ig/igMeta_800977AC.cpp"),
            Object(Matching, "ig/igMeta_80148368.cpp"),
            Object(Matching, "ig/igMeta_80012F64.cpp"),
            Equivalent("ig/igMeta_80014830.cpp"),
            Object(Matching, "ig/igMeta_8009382C.cpp"),
            Object(Matching, "ig/igMeta_80094BA4.cpp"),
            Object(Matching, "ig/igMeta_80096C40.cpp"),
            Object(Matching, "ig/igMeta_8009A394.cpp"),
            Object(Matching, "ig/igMeta_8009BE90.cpp"),
            Object(Matching, "ig/igMeta_801CC6C8.cpp"),
            Object(Matching, "ig/igMeta_801CC6F0.cpp"),
            Object(Matching, "ig/igMeta_801CC718.cpp"),
            Object(Matching, "ig/igMeta_801CC740.cpp"),
            Object(Matching, "ig/igMeta_8008C560.cpp"),
            Object(Matching, "ig/igMeta_800930C0.cpp"),
            Object(Matching, "ig/igMeta_800947D4.cpp"),
            Object(Matching, "ig/igMeta_801AFAF4.cpp"),
            Object(Matching, "ig/igMeta_801AFB20.cpp"),
            Object(Matching, "ig/igMeta_8006EA40.cpp"),
            Object(Matching, "ig/igMeta_8006EA68.cpp"),
            Object(Matching, "ig/igMeta_80100118.cpp"),
            Object(Matching, "ig/igMeta_80114ED8.cpp"),
            Object(Matching, "ig/igMeta_801984C0.cpp"),
            Object(Matching, "ig/igMeta_801984E4.cpp"),
            Object(Matching, "ig/igMeta_801985E0.cpp"),
            Object(Matching, "ig/igMeta_80198604.cpp"),
            Object(Matching, "ig/igMeta_8019865C.cpp"),
            Object(Matching, "ig/igMeta_80198680.cpp"),
            Object(Matching, "ig/igMeta_801986A4.cpp"),
            Object(Matching, "ig/igMeta_801986C8.cpp"),
            Object(Matching, "ig/igMeta_801986EC.cpp"),
            Object(Matching, "ig/igMeta_80198710.cpp"),
            Object(Matching, "ig/igMeta_80198734.cpp"),
            Object(Matching, "ig/igMeta_80198758.cpp"),
            Object(Matching, "ig/igMeta_8006BE44.cpp"),
            Object(Matching, "ig/igMeta_80143354.cpp"),
            Object(Matching, "ig/igMeta_80143378.cpp"),
            Object(Matching, "ig/igMeta_8014339C.cpp"),
            Object(Matching, "ig/igMeta_801486B4.cpp"),
            Object(Matching, "ig/igMeta_801486E4.cpp"),
            Object(Matching, "ig/igMeta_80148714.cpp"),
            Object(Matching, "ig/igMeta_80148738.cpp"),
            Object(Matching, "ig/igMeta_80148768.cpp"),
            Object(Matching, "ig/igMeta_801DF614.cpp"),
            Object(Matching, "ig/igMeta_801DF638.cpp"),
            Object(Matching, "ig/igMeta_801DF65C.cpp"),
            Object(Matching, "ig/igMeta_801DFADC.cpp"),
            Object(Matching, "ig/igMeta_801DFB00.cpp"),
            Object(Matching, "ig/igMeta_801DFB24.cpp"),
            Object(Matching, "ig/igMeta_8006EA1C.cpp"),
            Object(Matching, "ig/igMeta_8006EB0C.cpp"),
            Object(Matching, "ig/igMeta_80198478.cpp"),
            Object(Matching, "ig/igMeta_8019849C.cpp"),
            Object(Matching, "ig/igMeta_801A5DCC.cpp"),
            Object(Matching, "ig/igMeta_800095F0.cpp"),
            Object(Matching, "ig/igMeta_8009DDDC.cpp"),
            Object(Matching, "ig/igMeta_8016A450.cpp"),
            Object(Matching, "ig/igMeta_8016A4A8.cpp"),
            Object(Matching, "ig/igMeta_801DEDF4.cpp"),
            Object(Matching, "ig/igMeta_801DEE18.cpp"),
            Object(Matching, "ig/igMeta_801DEE3C.cpp"),
            Object(Matching, "ig/igMeta_801DEE60.cpp"),
            Object(Matching, "ig/igMeta_800649A4.cpp"),
            Object(Matching, "ig/igMeta_800878C4.cpp"),
            Object(Matching, "ig/igMeta_801A5E10.cpp"),
            Object(Matching, "ig/igMeta_80127974.cpp"),
            Object(Matching, "ig/igMeta_8012DC70.cpp"),
            Object(Matching, "ig/igMeta_8012DCE0.cpp"),
            Object(Matching, "ig/igMeta_801361BC.cpp"),
            Object(Matching, "ig/igMeta_80166BCC.cpp"),
            Object(Matching, "ig/igMeta_80148E00.cpp"),
            Object(Matching, "ig/igMeta_8014C118.cpp"),
            Object(Matching, "ig/igMeta_801676A4.cpp"),
            Object(Matching, "ig/igMeta_8013C84C.cpp"),
            Object(Matching, "ig/igMeta_8013E108.cpp"),
            Object(Matching, "ig/igMeta_8013E388.cpp"),
            Object(Matching, "ig/igMeta_8002C84C.cpp"),
            Object(Matching, "ig/igMeta_80031D5C.cpp"),
            Object(Matching, "ig/igMeta_8003A0EC.cpp"),
            Object(Matching, "ig/igMeta_80045968.cpp"),
            Object(Matching, "ig/igMeta_80048180.cpp"),
            Object(Matching, "ig/igMeta_80066804.cpp"),
            Object(Matching, "ig/igMeta_800718EC.cpp"),
            Object(Matching, "ig/igMeta_80072290.cpp"),
            Object(Matching, "ig/igMeta_80072C40.cpp"),
            Object(Matching, "ig/igMeta_80032458.cpp"),
            Object(Matching, "ig/igMeta_800AFA30.cpp"),
            Object(Matching, "ig/igMeta_800AFE74.cpp"),
            Object(Matching, "ig/igMeta_800BCD64.cpp"),
            Object(Matching, "ig/igMeta_80126EC0.cpp"),
            Object(Matching, "ig/igMeta_8013C65C.cpp"),
            Object(Matching, "ig/igMeta_801452A8.cpp"),
            Object(Matching, "ig/igMeta_8014772C.cpp"),
            Object(Matching, "ig/igMeta_80169D60.cpp"),
            Object(Matching, "ig/igMeta_800F01B8.cpp"),
            Object(Matching, "ig/igMeta_800F4C00.cpp"),
            Object(Matching, "ig/igMeta_80123DCC.cpp"),
            Object(Matching, "ig/igMeta_80124010.cpp"),
            Object(Matching, "ig/igMeta_80124254.cpp"),
            Object(Matching, "ig/igMeta_80124498.cpp"),
            Object(Matching, "ig/igMeta_801246DC.cpp"),
            Object(Matching, "ig/igMeta_80124920.cpp"),
            Object(Matching, "ig/igMeta_80124B64.cpp"),
            Object(Matching, "ig/igMeta_80124DA8.cpp"),
            Object(Matching, "ig/igMeta_80124FEC.cpp"),
            Object(Matching, "ig/igMeta_8012BFC0.cpp"),
            Object(Matching, "ig/igMeta_80086BE8.cpp"),
            Object(Matching, "ig/igMeta_80089FC0.cpp"),
            Object(Matching, "ig/igMeta_8008A7B8.cpp"),
            Object(Matching, "ig/igMeta_8008C27C.cpp"),
            Object(Matching, "ig/igMeta_8008C59C.cpp"),
            Object(Matching, "ig/igMeta_8008C920.cpp"),
            Object(Matching, "ig/igMeta_8008CC94.cpp"),
            Object(Matching, "ig/igMeta_8008CFE0.cpp"),
            Object(Matching, "ig/igMeta_8008DFB0.cpp"),
            Object(Matching, "ig/igMeta_800904E4.cpp"),
            Object(Matching, "ig/igMeta_80092530.cpp"),
            Object(Matching, "ig/igMeta_8009313C.cpp"),
            Object(Matching, "ig/igMeta_80093408.cpp"),
            Object(Matching, "ig/igMeta_80093FD8.cpp"),
            Object(Matching, "ig/igMeta_80094850.cpp"),
            Object(Matching, "ig/igMeta_800968C0.cpp"),
            Object(Matching, "ig/igMeta_8009CC94.cpp"),
            Object(Matching, "ig/igMeta_8009CFA4.cpp"),
            Object(Matching, "ig/igMeta_801433F8.cpp"),
            Object(Matching, "ig/igMeta_80143468.cpp"),
            Object(Matching, "ig/igMeta_801434D8.cpp"),
            Object(Matching, "ig/igMeta_801451D8.cpp"),
            Object(Matching, "ig/igMeta_80148864.cpp"),
            Object(Matching, "ig/igMeta_80148C08.cpp"),
            Object(Matching, "ig/igMeta_8014BA2C.cpp"),
            Object(Matching, "ig/igMeta_8014BA9C.cpp"),
            Object(Matching, "ig/igMeta_8014BB0C.cpp"),
            Object(Matching, "ig/igMeta_80151290.cpp"),
            Object(Matching, "ig/igMeta_80031EB0.cpp"),
            Object(Matching, "ig/igMeta_80087D10.cpp"),
            Object(Matching, "ig/igMeta_80088070.cpp"),
            Object(Matching, "ig/igMeta_800896D0.cpp"),
            Object(Matching, "ig/igMeta_8008A464.cpp"),
            Object(Matching, "ig/igMeta_8008ACA8.cpp"),
            Object(Matching, "ig/igMeta_8008B640.cpp"),
            Object(Matching, "ig/igMeta_8008BFF8.cpp"),
            Object(Matching, "ig/igMeta_8008D7D8.cpp"),
            Object(Matching, "ig/igMeta_8008DCC4.cpp"),
            Object(Matching, "ig/igMeta_8008E3C4.cpp"),
            Object(Matching, "ig/igMeta_8008FD64.cpp"),
            Object(Matching, "ig/igMeta_80090084.cpp"),
            Object(Matching, "ig/igMeta_80090D00.cpp"),
            Object(Matching, "ig/igMeta_800915A4.cpp"),
            Object(Matching, "ig/igMeta_80092E00.cpp"),
            Object(Matching, "ig/igMeta_80093A14.cpp"),
            Object(Matching, "ig/igMeta_80094568.cpp"),
            Object(Matching, "ig/igMeta_80094CC8.cpp"),
            Object(Matching, "ig/igMeta_800953E8.cpp"),
            Object(Matching, "ig/igMeta_80096590.cpp"),
            Object(Matching, "ig/igMeta_80096D14.cpp"),
            Object(Matching, "ig/igMeta_80097C3C.cpp"),
            Object(Matching, "ig/igMeta_800983C0.cpp"),
            Object(Matching, "ig/igMeta_80098874.cpp"),
            Object(Matching, "ig/igMeta_80098E64.cpp"),
            Object(Matching, "ig/igMeta_8009958C.cpp"),
            Object(Matching, "ig/igMeta_8009A4EC.cpp"),
            Object(Matching, "ig/igMeta_8009B4D4.cpp"),
            Object(Matching, "ig/igMeta_8009BB84.cpp"),
            Object(Matching, "ig/igMeta_8009BFE8.cpp"),
            Object(Matching, "ig/igMeta_8009C95C.cpp"),
            Object(Matching, "ig/igMeta_8009D47C.cpp"),
            Object(Matching, "ig/igMeta_8009D730.cpp"),
            Object(Matching, "ig/igMeta_8009DB88.cpp"),
            Object(Matching, "ig/igMeta_8009DFA8.cpp"),
            Object(Matching, "ig/igMeta_8009E278.cpp"),
            Object(Matching, "ig/igMeta_8009EA34.cpp"),
            Object(Matching, "ig/igMeta_8009FCC0.cpp"),
            Object(Matching, "ig/igMeta_8009FF30.cpp"),
            Object(Matching, "ig/igMeta_800A08D8.cpp"),
            Object(Matching, "ig/igMeta_800A0EE8.cpp"),
            Object(Matching, "ig/igMeta_800A11F8.cpp"),
            Object(Matching, "ig/igMeta_800A23BC.cpp"),
            Object(Matching, "ig/igMeta_800A97B4.cpp"),
            Object(Matching, "ig/igMeta_800AA878.cpp"),
            Object(Matching, "ig/igMeta_800ABB54.cpp"),
            Object(Matching, "ig/igMeta_800ACFA8.cpp"),
            Object(Matching, "ig/igMeta_800AD534.cpp"),
            Object(Matching, "ig/igMeta_800ADDE0.cpp"),
            Object(Matching, "ig/igMeta_800AF09C.cpp"),
            Object(Matching, "ig/igMeta_800AF668.cpp"),
            Object(Matching, "ig/igMeta_800AFAC0.cpp"),
            Object(Matching, "ig/igMeta_800AFF04.cpp"),
            Object(Matching, "ig/igMeta_800B152C.cpp"),
            Object(Matching, "ig/igMeta_800B92D0.cpp"),
            Object(Matching, "ig/igMeta_800B9FD0.cpp"),
            Object(Matching, "ig/igMeta_800BA38C.cpp"),
            Object(Matching, "ig/igMeta_800BAE24.cpp"),
            Object(Matching, "ig/igMeta_800BB024.cpp"),
            Object(Matching, "ig/igMeta_800BB558.cpp"),
            Object(Matching, "ig/igMeta_800BC760.cpp"),
            Object(Matching, "ig/igMeta_800BCDF4.cpp"),
            Object(Matching, "ig/igMeta_800BF87C.cpp"),
            Object(Matching, "ig/igMeta_800BFBA4.cpp"),
            Object(Matching, "ig/igMeta_800C17A4.cpp"),
            Object(Matching, "ig/igMeta_800C1D90.cpp"),
            Object(Matching, "ig/igMeta_800C2354.cpp"),
            Object(Matching, "ig/igMeta_800C29E0.cpp"),
            Object(Matching, "ig/igMeta_800C32CC.cpp"),
            Object(Matching, "ig/igMeta_800C4124.cpp"),
            Object(Matching, "ig/igMeta_800C5208.cpp"),
            Object(Matching, "ig/igMeta_800C7354.cpp"),
            Object(Matching, "ig/igMeta_800C7874.cpp"),
            Object(Matching, "ig/igMeta_800CC74C.cpp"),
            Object(Matching, "ig/igMeta_800CCA8C.cpp"),
            Object(Matching, "ig/igMeta_800CCC1C.cpp"),
            Object(Matching, "ig/igMeta_800CD1F4.cpp"),
            Object(Matching, "ig/igMeta_800CD8C8.cpp"),
            Object(Matching, "ig/igMeta_800CDB30.cpp"),
            Object(Matching, "ig/igMeta_800CDD48.cpp"),
            Object(Matching, "ig/igMeta_800D4994.cpp"),
            Object(Matching, "ig/igMeta_800D6664.cpp"),
            Object(Matching, "ig/igMeta_800D6F14.cpp"),
            Object(Matching, "ig/igMeta_800D7184.cpp"),
            Object(Matching, "ig/igMeta_800D8038.cpp"),
            Object(Matching, "ig/igMeta_800D834C.cpp"),
            Object(Matching, "ig/igMeta_800D9A14.cpp"),
            Object(Matching, "ig/igMeta_800DD4F0.cpp"),
            Object(Matching, "ig/igMeta_800DE3F8.cpp"),
            Object(Matching, "ig/igMeta_800E08F8.cpp"),
            Object(Matching, "ig/igMeta_800E0B9C.cpp"),
            Object(Matching, "ig/igMeta_800EAD6C.cpp"),
            Object(Matching, "ig/igMeta_800EB648.cpp"),
            Object(Matching, "ig/igMeta_800F0284.cpp"),
            Object(Matching, "ig/igMeta_800F0650.cpp"),
            Object(Matching, "ig/igMeta_800F18F8.cpp"),
            Object(Matching, "ig/igMeta_800F22F0.cpp"),
            Object(Matching, "ig/igMeta_800F27D4.cpp"),
            Object(Matching, "ig/igMeta_800F2CEC.cpp"),
            Object(Matching, "ig/igMeta_800F3C64.cpp"),
            Object(Matching, "ig/igMeta_800F44B0.cpp"),
            Object(Matching, "ig/igMeta_800F4CCC.cpp"),
            Object(Matching, "ig/igMeta_800F4E6C.cpp"),
            Object(Matching, "ig/igMeta_800F53FC.cpp"),
            Object(Matching, "ig/igMeta_800F5D24.cpp"),
            Object(Matching, "ig/igMeta_800F7E10.cpp"),
            Object(Matching, "ig/igMeta_800F8718.cpp"),
            Object(Matching, "ig/igMeta_800F9C90.cpp"),
            Object(Matching, "ig/igMeta_800FA3B8.cpp"),
            Object(Matching, "ig/igMeta_800FA838.cpp"),
            Object(Matching, "ig/igMeta_800FB910.cpp"),
            Object(Matching, "ig/igMeta_80101010.cpp"),
            Object(Matching, "ig/igMeta_80104080.cpp"),
            Object(Matching, "ig/igMeta_80106F04.cpp"),
            Object(Matching, "ig/igMeta_801089D4.cpp"),
            Object(Matching, "ig/igMeta_80109600.cpp"),
            Object(Matching, "ig/igMeta_8010C418.cpp"),
            Object(Matching, "ig/igMeta_8010E55C.cpp"),
            Object(Matching, "ig/igMeta_80111150.cpp"),
            Object(Matching, "ig/igMeta_80112058.cpp"),
            Object(Matching, "ig/igMeta_801136F8.cpp"),
            Object(Matching, "ig/igMeta_80113F20.cpp"),
            Object(Matching, "ig/igMeta_80114AAC.cpp"),
            Object(Matching, "ig/igMeta_80116CB0.cpp"),
            Object(Matching, "ig/igMeta_80117B04.cpp"),
            Object(Matching, "ig/igMeta_80118048.cpp"),
            Object(Matching, "ig/igMeta_8011B538.cpp"),
            Object(Matching, "ig/igMeta_8011BBA0.cpp"),
            Object(Matching, "ig/igMeta_8011EDB8.cpp"),
            Object(Matching, "ig/igMeta_80121AE8.cpp"),
            Object(Matching, "ig/igMeta_80123E98.cpp"),
            Object(Matching, "ig/igMeta_801240DC.cpp"),
            Object(Matching, "ig/igMeta_80124320.cpp"),
            Object(Matching, "ig/igMeta_80124564.cpp"),
            Object(Matching, "ig/igMeta_801247A8.cpp"),
            Object(Matching, "ig/igMeta_801249EC.cpp"),
            Object(Matching, "ig/igMeta_80124C30.cpp"),
            Object(Matching, "ig/igMeta_80124E74.cpp"),
            Object(Matching, "ig/igMeta_801250B8.cpp"),
            Object(Matching, "ig/igMeta_80125394.cpp"),
            Object(Matching, "ig/igMeta_80126980.cpp"),
            Object(Matching, "ig/igMeta_80126F50.cpp"),
            Object(Matching, "ig/igMeta_801275EC.cpp"),
            Object(Matching, "ig/igMeta_80127D40.cpp"),
            Object(Matching, "ig/igMeta_80128470.cpp"),
            Object(Matching, "ig/igMeta_8012BC78.cpp"),
            Object(Matching, "ig/igMeta_8012C08C.cpp"),
            Object(Matching, "ig/igMeta_8012CA90.cpp"),
            Object(Matching, "ig/igMeta_8012D728.cpp"),
            Object(Matching, "ig/igMeta_8012DA18.cpp"),
            Object(Matching, "ig/igMeta_8012E590.cpp"),
            Object(Matching, "ig/igMeta_8012FF50.cpp"),
            Object(Matching, "ig/igMeta_801301D0.cpp"),
            Object(Matching, "ig/igMeta_80130774.cpp"),
            Object(Matching, "ig/igMeta_80134164.cpp"),
            Object(Matching, "ig/igMeta_801345F0.cpp"),
            Object(Matching, "ig/igMeta_80134DD4.cpp"),
            Object(Matching, "ig/igMeta_80136478.cpp"),
            Object(Matching, "ig/igMeta_801367EC.cpp"),
            Object(Matching, "ig/igMeta_8013C6EC.cpp"),
            Object(Matching, "ig/igMeta_8013C8DC.cpp"),
            Object(Matching, "ig/igMeta_8013DA64.cpp"),
            Object(Matching, "ig/igMeta_8013E198.cpp"),
            Object(Matching, "ig/igMeta_8013E418.cpp"),
            Object(Matching, "ig/igMeta_8013E6E0.cpp"),
            Object(Matching, "ig/igMeta_8013F54C.cpp"),
            Object(Matching, "ig/igMeta_8013FAB4.cpp"),
            Object(Matching, "ig/igMeta_80140940.cpp"),
            Object(Matching, "ig/igMeta_801436CC.cpp"),
            Object(Matching, "ig/igMeta_80143DA8.cpp"),
            Object(Matching, "ig/igMeta_80144804.cpp"),
            Object(Matching, "ig/igMeta_80145338.cpp"),
            Object(Matching, "ig/igMeta_80145594.cpp"),
            Object(Matching, "ig/igMeta_8014589C.cpp"),
            Object(Matching, "ig/igMeta_80145B98.cpp"),
            Object(Matching, "ig/igMeta_80146280.cpp"),
            Object(Matching, "ig/igMeta_801477BC.cpp"),
            Object(Matching, "ig/igMeta_80147AE4.cpp"),
            Object(Matching, "ig/igMeta_80147DFC.cpp"),
            Object(Matching, "ig/igMeta_80148058.cpp"),
            Object(Matching, "ig/igMeta_80148978.cpp"),
            Object(Matching, "ig/igMeta_80148E9C.cpp"),
            Object(Matching, "ig/igMeta_8014BD68.cpp"),
            Object(Matching, "ig/igMeta_8014C1B4.cpp"),
            Object(Matching, "ig/igMeta_8014C4B8.cpp"),
            Object(Matching, "ig/igMeta_8014E3BC.cpp"),
            Object(Matching, "ig/igMeta_8014F3A0.cpp"),
            Object(Matching, "ig/igMeta_8014F6F8.cpp"),
            Object(Matching, "ig/igMeta_8014FD74.cpp"),
            Object(Matching, "ig/igMeta_80150174.cpp"),
            Object(Matching, "ig/igMeta_801507DC.cpp"),
            Object(Matching, "ig/igMeta_801518FC.cpp"),
            Object(Matching, "ig/igMeta_80151F14.cpp"),
            Object(Matching, "ig/igMeta_80165680.cpp"),
            Object(Matching, "ig/igMeta_80165CB4.cpp"),
            Object(Matching, "ig/igMeta_80167494.cpp"),
            Object(Matching, "ig/igMeta_80167740.cpp"),
            Object(Matching, "ig/igMeta_80167D1C.cpp"),
            Object(Matching, "ig/igMeta_801686FC.cpp"),
            Object(Matching, "ig/igMeta_80168E08.cpp"),
            Object(Matching, "ig/igMeta_80169DF0.cpp"),
            Object(Matching, "ig/igMeta_8016A034.cpp"),
            Object(Matching, "ig/igMeta_8002CABC.cpp"),
            Object(Matching, "ig/igMeta_80031574.cpp"),
            Object(Matching, "ig/igMeta_800320D8.cpp"),
            Object(Matching, "ig/igMeta_800324E8.cpp"),
            Object(Matching, "ig/igMeta_8003740C.cpp"),
            Object(Matching, "ig/igMeta_80038380.cpp"),
            Object(Matching, "ig/igMeta_8003884C.cpp"),
            Object(Matching, "ig/igMeta_80038F2C.cpp"),
            Object(Matching, "ig/igMeta_800398B8.cpp"),
            Object(Matching, "ig/igMeta_8003A35C.cpp"),
            Object(Matching, "ig/igMeta_8003A8A0.cpp"),
            Object(Matching, "ig/igMeta_8003BBD8.cpp"),
            Object(Matching, "ig/igMeta_8003C3CC.cpp"),
            Object(Matching, "ig/igMeta_8003C7A0.cpp"),
            Object(Matching, "ig/igMeta_8003CEF4.cpp"),
            Object(Matching, "ig/igMeta_8003D55C.cpp"),
            Object(Matching, "ig/igMeta_8003F058.cpp"),
            Object(Matching, "ig/igMeta_80044544.cpp"),
            Object(Matching, "ig/igMeta_80045D08.cpp"),
            Object(Matching, "ig/igMeta_800465A0.cpp"),
            Object(Matching, "ig/igMeta_80046B70.cpp"),
            Object(Matching, "ig/igMeta_80047A08.cpp"),
            Object(Matching, "ig/igMeta_800483FC.cpp"),
            Object(Matching, "ig/igMeta_8004861C.cpp"),
            Object(Matching, "ig/igMeta_8004AD04.cpp"),
            Object(Matching, "ig/igMeta_8004CDB4.cpp"),
            Object(Matching, "ig/igMeta_8004DE3C.cpp"),
            Object(Matching, "ig/igMeta_800661C4.cpp"),
            Object(Matching, "ig/igMeta_800666D4.cpp"),
            Object(Matching, "ig/igMeta_80066BB4.cpp"),
            Object(Matching, "ig/igMeta_80067CD4.cpp"),
            Object(Matching, "ig/igMeta_80068968.cpp"),
            Object(Matching, "ig/igMeta_80069014.cpp"),
            Object(Matching, "ig/igMeta_8006A1F4.cpp"),
            Object(Matching, "ig/igMeta_8006E5EC.cpp"),
            Object(Matching, "ig/igMeta_8006FE30.cpp"),
            Object(Matching, "ig/igMeta_800705DC.cpp"),
            Object(Matching, "ig/igMeta_800709FC.cpp"),
            Object(Matching, "ig/igMeta_80071280.cpp"),
            Object(Matching, "ig/igMeta_80071C9C.cpp"),
            Object(Matching, "ig/igMeta_8007264C.cpp"),
            Object(Matching, "ig/igMeta_80072FF0.cpp"),
            Object(Matching, "ig/igMeta_80012EB4.cpp"),
            Object(Matching, "ig/igMeta_80012F18.cpp"),
            Object(Matching, "ig/igMeta_8001C3FC.cpp"),
            Object(Matching, "ig/igMeta_8001C40C.cpp"),
            Object(Matching, "ig/igMeta_8001C414.cpp"),
            Object(Matching, "ig/igMeta_8001C550.cpp"),
            Object(Matching, "ig/igMeta_8001C578.cpp"),
            Object(Matching, "ig/igMeta_8001C69C.cpp"),
            Object(Matching, "ig/igMeta_8001C8DC.cpp"),
            Object(Matching, "ig/igMeta_8001D238.cpp"),
            Object(Matching, "ig/igMeta_8001EC88.cpp"),
            Object(Matching, "ig/igMeta_8001ED34.cpp"),
            Object(Matching, "ig/igMeta_8001EE68.cpp"),
            Object(Matching, "ig/igMeta_8001EE90.cpp"),
            Object(Matching, "ig/igMeta_8001EFB4.cpp"),
            Object(Matching, "ig/igMeta_8001F09C.cpp"),
            Object(Matching, "ig/igMeta_8001F2F4.cpp"),
            Object(Matching, "ig/igMeta_8001F330.cpp"),
            Object(Matching, "ig/igMeta_8001F338.cpp"),
            Object(Matching, "ig/igMeta_8001F358.cpp"),
            Object(Matching, "ig/igMeta_8001F3A8.cpp"),
            Object(Matching, "ig/igMeta_8001F558.cpp"),
            Object(Matching, "ig/igMeta_8001F6A0.cpp"),
            Object(Matching, "ig/igMeta_8001F6C0.cpp"),
            Object(Matching, "ig/igMeta_80020074.cpp"),
            Equivalent("ig/igMeta_80020084.cpp"),
            Object(Matching, "ig/igMeta_80020174.cpp"),
            Object(Matching, "ig/igMeta_8002019C.cpp"),
            Object(Matching, "ig/igMeta_800202C0.cpp"),
            Object(Matching, "ig/igMeta_80020BD0.cpp"),
            Object(Matching, "ig/igMeta_80020BE0.cpp"),
            Object(Matching, "ig/igMeta_80020BE8.cpp"),
            Object(Matching, "ig/igMeta_80020C1C.cpp"),
            Object(Matching, "ig/igMeta_80020CA8.cpp"),
            Object(Matching, "ig/igMeta_80020E64.cpp"),
            Object(Matching, "ig/igMeta_80020FFC.cpp"),
            Object(Matching, "ig/igMeta_80021130.cpp"),
            Object(Matching, "ig/igMeta_80021158.cpp"),
            Object(Matching, "ig/igMeta_8002127C.cpp"),
            Object(Matching, "ig/igMeta_80021364.cpp"),
            Object(Matching, "ig/igMeta_800213F4.cpp"),
            Object(Matching, "ig/igMeta_800214F0.cpp"),
            Object(Matching, "ig/igMeta_80021534.cpp"),
            Object(Matching, "ig/igMeta_80021570.cpp"),
            Object(Matching, "ig/igMeta_80021578.cpp"),
            Object(Matching, "ig/igMeta_80021598.cpp"),
            Object(Matching, "ig/igMeta_800215E8.cpp"),
            Object(Matching, "ig/igMeta_80021798.cpp"),
            Object(Matching, "ig/igMeta_800218E0.cpp"),
            Object(Matching, "ig/igMeta_800218F0.cpp"),
            Object(Matching, "ig/igMeta_80022598.cpp"),
            Object(Matching, "ig/igMeta_80022968.cpp"),
            Object(Matching, "ig/igMeta_80022990.cpp"),
            Object(Matching, "ig/igMeta_80022AAC.cpp"),
            Object(Matching, "ig/igMeta_80022BC4.cpp"),
            Object(Matching, "ig/igMeta_80022C84.cpp"),
            Object(Matching, "ig/igMeta_80022C98.cpp"),
            Object(Matching, "ig/igMeta_80022F20.cpp"),
            Object(Matching, "ig/igMeta_80023150.cpp"),
            Object(Matching, "ig/igMeta_800231E0.cpp"),
            Object(Matching, "ig/igMeta_80023208.cpp"),
            Object(Matching, "ig/igMeta_80023314.cpp"),
            Object(Matching, "ig/igMeta_800234A0.cpp"),
            Object(Matching, "ig/igMeta_80023710.cpp"),
            Object(Matching, "ig/igMeta_800239D4.cpp"),
            Object(Matching, "ig/igMeta_80023A08.cpp"),
            Object(Matching, "ig/igMeta_80023A28.cpp"),
            Object(Matching, "ig/igMeta_80023A30.cpp"),
            Object(Matching, "ig/igMeta_80023CB0.cpp"),
            Object(Matching, "ig/igMeta_80023DCC.cpp"),
            Object(Matching, "ig/igMeta_80023F30.cpp"),
            Object(Matching, "ig/igMeta_800241E4.cpp"),
            Object(Matching, "ig/igMeta_80024214.cpp"),
            Object(Matching, "ig/igMeta_800243D8.cpp"),
            Object(Matching, "ig/igMeta_8002450C.cpp"),
            Object(Matching, "ig/igMeta_80024548.cpp"),
            Object(Matching, "ig/igMeta_80024840.cpp"),
            Object(Matching, "ig/igMeta_8002487C.cpp"),
            Object(Matching, "ig/igMeta_80024BB4.cpp"),
            Object(Matching, "ig/igMeta_80024BF0.cpp"),
            Object(Matching, "ig/igMeta_80024F28.cpp"),
            Object(Matching, "ig/igMeta_80024F64.cpp"),
            Object(Matching, "ig/igMeta_800254A4.cpp"),
            Object(Matching, "ig/igMeta_800254E0.cpp"),
            Object(Matching, "ig/igMeta_80025818.cpp"),
            Object(Matching, "ig/igMeta_80025854.cpp"),
            Object(Matching, "ig/igMeta_80025B9C.cpp"),
            Object(Matching, "ig/igMeta_80025CB0.cpp"),
            Object(Matching, "ig/igMeta_80026064.cpp"),
            Object(Matching, "ig/igMeta_80026178.cpp"),
            Object(Matching, "ig/igMeta_80026764.cpp"),
            Object(Matching, "ig/igMeta_800267A0.cpp"),
            Object(Matching, "ig/igMeta_80026F28.cpp"),
            Object(Matching, "ig/igMeta_80026F64.cpp"),
            Object(Matching, "ig/igMeta_8002725C.cpp"),
            Object(Matching, "ig/igMeta_80027298.cpp"),
            Object(Matching, "ig/igMeta_800278F8.cpp"),
            Object(Matching, "ig/igMeta_80027934.cpp"),
            Object(Matching, "ig/igMeta_80027EB4.cpp"),
            Object(Matching, "ig/igMeta_80027EF0.cpp"),
            Object(Matching, "ig/igMeta_800281E8.cpp"),
            Object(Matching, "ig/igMeta_80028AD4.cpp"),
            Object(Matching, "ig/igMeta_80028B14.cpp"),
            Object(Matching, "ig/igMeta_80028B7C.cpp"),
            Object(Matching, "ig/igMeta_80029928.cpp"),
            Object(Matching, "ig/igMeta_80029950.cpp"),
            Object(Matching, "ig/igMeta_80029A6C.cpp"),
            Object(Matching, "ig/igMeta_80029AB8.cpp"),
            Object(Matching, "ig/igMeta_80029D5C.cpp"),
            Object(Matching, "ig/igMeta_8002A074.cpp"),
            Object(Matching, "ig/igMeta_8002A208.cpp"),
            Object(Matching, "ig/igMeta_8002A230.cpp"),
            Object(Matching, "ig/igMeta_8002A354.cpp"),
            Object(Matching, "ig/igMeta_8002A568.cpp"),
            Object(Matching, "ig/igMeta_8002A584.cpp"),
            Object(Matching, "ig/igMeta_8002A5F8.cpp"),
            Object(Matching, "ig/igMeta_8002A720.cpp"),
            Object(Matching, "ig/igMeta_8002A748.cpp"),
            Object(Matching, "ig/igMeta_8002A864.cpp"),
            Object(Matching, "ig/igMeta_8002A9C4.cpp"),
            Object(Matching, "ig/igMeta_8002AF94.cpp"),
            Object(Matching, "ig/igMeta_8002BB98.cpp"),
            Object(Matching, "ig/igMeta_8002BDB4.cpp"),
            Object(Matching, "ig/igMeta_8002BDDC.cpp"),
            Object(Matching, "ig/igMeta_8002BF08.cpp"),
            Object(Matching, "ig/igMeta_8001F2FC.cpp"),
            Object(Matching, "ig/igMeta_8001ED28.cpp"),
            Object(Matching, "ig/igMeta_8001F750.cpp"),
            Object(Matching, "ig/igMeta_80021980.cpp"),
            Object(Matching, "ig/igMeta_8001B280.cpp"),
            Object(Matching, "ig/igMeta_8002153C.cpp"),
            Object(Matching, "ig/igMeta_80022C54.cpp"),
            Object(Matching, "ig/igMeta_80022C94.cpp"),
            Object(Matching, "ig/igMeta_800239A8.cpp"),
            Object(Matching, "ig/igMeta_800241B8.cpp"),
            Object(Matching, "ig/igMeta_80020E48.cpp"),
            Object(Matching, "ig/igMeta_8001A608.cpp"),
            Object(Matching, "ig/igMeta_8001B02C.cpp"),
            Object(Matching, "ig/igMeta_80020EC0.cpp"),
            Object(Matching, "ig/igMeta_80020F3C.cpp"),
            Object(Matching, "ig/igMeta_80020F90.cpp"),
            Object(Matching, "ig/igMeta_8001B288.cpp"),
            Object(Matching, "ig/igMeta_8001CA00.cpp"),
            Equivalent("ig/igMeta_8001C204.cpp"),
            Object(Matching, "ig/igMeta_8001CC80.cpp"),
            Equivalent("ig/igMeta_8001F12C.cpp"),
            Object(Matching, "ig/igMeta_8001F89C.cpp"),
            Object(Matching, "ig/igMeta_80020420.cpp"),
            Object(Matching, "ig/igMeta_80020490.cpp"),
            Object(Matching, "ig/igMeta_8001FB28.cpp"),
            Object(Matching, "ig/igMeta_8001F7BC.cpp"),
            Object(Matching, "ig/igMeta_8001F9FC.cpp"),
            Object(Matching, "ig/igMeta_8001D9E0.cpp"),
            Object(Matching, "ig/igMeta_8001E068.cpp"),
            Object(Matching, "ig/igMeta_8001E15C.cpp"),
            Object(Matching, "ig/igMeta_8001E1E4.cpp"),
            Object(Matching, "ig/igMeta_8001B460.cpp"),
            Object(Matching, "ig/igMeta_8001B5A0.cpp"),
            Object(Matching, "ig/igMeta_80021988.cpp"),
            Object(Matching, "ig/igMeta_800225A8.cpp"),
            Object(Matching, "ig/igMeta_80022F30.cpp"),
            Object(Matching, "ig/igMeta_80023158.cpp"),
            Object(Matching, "ig/igMeta_8001C3B4.cpp"),
            Object(Matching, "ig/igMeta_8001CC74.cpp"),
            Object(Matching, "ig/igMeta_8001CDB4.cpp"),
            Object(Matching, "ig/igMeta_8001EA50.cpp"),
            Object(Matching, "ig/igMeta_8001EB40.cpp"),
            Object(Matching, "ig/igMeta_8001C8EC.cpp"),
            Object(Matching, "ig/igMeta_8001CBF4.cpp"),
            Object(Matching, "ig/igMeta_8001F580.cpp"),
            Object(Matching, "ig/igMeta_80020BC8.cpp"),
            Object(Matching, "ig/igMeta_80020F30.cpp"),
            Object(Matching, "ig/igMeta_8001F8D4.cpp"),
            Object(Matching, "ig/igMeta_8001F760.cpp"),
            Object(Matching, "ig/igMeta_800217C0.cpp"),
            Equivalent("ig/igMeta_8001F010.cpp"),
            Object(Matching, "ig/igMeta_8001ECB8.cpp"),
            Object(Matching, "ig/igMeta_8001D248.cpp"),
            Object(Matching, "ig/igMeta_8001E83C.cpp"),
            Object(Matching, "ig/igMeta_8001EC48.cpp"),
            Object(Matching, "ig/igMeta_8001F2B0.cpp"),
            Object(Matching, "ig/igMeta_800231DC.cpp"),
            Object(Matching, "ig/igMeta_8001E8F0.cpp"),
            Object(Matching, "ig/igMeta_8001E968.cpp"),
            Object(Matching, "ig/igMeta_8001E9D8.cpp"),
            Object(Matching, "ig/igMeta_8002314C.cpp"),
            Object(Matching, "ig/igMeta_80021CC0.cpp"),
            Object(Matching, "ig/igMeta_80021A08.cpp"),
            Object(Matching, "ig/igMeta_80021D3C.cpp"),
            Object(Matching, "ig/igMeta_80021EB0.cpp"),
            Object(Matching, "ig/igMeta_80021FBC.cpp"),
            Object(Matching, "ig/igMeta_80022044.cpp"),
            Object(Matching, "ig/igMeta_80022314.cpp"),
            Object(Matching, "ig/igMeta_80028178.cpp"),
            Equivalent("ig/igNamedObject.cpp"),
            Equivalent("ig/igNonRefCountedObjectList.cpp"),
            Equivalent("ig/igObjectList.cpp"),
            Equivalent("ig/igA_d060.cpp"),
            Equivalent("ig/igObjectRefArrayMetaField.cpp"),
            Equivalent("ig/igObjectArray.cpp"),
            Object(Matching, "ig/igMeta_80050A64.cpp"),
            Equivalent("ig/igMeta_800519B0.cpp"),
            Object(Matching, "ig/igMeta_80052560.cpp"),
            Object(Matching, "ig/igA_5256c.cpp"),
            Object(Matching, "ig/igMeta_800525D4.cpp"),
            Object(Matching, "ig/igMeta_80052610.cpp"),
            Object(Matching, "ig/igMeta_80052638.cpp"),
            Object(Matching, "ig/igMeta_80052748.cpp"),
            Equivalent("ig/igMemoryPool_52764.cpp"),
            Object(Matching, "ig/igMeta_800528DC.cpp"),
            Equivalent("ig/igA_528e8.cpp"),
            Object(Matching, "ig/igMeta_800529C4.cpp"),
            Object(Matching, "ig/igMeta_800529D4.cpp"),
            Object(Matching, "ig/igMeta_80052AFC.cpp"),
            Object(Matching, "ig/igMeta_80052B24.cpp"),
            Object(Matching, "ig/igMeta_80052C48.cpp"),
            Object(Matching, "ig/igMeta_80052C94.cpp"),
            Equivalent("ig/igMeta_80052CA4.cpp"),
            Object(Matching, "ig/igMeta_80052D30.cpp"),
            Object(Matching, "ig/igMeta_80052DC0.cpp"),
            Object(Matching, "ig/igMeta_80053B2C.cpp"),
            Object(Matching, "ig/igMeta_80053B3C.cpp"),
            Object(Matching, "ig/igMeta_80053B4C.cpp"),
            Object(Matching, "ig/igMeta_80053D98.cpp"),
            Object(Matching, "ig/igMeta_80053DC0.cpp"),
            Object(Matching, "ig/igMeta_80053EE8.cpp"),
            Object(Matching, "ig/igMeta_80053EF8.cpp"),
            Object(Matching, "ig/igMeta_8005412C.cpp"),
            Object(Matching, "ig/igMeta_800545FC.cpp"),
            Equivalent("ig/igA_5463c.cpp"),
            Object(Matching, "ig/igMeta_80054760.cpp"),
            Object(Matching, "ig/igMeta_80054788.cpp"),
            Object(Matching, "ig/igMeta_800548AC.cpp"),
            Equivalent("ig/igA_548f8.cpp"),
            Object(Matching, "ig/igMeta_80054A04.cpp"),
            Equivalent("ig/igA_54a14.cpp"),
            Object(Matching, "ig/igMeta_80054B20.cpp"),
            Object(Matching, "ig/igMeta_80054B28.cpp"),
            Object(Matching, "ig/igMeta_80054DE8.cpp"),
            Object(Matching, "ig/igMeta_80054E1C.cpp"),
            Object(Matching, "ig/igMeta_80054E50.cpp"),
            Object(Matching, "ig/igA_54e54.cpp"),
            Object(Matching, "ig/igMeta_80054EE8.cpp"),
            Equivalent("ig/igA_55178.cpp"),
            Object(Matching, "ig/igMeta_800551F0.cpp"),
            Object(Matching, "ig/igMeta_80055224.cpp"),
            Object(Matching, "ig/igMeta_80055258.cpp"),
            Object(Matching, "ig/igMeta_8005528C.cpp"),
            Object(Matching, "ig/igMeta_800552AC.cpp"),
            Object(Matching, "ig/igMeta_800552B0.cpp"),
            Object(Matching, "ig/igMeta_80055690.cpp"),
            Object(Matching, "ig/igMeta_800556B4.cpp"),
            Object(Matching, "ig/igMeta_80055740.cpp"),
            Object(Matching, "ig/igA_55750.cpp"),
            Equivalent("ig/igA_557E8.cpp"),
            Object(Matching, "ig/igA_55860.cpp"),
            Object(Matching, "ig/igMeta_800558A8.cpp"),
            Object(Matching, "ig/igMeta_800558D4.cpp"),
            Object(Matching, "ig/igMeta_80055900.cpp"),
            Object(Matching, "ig/igMeta_80055908.cpp"),
            Object(Matching, "ig/igMeta_80055934.cpp"),
            Object(Matching, "ig/igMeta_80055B1C.cpp"),
            Object(Matching, "ig/igA_55b50.cpp"),
            Object(Matching, "ig/igMeta_80055B94.cpp"),
            Object(Matching, "ig/igMeta_80055BBC.cpp"),
            Object(Matching, "ig/igMeta_80055CCC.cpp"),
            Equivalent("ig/igMeta_80055FB0.cpp"),
            Equivalent("ig/igMeta_800564E0.cpp"),
            Object(Matching, "ig/igMeta_80056588.cpp"),
            Equivalent("ig/igA_5695C.cpp"),
            Object(Matching, "ig/igMeta_800569A0.cpp"),
            Equivalent("ig/igA_569A8.cpp"),
            Object(Matching, "ig/igMeta_80056AE8.cpp"),
            Object(Matching, "ig/igMeta_80056B18.cpp"),
            Object(Matching, "ig/igMeta_80056B24.cpp"),
            Object(Matching, "ig/igMeta_80056B54.cpp"),
            Object(Matching, "ig/igMeta_80056D64.cpp"),
            Object(Matching, "ig/igMeta_800575A0.cpp"),
            Object(Matching, "ig/igMeta_800575B0.cpp"),
            Object(Matching, "ig/igA_57600.cpp"),
            Object(Matching, "ig/igMeta_800577A8.cpp"),
            Object(Matching, "ig/igMeta_800577D0.cpp"),
            Object(Matching, "ig/igMeta_800578F0.cpp"),
            Object(Matching, "ig/igMeta_80057D50.cpp"),
            Object(Matching, "ig/igMeta_80057D60.cpp"),
            Object(Matching, "ig/igMeta_80057ECC.cpp"),
            Object(Matching, "ig/igMeta_80057EF4.cpp"),
            Object(Matching, "ig/igMeta_80058018.cpp"),
            Object(Matching, "ig/igMeta_80058064.cpp"),
            Equivalent("ig/igMeta_80058074.cpp"),
            Object(Matching, "ig/igMeta_8005894C.cpp"),
            Object(Matching, "ig/igA_5895c.cpp"),
            Object(Matching, "ig/igMeta_80058A2C.cpp"),
            Object(Matching, "ig/igMeta_80058A44.cpp"),
            Object(Matching, "ig/igMeta_80058A4C.cpp"),
            Object(Matching, "ig/igMeta_80058A54.cpp"),
            Object(Matching, "ig/igMeta_80058FD8.cpp"),
            Object(Matching, "ig/igMeta_80059028.cpp"),
            Object(Matching, "ig/igMetaField_a488.cpp"),
            Object(Matching, "ig/igMetaField_a648.cpp"),
            Object(Matching, "ig/igMetaField_a4dc.cpp"),
            Object(Matching, "ig/igMeta_8005A7D0.cpp"),
            Object(Matching, "ig/igMeta_8005A814.cpp"),
            Object(Matching, "ig/igMeta_8005AA54.cpp"),
            Object(Matching, "ig/igMeta_8005ADAC.cpp"),
            Object(Matching, "ig/igMeta_8005ADBC.cpp"),
            Object(Matching, "ig/igMeta_8005ADD4.cpp"),
            Object(Matching, "ig/igMeta_8005AF84.cpp"),
            Equivalent("ig/igMeta_8005B1E8.cpp"),
            Object(Matching, "ig/igMeta_8005B480.cpp"),
            Object(Matching, "ig/igMeta_8005B620.cpp"),
            Object(Matching, "ig/igMeta_8005B648.cpp"),
            Object(Matching, "ig/igMeta_8005B764.cpp"),
            Equivalent("ig/igDirEntry_b960.cpp"),
            Equivalent("ig/igDirEntry_bab8.cpp"),
            Equivalent("ig/igDirEntry_bbb0.cpp"),
            Equivalent("ig/igA_bc74.cpp"),
            Object(Matching, "ig/igA_bfd8.cpp"),
            Equivalent("ig/igA_c150.cpp"),
            Equivalent("ig/igA_62194.cpp"),
            Object(Matching, "ig/igMeta_8005C2D4.cpp"),
            Object(Matching, "ig/igA_c66c.cpp"),
            Equivalent("ig/igA_c704.cpp"),
            Object(Matching, "ig/igA_c784.cpp"),
            Object(Matching, "ig/igA_c838.cpp"),
            Object(Matching, "ig/igA_c8c8.cpp"),
            Object(Matching, "ig/igMeta_8005C970.cpp"),
            Object(Matching, "ig/igA_c9dc.cpp"),
            Object(Matching, "ig/igA_ca48.cpp"),
            Equivalent("ig/igA_cabc.cpp"),
            Object(Matching, "ig/igMeta_8005CCA4.cpp"),
            Equivalent("ig/igA_cd10.cpp"),
            Object(Matching, "ig/igMeta_8005CD98.cpp"),
            Object(Matching, "ig/igA_cda4.cpp"),
            Object(Matching, "ig/igMeta_8005CE20.cpp"),
            Object(Matching, "ig/igMeta_8005CEC0.cpp"),
            Object(Matching, "ig/igMeta_8005CF60.cpp"),
            Object(Matching, "ig/igMeta_8005D000.cpp"),
            Object(Matching, "ig/igMeta_8005D010.cpp"),
            Object(Matching, "ig/igMeta_8005D020.cpp"),
            Equivalent("ig/igObject_d548.cpp"),
            Object(Matching, "ig/igMeta_8005D798.cpp"),
            Equivalent("ig/igA_5D7C8.cpp"),
            Object(Matching, "ig/igA_da40.cpp"),
            Object(Matching, "ig/igA_dc0c.cpp"),
            Object(Matching, "ig/igA_d818.cpp"),
            Object(Matching, "ig/igA_d92c.cpp"),
            Object(Matching, "ig/igMeta_8005DA10.cpp"),
            Object(Matching, "ig/igMeta_8005DAFC.cpp"),
            Object(Matching, "ig/igMeta_8005DB10.cpp"),
            Object(Matching, "ig/igMeta_8005DB64.cpp"),
            Object(Matching, "ig/igMeta_8005DBB8.cpp"),
            Object(Matching, "ig/igMeta_8005DC60.cpp"),
            Object(Matching, "ig/igMeta_8005DC70.cpp"),
            Object(Matching, "ig/igMeta_8005DC80.cpp"),
            Object(Matching, "ig/igMeta_8005DCD0.cpp"),
            Equivalent("ig/igA_dd0c.cpp"),
            Equivalent("ig/igA_ddc4.cpp"),
            Object(Matching, "ig/igMeta_8005DE90.cpp"),
            Object(Matching, "ig/igMeta_8005DEB8.cpp"),
            Object(Matching, "ig/igMeta_8005DFE0.cpp"),
            Equivalent("ig/igA_dff0.cpp"),
            Object(Matching, "ig/igMeta_8005E0A8.cpp"),
            Object(Matching, "ig/igMeta_8005E138.cpp"),
            Object(Matching, "ig/igMeta_8005E1AC.cpp"),
            Object(Matching, "ig/igA_e2ac.cpp"),
            Object(Matching, "ig/igMeta_8005E220.cpp"),
            Object(Matching, "ig/igMeta_8005E37C.cpp"),
            Object(Matching, "ig/igA_e408.cpp"),
            Object(Matching, "ig/igA_e4f8.cpp"),
            Equivalent("ig/igA_e598.cpp"),
            Equivalent("ig/igA_eb80.cpp"),
            Object(Matching, "ig/igMeta_8005EC3C.cpp"),
            Object(Matching, "ig/igMeta_8005EC4C.cpp"),
            Equivalent("ig/igA_ec8c.cpp"),
            Object(Matching, "ig/igMeta_8005ED9C.cpp"),
            Object(Matching, "ig/igMeta_8005EDC4.cpp"),
            Object(Matching, "ig/igMeta_8005EEE0.cpp"),
                        Equivalent("ig/igA_ef2c.cpp"),
Object(Matching, "ig/igMeta_8005EFBC.cpp"),
                        Object(Matching, "ig/igA_efcc.cpp"),
Object(Matching, "ig/igMeta_8005F028.cpp"),
            Object(Matching, "ig/igMeta_8005F0C0.cpp"),
            Object(Matching, "ig/igMeta_8005F0E8.cpp"),
            Object(Matching, "ig/igMeta_8005F204.cpp"),
            Object(Matching, "ig/igMeta_8005F250.cpp"),
            Object(Matching, "ig/igMeta_8005F260.cpp"),
            Object(Matching, "ig/igMeta_8005F270.cpp"),
            Equivalent("ig/igA_f2b0.cpp"),
            Object(Matching, "ig/igMeta_8005F408.cpp"),
            Object(Matching, "ig/igMeta_8005F430.cpp"),
            Object(Matching, "ig/igMeta_8005F554.cpp"),
            Object(Matching, "ig/igMeta_8005FB6C.cpp"),
            Object(Matching, "ig/igMeta_8005FB9C.cpp"),
            Object(Matching, "ig/igMeta_8005FBA8.cpp"),
            Object(Matching, "ig/igMeta_8005FCA8.cpp"),
            Object(Matching, "ig/igMeta_8005FCD0.cpp"),
            Object(Matching, "ig/igA_f970.cpp"),
            Equivalent("ig/igA_f5a0.cpp"),
            Equivalent("ig/igA_f7fc.cpp"),
            Equivalent("ig/igA_fbb8.cpp"),
            Equivalent("ig/igA_f9d8.cpp"),
            Object(Matching, "ig/igMeta_8005FDF4.cpp"),
            Equivalent("ig/igA_fe40.cpp"),
            Equivalent("ig/igA_ff30.cpp"),
            Object(Matching, "ig/igMeta_800600C0.cpp"),
            Object(Matching, "ig/igMeta_800600E0.cpp"),
            Object(Matching, "ig/igMeta_800600F0.cpp"),
            Object(Matching, "ig/igMeta_80060118.cpp"),
            Object(Matching, "ig/igMeta_80060234.cpp"),
            Equivalent("ig/igA_60280.cpp"),
            Object(Matching, "ig/igMeta_80060364.cpp"),
            Object(Matching, "ig/igMeta_800603B0.cpp"),
            Equivalent("ig/igA_60420.cpp"),
            Object(Matching, "ig/igMeta_80060528.cpp"),
            Object(Matching, "ig/igMeta_80060534.cpp"),
            Object(Matching, "ig/igMeta_80060544.cpp"),
            Equivalent("ig/igA_60554.cpp"),
            Object(Matching, "ig/igMeta_80060638.cpp"),
            Object(Matching, "ig/igMeta_80060660.cpp"),
            Object(Matching, "ig/igMeta_80060784.cpp"),
            Object(Matching, "ig/igMeta_800607D0.cpp"),
            Equivalent("ig/igMeta_800607E0.cpp"),
            Object(Matching, "ig/igMeta_8006086C.cpp"),
            Object(Matching, "ig/igMeta_800608FC.cpp"),
            Object(Matching, "ig/igA_60904.cpp"),
            Object(Matching, "ig/igA_60980.cpp"),
            Object(Matching, "ig/igA_60938.cpp"),
            Object(Matching, "ig/igMeta_800609C8.cpp"),
            Object(Matching, "ig/igMeta_80060A0C.cpp"),
            Object(Matching, "ig/igMeta_80060A1C.cpp"),
            Object(Matching, "ig/igMeta_80060A2C.cpp"),
            Object(Matching, "ig/igMeta_80060A7C.cpp"),
            Equivalent("ig/igMeta_80060AB8.cpp"),
            Equivalent("ig/igA_60b70.cpp"),
            Object(Matching, "ig/igMeta_80060C3C.cpp"),
            Object(Matching, "ig/igMeta_80060C64.cpp"),
            Object(Matching, "ig/igMeta_80060D84.cpp"),
            Object(Matching, "ig/igMeta_80060D94.cpp"),
            Object(Matching, "ig/igMeta_80060E24.cpp"),
            Object(Matching, "ig/igMeta_80060E2C.cpp"),
            Object(Matching, "ig/igMeta_80060E38.cpp"),
            Object(Matching, "ig/igMeta_80060E40.cpp"),
            Object(Matching, "ig/igMeta_80060E8C.cpp"),
                        Object(Matching, "ig/igA_61150.cpp"),
Object(Matching, "ig/igA_60ed8.cpp"),
Equivalent("ig/igA_60f98.cpp"),
Object(Matching, "ig/igMeta_80061140.cpp"),
                        Object(Matching, "ig/igA_614bc.cpp"),
Object(Matching, "ig/igA_613ac.cpp"),
Object(Matching, "ig/igMeta_800614A8.cpp"),
            Object(Matching, "ig/igMeta_80061504.cpp"),
            Object(Matching, "ig/igMeta_8006150C.cpp"),
            Object(Matching, "ig/igMeta_8006151C.cpp"),
            Object(Matching, "ig/igMeta_80061558.cpp"),
            Object(Matching, "ig/igMeta_80061580.cpp"),
            Object(Matching, "ig/igMeta_80061698.cpp"),
                        Equivalent("ig/igA_616a8.cpp"),
Object(Matching, "ig/igMeta_80061720.cpp"),
            Object(Matching, "ig/igMeta_800617B0.cpp"),
            Object(Matching, "ig/igA_617b8.cpp"),
            Equivalent("ig/igA_617f0.cpp"),
            Equivalent("ig/igA_61f38.cpp"),
            Equivalent("ig/igA_61e00.cpp"),
            Equivalent("ig/igA_61c88.cpp"),
            Object(Matching, "ig/igA_62054.cpp"),
            Equivalent("ig/igA_622d8.cpp"),
            Object(Matching, "ig/igA_627b4.cpp"),
            Object(Matching, "ig/igA_62850.cpp"),
            Object(Matching, "ig/igMeta_80062CBC.cpp"),
            Object(Matching, "ig/igMeta_80062D70.cpp"),
            Equivalent("ig/igMeta_80062E24.cpp"),
            Object(Matching, "ig/igMeta_80062E38.cpp"),
            Object(Matching, "ig/igA_62e44.cpp"),
            Equivalent("ig/igA_62ab0.cpp"),
            Equivalent("ig/igA_62f98.cpp"),
            Equivalent("ig/igA_63050.cpp"),
            Equivalent("ig/igA_633c4.cpp"),
            Equivalent("ig/igA_636a8.cpp"),
            Object(Matching, "ig/igMeta_800638E0.cpp"),
            Object(Matching, "ig/igMeta_800638F0.cpp"),
            Equivalent("ig/igMeta_80063930.cpp"),
            Object(Matching, "ig/igMeta_80063A20.cpp"),
            Object(Matching, "ig/igMeta_80063A48.cpp"),
            Object(Matching, "ig/igMeta_80063B6C.cpp"),
            Equivalent("ig/igA_63bb8.cpp"),
            Object(Matching, "ig/igMeta_80063CEC.cpp"),
            Object(Matching, "ig/igMeta_80063CFC.cpp"),
            Object(Matching, "ig/igMeta_80063D94.cpp"),
            Object(Matching, "ig/igMeta_80063DBC.cpp"),
            Object(Matching, "ig/igMeta_80063ED8.cpp"),
            Object(Matching, "ig/igMeta_80063F24.cpp"),
            Object(Matching, "ig/igMeta_80063F34.cpp"),
            Object(Matching, "ig/igMeta_80063F44.cpp"),
        ],
    },
    {
        "lib": "sdk",
        # Dolphin SDK (2003 drop): compiled by Nintendo with the 1.2.5n
        # family, not the game compiler (docs/SDK_TRANSFER.md "Phase 2
        # units"). Include dirs must be `-I- -I<dir>` (attached).
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "objects": [
            Object(Matching, "sdk/si/SIBios.c"),
            Object(Matching, "sdk/ax/AXAux.c"),
            Object(Matching, "sdk/ax/AXCL.c"),
            Object(Matching, "sdk/ax/AXSPB.c"),
            Object(Matching, "sdk/os/OSError.c"),
            Object(Matching, "sdk/card/CARDBios.c"),
            Object(Matching, "sdk/ar/ar.c"),
            Object(Matching, "sdk/exi/EXIBios.c"),
            Object(Matching, "sdk/os/OSThread.c"),
            Object(Matching, "sdk/dvd/dvd.c"),
            Object(Matching, "sdk/dvd/dvdlow.c"),
            Object(Matching, "sdk/dvd/dvdfs.c"),
            Object(Matching, "sdk/dvd/dvdqueue.c"),
            Object(Matching, "sdk/dvd/dvderror.c"),
            Object(Matching, "sdk/dvd/dvdidutils.c"),
            Object(Matching, "sdk/dvd/dvdFatal.c"),
            Object(Matching, "sdk/dvd/fstload.c"),
            Object(Matching, "sdk/card/CARDUnlock.c"),
            Object(Matching, "sdk/card/CARDCheck.c"),
            Object(Matching, "sdk/card/CARDMount.c"),
            Object(Matching, "sdk/card/CARDFormat.c"),
            Object(Matching, "sdk/dsp/dsp_task.c"),
            Object(Matching, "sdk/os/OSInterrupt.c"),
            Object(Matching, "sdk/os/OSContext.c"),
        ],
    },
    {
        "lib": "rel",
        # Game code (REL): C++ (-lang c++: virtual calls emit the retail
        # two-load r12 chain) and -O4 WITHOUT ",p" — retail calls the
        # _savegpr/_restgpr helpers instead of inlining saves (402/402 in
        # the DOL .text). docs/GAME_FIRST_UNITS.md section 4.
        "mw_version": "GC/2.7",
        "cflags": [
            "-O4",
            "-inline", "auto",
            "-fp", "hardware",
            "-Cpp_exceptions", "off",
            "-RTTI", "off",
            "-fp_contract", "on",
            "-str", "reuse",
            "-enum", "int",
            "-proc", "gekko",
            "-nodefaults",
            "-align", "powerpc",
            "-sdata", "0",
            "-sdata2", "0",
            "-lang", "c++",
            # include/rel/float_statics.h: per-TU static initializer
            "-Iinclude",
        ],
        "objects": [
            Object(Matching, "rel/evt_handlers_a.cpp"),
            Object(Matching, "rel/rel_a33cc.cpp"),
            Object(Matching, "rel/rel_a3e2c.cpp"),
            Object(Matching, "rel/rel_a451c.cpp"),
            Object(Matching, "rel/rel_a48a0.cpp"),
            Object(Matching, "rel/rel_a5260.cpp"),
            Object(Matching, "rel/rel_a5b54.cpp"),
            Equivalent("rel/rel_a5ed0.cpp"),
            Equivalent("rel/rel_a60f4.cpp"),
            Object(Matching, "rel/evt_apply_setters_a6328.cpp"),
            Object(Matching, "rel/rel_a6348.cpp"),
            Object(Matching, "rel/evt_apply_setters_a66a0.cpp"),
            Object(Matching, "rel/evt_apply_setters_a692c.cpp"),
            Object(Matching, "rel/evt_apply_setters_a6dc8.cpp"),
            Object(Matching, "rel/evt_apply_setters_a8b1c.cpp"),
            Object(Matching, "rel/evt_apply_setters_a9228.cpp"),
            Object(Matching, "rel/rel_17a7a0.cpp"),
            Equivalent("rel/rel_1d4aec.cpp"),
            Object(Matching, "rel/rel_1d7aa8.cpp"),
            Equivalent("rel/rel_1d947c.cpp"),
            Object(Matching, "rel/rel_1da18c.cpp"),
            Object(Matching, "rel/rel_1daa48.cpp"),
            Object(Matching, "rel/rel_1dac08.cpp"),
            Equivalent("rel/rel_1db9b4.cpp"),
            Object(Matching, "rel/rel_1dc84c.cpp"),
            Object(Matching, "rel/rel_1db178.cpp"),
            Object(Matching, "rel/rel_1eae54.cpp"),
            Object(Matching, "rel/rel_1de5dc.cpp"),
            Object(Matching, "rel/rel_1dee88.cpp"),
            Object(Matching, "rel/rel_1a0330.cpp"),
            Object(Matching, "rel/rel_19acb4.cpp"),
            Object(Matching, "rel/rel_1aba68.cpp"),
            Object(Matching, "rel/rel_1b1a94.cpp"),
            Object(Matching, "rel/rel_1e7258.cpp"),
            Object(Matching, "rel/rel_1a0620.cpp"),
            Object(Matching, "rel/rel_4030.cpp"),
            Equivalent("rel/rel_40a8.cpp"),
            Object(Matching, "rel/rel_44ec.cpp"),
            Object(Matching, "rel/rel_1adeb8.cpp"),
            Object(Matching, "rel/rel_1a638c.cpp"),
            Equivalent("rel/rel_1a63c4.cpp"),
            Object(Matching, "rel/rel_1a64d4.cpp"),
            Equivalent("rel/rel_1a7754.cpp"),
            Equivalent("rel/rel_1d714c.cpp"),
            Object(Matching, "rel/rel_1d67a8.cpp"),
            Equivalent("rel/rel_1a81e8.cpp"),
            Equivalent("rel/rel_1d8070.cpp"),
            Object(Matching, "rel/rel_1a2a14.cpp"),
            Object(Matching, "rel/rel_1ddbf4.cpp"),
            Object(Matching, "rel/rel_1a5f60.cpp"),
            Object(Matching, "rel/rel_1a6224.cpp"),
            Object(Matching, "rel/rel_1dcfe8.cpp"),
            Object(Matching, "rel/rel_1dd144.cpp"),
            Object(Matching, "rel/rel_1dd080.cpp"),
            Object(Matching, "rel/rel_1dd040.cpp"),
            Object(Matching, "rel/rel_1d8054.cpp"),
            Object(Matching, "rel/ui_1b21d0.cpp"),
            Equivalent("rel/ui_1b228c.cpp"),
            Object(Matching, "rel/boot_c018.cpp"),
            Object(Matching, "rel/ui_1ab294.cpp"),
            Object(Matching, "rel/gui_1985f0.cpp"),
            Object(Matching, "rel/gui_aspect_198818.cpp"),
            Object(Matching, "rel/gui_aspect_198b3c.cpp"),
            Equivalent("rel/gui_aspect_198ba0.cpp"),
            Object(Matching, "rel/gui_aspect_198c6c.cpp"),
            Object(Matching, "rel/gui_aspect_19889c.cpp"),
            Object(Matching, "rel/gui_aspect_1989c0.cpp"),
            Object(Matching, "rel/gui_aspect_198e6c.cpp"),
            Object(Matching, "rel/boot_c084.cpp"),
        ],
    },
]

# Copies of solved functions: one generated source per unit of
# config/GCNE7D/twins.txt (tools/find_twins.py, docs/PIPELINE.md). The REL
# units live under rel/twins/, the DOL units under main/twins/.
_twin_sources = config.build_dir / config.version / "twins"
_twin_names = write_twin_sources(_twin_sources)
_rel_lib = next(lib for lib in config.libs if lib["lib"] == "rel")
_engine_lib = next(lib for lib in config.libs if lib["lib"] == "engine")
_rel_lib["objects"] += [
    Object(Matching, name, src_dir=_twin_sources)
    for name in _twin_names if not name.startswith("main/")
]
_engine_lib["objects"] += [
    Object(Matching, name, src_dir=_twin_sources)
    for name in _twin_names if name.startswith("main/")
]
config.reconfig_deps += [
    Path("tools") / "find_twins.py",
    Path("config") / config.version / "twins.txt",
    *sorted([*Path("src/rel/twins").glob("*.tpl"), *Path("src/ig/twins").glob("*.tpl")]),
]

config.extra_clang_flags = []

# Pad object: aligns the REL ELF section indices with the retail REL table
# (see asm/pad_sections.s and config/GCNE7D/module_ldscript.tpl).
_pad_obj = Path("build") / config.version / "pad_sections.o"
_binutils = config.binutils_path or (Path("build") / "tools" / "binutils")
_dtk = config.dtk_path or (Path("build") / "tools" / "dtk")
config.custom_build_rules = [
    {
        "name": "as_pad",
        "command": (
            f"{_binutils}/powerpc-eabi-as -mgekko -o $out $in"
            f" && {_dtk} elf fixup $out $out"
        ),
        "description": "AS $out",
    },
]
config.custom_build_steps = {
    "pre-compile": [
        {
            "outputs": [_pad_obj],
            "rule": "as_pad",
            "inputs": [Path("asm") / "pad_sections.s"],
        }
    ],
}
config.extra_link_inputs = {1: [_pad_obj]}

if args.mode == "progress":
    calculate_progress(config)
else:
    generate_build(config)
