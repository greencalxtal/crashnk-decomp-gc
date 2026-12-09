// Engine unit .text 0x800D9A14..0x800D9B30: getMetaObject of a class
// (retail igVertexArray1_1_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AD18;
extern "C" void igVertexArray_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800D9B30();
extern "C" igMetaObject* fn_800C2CB0();
extern "C" char lbl_802112D8[];
extern "C" void fn_800D9B40();
extern "C" void fn_800C7D3C();
extern "C" void fn_800D9CF8();

extern "C" void igVertexArray1_1_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AD18, igVertexArray_getMetaObject, fn_800D9B30, fn_800C2CB0, lbl_802112D8, 0x30,
                (void*)0, (void*)0, (void*)fn_800D9B40, (void*)fn_800D9CF8, (void*)0);
    IG_META_RETURN(v, out)
}
