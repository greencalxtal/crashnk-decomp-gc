// Engine unit .text 0x80020CA8..0x80020E48: class registration boilerplate
// (4 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_ARK(fn_80020CA8, igCallStackTracer_getMetaObject)
IG_GMO_INIT(igCallStackTracer_getMetaObject, lbl_80232A28, igUnsignedIntList_getMetaObject, fn_80020E38, fn_80020DEC, lbl_801F1200, 0x14, fn_80020C1C, fn_80020E48)
IG_GETMETA(fn_80020DEC, lbl_80232A28, fn_80020CA8)
IG_GETTER(fn_80020E38, lbl_80232B20)
