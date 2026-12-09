// Engine unit .text 0x8002A230..0x8002A354: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8002A0B0();
extern "C" void fn_8002A3A0();
extern "C" char lbl_801F2E30[];
IG_GMO_FULL(igDependencyOrderedList_getMetaObject, lbl_80232B70, fn_80058D54, fn_80010750, fn_8002A354, lbl_801F2E44, 0x1C, 0, fn_8002A0B0, 0, fn_8002A3A0, 0, lbl_801F2E30)
