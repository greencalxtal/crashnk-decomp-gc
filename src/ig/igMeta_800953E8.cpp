// Engine unit .text 0x800953E8..0x8009550C: getMetaObject of a class
// (retail igRenderDestinationAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802395D8;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8009550C();
extern "C" char lbl_8020269C[];
extern "C" void fn_800952B8();
extern "C" void fn_80095558();
extern "C" void fn_80088EC4();
extern "C" char lbl_80202690[];

extern "C" void igRenderDestinationAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802395D8, igVisualAttribute_getMetaObject, fn_80086A54, fn_8009550C, lbl_8020269C, 0x44,
                (void*)fn_800952B8, (void*)0, (void*)fn_80095558, (void*)0, (void*)lbl_80202690);
    IG_META_RETURN(v, out)
}
