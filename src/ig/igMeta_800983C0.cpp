// Engine unit .text 0x800983C0..0x800984EC: getMetaObject of a class
// (retail fn_800983C0, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802396C8;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_800984EC();
extern "C" char lbl_80203510[];
extern "C" void fn_800982C4();
extern "C" void fn_80098538();
extern "C" void fn_80098614();
extern "C" void fn_80088EC4();
extern "C" char lbl_80203508[];

extern "C" void fn_800983C0(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802396C8, igVisualAttribute_getMetaObject, fn_80086A54, fn_800984EC, lbl_80203510, 0x14,
                (void*)fn_800982C4, (void*)0, (void*)fn_80098538, (void*)fn_80098614, (void*)lbl_80203508);
    IG_META_RETURN(v, out)
}
