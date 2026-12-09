// Engine unit .text 0x80098874..0x80098990: getMetaObject of a class
// (retail igTextureCoordSourceAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802396D8;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_80098990();
extern "C" char lbl_80203650[];
extern "C" void fn_800987CC();
extern "C" void fn_80088EC4();
extern "C" void fn_800989DC();

extern "C" void igTextureCoordSourceAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802396D8, igVisualAttribute_getMetaObject, fn_80086A54, fn_80098990, lbl_80203650, 0x18,
                (void*)fn_800987CC, (void*)0, (void*)fn_800989DC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
