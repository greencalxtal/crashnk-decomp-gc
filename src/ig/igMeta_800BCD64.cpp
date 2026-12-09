// Engine unit .text 0x800BCD64..0x800BCDCC: instance creation of a class
// and immediate delete (retail fn_800BCD64, 1 function). IG_CREATE1 chain of
// include/ig/ig_twins.h. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_802096B0[];

IG_CREATE1(fn_800BCD64, 0x8, lbl_802096B0)
