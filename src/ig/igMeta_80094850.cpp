// Engine unit .text 0x80094850..0x800948D0: instance creation of a class
// with a vtable chain and immediate delete (retail fn_80094850, 1 function).
// The chain of the IG_CREATE macros in include/ig/ig_twins.h.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_801FEB08[];
extern "C" char lbl_801FE974[];
extern "C" char lbl_802023D8[];

IG_CREATE3(fn_80094850, 0x10, lbl_801FEB08, lbl_801FE974, lbl_802023D8)
