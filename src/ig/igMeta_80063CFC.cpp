// Engine unit .text 0x80063cfc..0x80063d94: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_CREATE5(fn_80063CFC, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__12igObjectList, lbl_801FB974, lbl_801FB91C)
