// Engine unit .text 0x8009B4D4..0x8009B5F0: getMetaObject of a class
// (retail igTimeAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239780;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8009B5F0();
extern "C" char lbl_80204178[];
extern "C" void fn_8009B42C();
extern "C" void fn_80088EC4();
extern "C" void fn_8009B63C();

extern "C" void igTimeAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239780, igVisualAttribute_getMetaObject, fn_80086A54, fn_8009B5F0, lbl_80204178, 0x18,
                (void*)fn_8009B42C, (void*)0, (void*)fn_8009B63C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
