// Engine unit .text 0x80096590..0x800966AC: getMetaObject of a class
// (retail igStencilFunctionAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239648;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800966AC();
extern "C" char lbl_80202D18[];
extern "C" void fn_800964E8();
extern "C" void fn_80088EC4();
extern "C" void fn_800966F8();

extern "C" void igStencilFunctionAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239648, igVisualAttribute_getMetaObject, fn_80086A54, fn_800966AC, lbl_80202D18, 0x28,
                (void*)fn_800964E8, (void*)0, (void*)fn_800966F8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
