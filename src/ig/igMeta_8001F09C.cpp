// Engine unit .text 0x8001F09C..0x8001F12C: lazy singleton of one engine class
// (1 function). The shape is IG_SINGLETON of include/ig/ig_twins.h; the retail
// name of the helper is unknown, so it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

IG_SINGLETON(fn_8001F09C, lbl_802329F4, lbl_802329F0)
