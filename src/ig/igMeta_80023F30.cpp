// Engine unit .text 0x80023F30..0x800241B8: class registration boilerplate
// (7 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_80023F30, fn_80024008, lbl_80232A90)
IG_CREATE5(fn_80023F70, 0x14, __vt__10igDataList, __vt__16igTList_801F1880, __vt__25igNonRefCountedObjectList, lbl_801F1A88, lbl_801F1A30)
IG_ARK(fn_80024008, fn_80024030)
IG_GMO_FIELDS(fn_80024030, lbl_80232A90, igNonRefCountedObjectList_getMetaObject, fn_80024198, fn_8002414C, lbl_801F1A20, 0x14, fn_80023F70, lbl_801F1A18)
IG_GETMETA(fn_8002414C, lbl_80232A90, fn_80024008)
IG_GETTER(fn_80024198, lbl_802336D0)
IG_GETTER_META(fn_800241A8, lbl_80232A90)
