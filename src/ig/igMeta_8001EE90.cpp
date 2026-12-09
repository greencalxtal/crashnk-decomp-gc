// Engine unit .text 0x8001EE90..0x8001EFB4: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8001ED94();
extern "C" void fn_8001F010();
extern "C" char lbl_801F0F00[];
IG_GMO_FULL(igBoolArrayMetaField_getMetaObject, lbl_802329F0, fn_8001F580, fn_8001F000, fn_8001EFB4, lbl_801F0F08, 0x38, 0, fn_8001ED94, 0, fn_8001F010, 0, lbl_801F0F00)
