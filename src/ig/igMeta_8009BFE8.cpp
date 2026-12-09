// Engine unit .text 0x8009BFE8..0x8009C104: getMetaObject of a class
// (retail igVertexBlendMatrixAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802397B0;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8009C104();
extern "C" char lbl_802043F8[];
extern "C" void fn_8009BF38();
extern "C" void fn_80088EC4();
extern "C" void fn_8009C150();

extern "C" void igVertexBlendMatrixAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802397B0, igVisualAttribute_getMetaObject, fn_80086A54, fn_8009C104, lbl_802043F8, 0x50,
                (void*)fn_8009BF38, (void*)0, (void*)fn_8009C150, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
