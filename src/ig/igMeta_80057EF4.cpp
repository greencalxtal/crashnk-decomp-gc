// Engine unit .text 0x80057ef4..0x80058018: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

extern "C" void fn_80057DA0();
extern "C" void fn_80058074();
extern "C" char lbl_801FA580[];
IG_GMO_FULL(igNamedObjectInfo_getMetaObject, lbl_802336B8, igInfo_getMetaObject, fn_80058064, fn_80058018, lbl_801FA588, 0x18, 0, fn_80057DA0, 0, fn_80058074, 0, lbl_801FA580)
