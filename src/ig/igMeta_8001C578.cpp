// Engine unit .text 0x8001C578..0x8001C69C: class registration boilerplate
// (1 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" void fn_8001C454();
extern "C" void fn_8001C6F8();
extern "C" char lbl_801F0580[];
IG_GMO_FULL(igArenaMemoryPool_getMetaObject, lbl_80232948, igMemoryPool_getMetaObject, fn_8001C6E8, fn_8001C69C, lbl_801F058C, 0x90, 0, fn_8001C454, 0, fn_8001C6F8, 0, lbl_801F0580)
