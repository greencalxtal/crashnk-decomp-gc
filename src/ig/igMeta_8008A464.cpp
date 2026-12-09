// Engine unit .text 0x8008A464..0x8008A580: getMetaObject of a class
// (retail igClearAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239358;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_8008A580();
extern "C" char lbl_801FF868[];
extern "C" void fn_8008A3BC();
extern "C" void fn_80088EC4();
extern "C" void fn_8008A5CC();

extern "C" void igClearAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239358, igVisualAttribute_getMetaObject, fn_80086A54, fn_8008A580, lbl_801FF868, 0x40,
                (void*)fn_8008A3BC, (void*)0, (void*)fn_8008A5CC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
