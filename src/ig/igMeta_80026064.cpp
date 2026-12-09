// Engine unit .text 0x80026064..0x80026178: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_80025FA4();
IG_GMO_FULL(fn_80026064, lbl_80232AE8, igObjectList_getMetaObject, fn_80023988, fn_80026178, lbl_801F22F0, 0x14, 0, fn_80025FA4, 0, 0, 0, 0)
