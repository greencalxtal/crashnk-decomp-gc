// Engine unit .text 0x800915A4..0x800916C8: getMetaObject of a class
// (retail igLightAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802394E0;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800916C8();
extern "C" char lbl_802013F0[];
extern "C" void fn_800914A8();
extern "C" void fn_80091714();
extern "C" void fn_80088EC4();
extern "C" char lbl_802013E8[];

extern "C" void igLightAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802394E0, igVisualAttribute_getMetaObject, fn_80086A54, fn_800916C8, lbl_802013F0, 0x94,
                (void*)fn_800914A8, (void*)0, (void*)fn_80091714, (void*)0, (void*)lbl_802013E8);
    IG_META_RETURN(v, out)
}
