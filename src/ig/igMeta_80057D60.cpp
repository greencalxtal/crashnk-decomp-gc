// Engine unit .text 0x80057d60..0x80057da0: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_INSTANTIATE(fn_80057D60, fn_80057ECC, lbl_802336B8)
