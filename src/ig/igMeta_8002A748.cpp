// Engine unit .text 0x8002A748..0x8002A864: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8002A648();
extern "C" void fn_8002A8C0();
IG_GMO_FULL(igDirEntry_getMetaObject, lbl_80232B88, igNamedObject_getMetaObject, fn_8002A8B0, fn_8002A864, lbl_801F2FE0, 0x1C, 0, fn_8002A648, 0, fn_8002A8C0, 0, 0)
