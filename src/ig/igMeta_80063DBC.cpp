// Engine unit .text 0x80063dbc..0x80063ed8: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_GMO_FIELDS(fn_80063DBC, lbl_80233968, igObjectList_getMetaObject, fn_80023988, fn_80063ED8, lbl_801FB908, 0x14, fn_80063CFC, lbl_801FB900)
