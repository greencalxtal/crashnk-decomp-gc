// Engine unit .text 0x8009958C..0x800996B0: getMetaObject of a class
// (retail igTextureFunctionAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239708;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800996B0();
extern "C" char lbl_80203990[];
extern "C" void fn_800994E4();
extern "C" void fn_800996FC();
extern "C" void fn_80088EC4();
extern "C" void fn_80099830();

extern "C" void igTextureFunctionAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239708, igVisualAttribute_getMetaObject, fn_80086A54, fn_800996B0, lbl_80203990, 0x28,
                (void*)fn_800994E4, (void*)0, (void*)fn_800996FC, (void*)fn_80099830, (void*)0);
    IG_META_RETURN(v, out)
}
