// Engine unit .text 0x8005f0e8..0x8005f204: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_GMO_FIELDS(fn_8005F0E8, lbl_802338E8, igObjectList_getMetaObject, fn_80023988, fn_8005F204, lbl_801FAE88, 0x14, fn_8005F028, lbl_801FAE80)
