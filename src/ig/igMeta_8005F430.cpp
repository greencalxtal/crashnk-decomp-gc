// Engine unit .text 0x8005f430..0x8005f554: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

extern "C" void fn_8005F2B0();
extern "C" void fn_8005F5A0();
extern "C" char lbl_801FAF50[];
IG_GMO_FULL(igPluginHelper_getMetaObject, lbl_802338F0, fn_80058D54, fn_80010750, fn_8005F554, lbl_801FAF60, 0x18, 0, fn_8005F2B0, 0, fn_8005F5A0, 0, lbl_801FAF50)
