// Engine unit .text 0x80097C3C..0x80097D60: getMetaObject of a class
// (retail igTextureAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239688;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_80097D60();
extern "C" char lbl_8020326C[];
extern "C" void fn_80097AA4();
extern "C" void fn_80097DAC();
extern "C" void fn_80088EC4();
extern "C" char lbl_80203258[];

extern "C" void igTextureAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239688, igVisualAttribute_getMetaObject, fn_80086A54, fn_80097D60, lbl_8020326C, 0x48,
                (void*)fn_80097AA4, (void*)0, (void*)fn_80097DAC, (void*)0, (void*)lbl_80203258);
    IG_META_RETURN(v, out)
}
