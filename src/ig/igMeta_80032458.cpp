// Engine unit .text 0x80032458..0x800324C0: instance creation of a class
// and immediate delete (retail fn_80032458, 1 function). IG_CREATE1 chain of
// include/ig/ig_twins.h. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_801F4A18[];

IG_CREATE1(fn_80032458, 0x8, lbl_801F4A18)
