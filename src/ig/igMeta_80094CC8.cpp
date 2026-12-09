// Engine unit .text 0x80094CC8..0x80094DE4: getMetaObject of a class
// (retail igProjectionMatrixAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802395D0;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_80094DE4();
extern "C" char lbl_80202578[];
extern "C" void fn_80094C18();
extern "C" void fn_80088EC4();
extern "C" void fn_80094E30();

extern "C" void igProjectionMatrixAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802395D0, igVisualAttribute_getMetaObject, fn_80086A54, fn_80094DE4, lbl_80202578, 0x4C,
                (void*)fn_80094C18, (void*)0, (void*)fn_80094E30, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
