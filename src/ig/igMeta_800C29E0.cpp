// Engine unit .text 0x800C29E0..0x800C2AFC: getMetaObject of a class
// (retail fn_800C29E0, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A700;
extern "C" void igVertexArray1_1_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800C2B48();
extern "C" igMetaObject* fn_800C2AFC();
extern "C" char lbl_8020ADD8[];
extern "C" void fn_800C28D0();
extern "C" void fn_800C7D3C();
extern "C" void fn_800C2B58();

extern "C" void fn_800C29E0(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A700, igVertexArray1_1_getMetaObject, fn_800C2B48, fn_800C2AFC, lbl_8020ADD8, 0x48,
                (void*)fn_800C28D0, (void*)0, (void*)fn_800C2B58, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
