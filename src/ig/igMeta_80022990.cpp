// Engine unit .text 0x80022990..0x80022AAC: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_80022AF8();
extern "C" char lbl_801F14F8[];
IG_GMO_FULL(igCompoundMetaField_getMetaObject, lbl_80232A48, igMetaField_getMetaObject, fn_8001F6B0, fn_80022AAC, lbl_801F1504, 0x38, 1, 0, 0, fn_80022AF8, 0, lbl_801F14F8)
