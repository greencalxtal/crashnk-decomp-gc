// Engine unit .text 0x80028B7C..0x80028D0C: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_ARK(fn_80028B7C, igDataList_getMetaObject)
IG_GMO_INIT(igDataList_getMetaObject, lbl_80232B50, fn_80058D54, fn_80010750, fn_80028CC0, lbl_801F2BF8, 0x14, fn_80028B14, fn_80028D0C)
IG_GETMETA(fn_80028CC0, lbl_80232B50, fn_80028B7C)
