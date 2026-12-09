// Engine unit .text 0x8001EC88..0x8001ECB8: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER(fn_8001EC88, lbl_80232A48)
IG_GETTER(fn_8001EC98, lbl_80232B50)
IG_GETTER(fn_8001ECA8, lbl_80232B50)
