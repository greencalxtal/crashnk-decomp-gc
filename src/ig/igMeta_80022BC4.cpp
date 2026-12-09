// Engine unit .text 0x80022BC4..0x80022C54: lazy singleton of one engine class
// (1 function). The shape is IG_SINGLETON of include/ig/ig_twins.h; the retail
// name of the helper is unknown, so it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

IG_SINGLETON(fn_80022BC4, lbl_80232A4C, lbl_80232A48)
