// Engine unit .text 0x80029AB8..0x80029B48: lazy singleton of one engine class
// (1 function). The shape is IG_SINGLETON of include/ig/ig_twins.h; the retail
// name of the helper is unknown, so it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

IG_SINGLETON(fn_80029AB8, lbl_80232B64, lbl_80232B60)
