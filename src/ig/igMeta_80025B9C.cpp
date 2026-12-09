// Engine unit .text 0x80025B9C..0x80025CB0: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_80025ADC();
IG_GMO_FULL(igMetaObjectList_getMetaObject, lbl_80232AD8, igObjectList_getMetaObject, fn_80023988, fn_80025CB0, lbl_801F2158, 0x14, 0, fn_80025ADC, 0, 0, 0, 0)
