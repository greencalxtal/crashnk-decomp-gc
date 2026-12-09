// Engine unit .text 0x80093408..0x80093488: instance creation of a class
// with a vtable chain and immediate delete (retail fn_80093408, 1 function).
// The chain of the IG_CREATE macros in include/ig/ig_twins.h.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_801FE974[];
extern "C" char lbl_80201D18[];

IG_CREATE3(fn_80093408, 0x10, lbl_801FEB08, lbl_801FE974, lbl_80201D18)
