// Engine unit .text 0x8002A864..0x8002A8C0: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_8002A864, lbl_80232B88, fn_8002A720)
IG_GETTER(fn_8002A8B0, _Meta__13igNamedObject)
