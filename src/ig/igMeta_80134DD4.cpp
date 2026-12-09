// Engine unit .text 0x80134DD4..0x80134EF8: getMetaObject of a class
// (retail igTransform_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802422C8;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_80134EF8();
extern "C" char lbl_8021D8BC[];
extern "C" void fn_80134B7C();
extern "C" void fn_80134F44();
extern "C" void fn_80125230();
extern "C" char lbl_8021D8B0[];

extern "C" void igTransform_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802422C8, igGroup_getMetaObject, fn_800EB7B8, fn_80134EF8, lbl_8021D8BC, 0x6C,
                (void*)fn_80134B7C, (void*)0, (void*)fn_80134F44, (void*)0, (void*)lbl_8021D8B0);
    IG_META_RETURN(v, out)
}
