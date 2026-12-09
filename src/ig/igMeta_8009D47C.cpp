// Engine unit .text 0x8009D47C..0x8009D5A0: getMetaObject of a class
// (retail igViewportAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802397F0;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8009D5A0();
extern "C" char lbl_80204998[];
extern "C" void fn_8009D380();
extern "C" void fn_8009D5EC();
extern "C" void fn_80088EC4();
extern "C" char lbl_80204990[];

extern "C" void igViewportAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802397F0, igVisualAttribute_getMetaObject, fn_80086A54, fn_8009D5A0, lbl_80204998, 0x28,
                (void*)fn_8009D380, (void*)0, (void*)fn_8009D5EC, (void*)0, (void*)lbl_80204990);
    IG_META_RETURN(v, out)
}
