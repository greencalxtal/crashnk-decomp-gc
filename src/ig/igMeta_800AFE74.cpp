// Engine unit .text 0x800AFE74..0x800AFEDC: instance creation of a class
// and immediate delete (retail fn_800AFE74, 1 function). IG_CREATE1 chain of
// include/ig/ig_twins.h. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_80208244[];

IG_CREATE1(fn_800AFE74, 0x8, lbl_80208244)
