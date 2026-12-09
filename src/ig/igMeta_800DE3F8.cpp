// Engine unit .text 0x800DE3F8..0x800DE50C: getMetaObject of a class
// (retail igVertexArray_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023ADA8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800DE50C();
extern "C" char lbl_80211CB8[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800DE558();

extern "C" void igVertexArray_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023ADA8, fn_80058D54, fn_80010750, fn_800DE50C, lbl_80211CB8, 0x18,
                (void*)0, (void*)0, (void*)fn_800DE558, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
