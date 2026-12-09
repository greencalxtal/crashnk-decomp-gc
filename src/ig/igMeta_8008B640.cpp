// Engine unit .text 0x8008B640..0x8008B764: getMetaObject of a class
// (retail igCopyRenderDestinationAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802393A8;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8008B764();
extern "C" char lbl_801FFDD8[];
extern "C" void fn_8008B468();
extern "C" void fn_8008B7B0();
extern "C" void fn_80088EC4();
extern "C" char lbl_801FFDC8[];

extern "C" void igCopyRenderDestinationAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802393A8, igVisualAttribute_getMetaObject, fn_80086A54, fn_8008B764, lbl_801FFDD8, 0x34,
                (void*)fn_8008B468, (void*)0, (void*)fn_8008B7B0, (void*)0, (void*)lbl_801FFDC8);
    IG_META_RETURN(v, out)
}
