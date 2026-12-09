// Engine unit .text 0x8005edc4..0x8005eee0: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off
#pragma force_active on

IG_GMO_INIT(igPluginRepository_getMetaObject, lbl_802338D0, igNamedObject_getMetaObject, fn_8002A8B0, fn_8005EEE0, lbl_801FAD30, 0x14, fn_8005EC8C, fn_8005EF2C)
