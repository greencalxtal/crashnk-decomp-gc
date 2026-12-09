// Engine unit .text 0x8002487C..0x80024BB4: class registration boilerplate
// (7 functions). The shapes are the macros of include/ig/ig_twins.h; retail
// names of the helpers are unknown, so every function keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

IG_INSTANTIATE(fn_8002487C, fn_8002493C, lbl_80232AA8)
IG_CREATE3(fn_800248BC, 0x14, __vt__10igDataList, lbl_801F1D28, lbl_801F1CD4)
IG_ARK(fn_8002493C, igUnsignedCharList_getMetaObject)
IG_GMO_INIT(igUnsignedCharList_getMetaObject, lbl_80232AA8, igDataList_getMetaObject, fn_8001EC98, fn_80024A80, lbl_801F1CB8, 0x14, fn_800248BC, fn_80024ACC)
IG_GETMETA(fn_80024A80, lbl_80232AA8, fn_8002493C)
IG_LIST_INIT(fn_80024ACC, lbl_80232AA8, lbl_801F1CCC, lbl_80233D1C, fn_80071258, lbl_80232AAC)
IG_GETTER_META(fn_80024BA4, lbl_80232AA8)
