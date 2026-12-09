// Engine unit .text 0x800AFA30..0x800AFA98: instance creation of a class
// and immediate delete (retail fn_800AFA30, 1 function). IG_CREATE1 chain of
// include/ig/ig_twins.h. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_802081DC[];

IG_CREATE1(fn_800AFA30, 0x8, lbl_802081DC)
