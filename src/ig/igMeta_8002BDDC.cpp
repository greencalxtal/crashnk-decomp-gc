// Engine unit .text 0x8002BDDC..0x8002BF08: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8002BBF8();
extern "C" void fn_8002BF54();
extern "C" void fn_8002C1A4();
extern "C" char lbl_801F3198[];
IG_GMO_FULL(fn_8002BDDC, lbl_80232BB0, igObjectList_getMetaObject, fn_80023988, fn_8002BF08, lbl_801F31B4, 0x3C, 0, fn_8002BBF8, 0, fn_8002BF54, fn_8002C1A4, lbl_801F3198)
