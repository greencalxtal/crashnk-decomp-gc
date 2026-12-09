// Engine unit .text 0x8001ED34..0x8001ED94: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETTER_META(fn_8001ED34, lbl_802329F0)
IG_GETTER(fn_8001ED44, lbl_802329F4)
IG_INSTANTIATE(fn_8001ED54, fn_8001EE68, lbl_802329F0)
