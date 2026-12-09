// Engine unit .text 0x800FA838..0x800FA95C: getMetaObject of a class
// (retail igBlendMatrixSelect_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023ECA8;
extern "C" void igAttrSet_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FA9A8();
extern "C" igMetaObject* fn_800FA95C();
extern "C" char lbl_80216220[];
extern "C" void fn_800FA5A8();
extern "C" void fn_800FA9B8();
extern "C" void fn_80125230();
extern "C" char lbl_80216218[];

extern "C" void igBlendMatrixSelect_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023ECA8, igAttrSet_getMetaObject, fn_800FA9A8, fn_800FA95C, lbl_80216220, 0xAC,
                (void*)fn_800FA5A8, (void*)0, (void*)fn_800FA9B8, (void*)0, (void*)lbl_80216218);
    IG_META_RETURN(v, out)
}
