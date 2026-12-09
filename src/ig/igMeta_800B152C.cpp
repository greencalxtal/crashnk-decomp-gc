// Engine unit .text 0x800B152C..0x800B1648: getMetaObject of a class
// (retail igVolume_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239D50;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800B1648();
extern "C" char lbl_80208360[];
extern "C" void fn_800B1694();
extern "C" void fn_800A6634();
extern "C" void fn_800B16BC();

extern "C" void igVolume_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 1, &lbl_80239D50, fn_80058D54, fn_80010750, fn_800B1648, lbl_80208360, 0x8,
                (void*)0, (void*)0, (void*)fn_800B1694, (void*)fn_800B16BC, (void*)0);
    IG_META_RETURN(v, out)
}
