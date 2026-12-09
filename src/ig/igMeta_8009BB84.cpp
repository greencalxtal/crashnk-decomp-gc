// Engine unit .text 0x8009BB84..0x8009BCA0: getMetaObject of a class
// (retail igVectorConstantAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802397A0;
extern "C" void igCustomStateCollectionAttr_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8008DAAC();
extern "C" igMetaObject* fn_8009BCA0();
extern "C" char lbl_802042C0[];
extern "C" void fn_8009BAD0();
extern "C" void fn_80088EC4();
extern "C" void fn_8009BCEC();

extern "C" void igVectorConstantAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802397A0, igCustomStateCollectionAttr_getMetaObject, fn_8008DAAC, fn_8009BCA0, lbl_802042C0, 0x20,
                (void*)fn_8009BAD0, (void*)0, (void*)fn_8009BCEC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
