// Engine unit .text 0x80090084..0x800901A0: getMetaObject of a class
// (retail igGeometryAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239490;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800901A0();
extern "C" char lbl_80200F1C[];
extern "C" void fn_800901EC();
extern "C" void fn_80088EC4();
extern "C" char lbl_80200F08[];

extern "C" void igGeometryAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 1, &lbl_80239490, igVisualAttribute_getMetaObject, fn_80086A54, fn_800901A0, lbl_80200F1C, 0x30,
                (void*)0, (void*)0, (void*)fn_800901EC, (void*)0, (void*)lbl_80200F08);
    IG_META_RETURN(v, out)
}
