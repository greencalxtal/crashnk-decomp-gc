// Engine unit .text 0x8001EFB4..0x8001F010: class registration boilerplate
// (2 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_8001EFB4, lbl_802329F0, fn_8001EE68)
IG_GETTER(fn_8001F000, lbl_80232A00)
