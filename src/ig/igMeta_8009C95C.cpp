// Engine unit .text 0x8009C95C..0x8009CA80: getMetaObject of a class
// (retail igVertexBlendMatrixListAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802397C0;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8009CA80();
extern "C" char lbl_80204538[];
extern "C" void fn_8009C84C();
extern "C" void fn_8009CACC();
extern "C" void fn_80088EC4();
extern "C" char lbl_80204530[];

extern "C" void igVertexBlendMatrixListAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802397C0, igVisualAttribute_getMetaObject, fn_80086A54, fn_8009CA80, lbl_80204538, 0x9C,
                (void*)fn_8009C84C, (void*)0, (void*)fn_8009CACC, (void*)0, (void*)lbl_80204530);
    IG_META_RETURN(v, out)
}
