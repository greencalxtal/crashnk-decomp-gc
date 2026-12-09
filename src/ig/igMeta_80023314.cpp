// Engine unit .text 0x80023314..0x800233B0: class registration boilerplate
// (3 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_GETMETA(fn_80023314, lbl_80232A58, fn_800231E0)
IG_GETTER(fn_80023360, lbl_80232A80)
IG_INSTANTIATE(fn_80023370, fn_800234A0, lbl_80232A60)
