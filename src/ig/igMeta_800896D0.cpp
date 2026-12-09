// Engine unit .text 0x800896D0..0x800897EC: getMetaObject of a class
// (retail igBlendMatricesAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239320;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800897EC();
extern "C" char lbl_801FF378[];
extern "C" void fn_80089628();
extern "C" void fn_80088EC4();
extern "C" void fn_80089838();

extern "C" void igBlendMatricesAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239320, igVisualAttribute_getMetaObject, fn_80086A54, fn_800897EC, lbl_801FF378, 0x18,
                (void*)fn_80089628, (void*)0, (void*)fn_80089838, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
