// Engine unit .text 0x800AFF04..0x800B0020: getMetaObject of a class
// (retail igVectorMorphing_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239C10;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800B0020();
extern "C" char lbl_80208230[];
extern "C" void fn_800AFE74();
extern "C" void fn_800A6634();
extern "C" void fn_800B006C();

extern "C" void igVectorMorphing_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239C10, fn_80058D54, fn_80010750, fn_800B0020, lbl_80208230, 0x8,
                (void*)fn_800AFE74, (void*)0, (void*)0, (void*)fn_800B006C, (void*)0);
    IG_META_RETURN(v, out)
}
