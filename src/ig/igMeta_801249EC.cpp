// Engine unit .text 0x801249EC..0x80124B08: getMetaObject of a class
// (retail fn_801249EC, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241B60;
extern "C" void igObjectPool_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800F03EC();
extern "C" igMetaObject* fn_80124B08();
extern "C" char lbl_8021ACB8[];
extern "C" void fn_80124920();
extern "C" void fn_80125230();
extern "C" char lbl_8021ACB0[];

extern "C" void fn_801249EC(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241B60, igObjectPool_getMetaObject, fn_800F03EC, fn_80124B08, lbl_8021ACB8, 0x20,
                (void*)fn_80124920, (void*)0, (void*)0, (void*)0, (void*)lbl_8021ACB0);
    IG_META_RETURN(v, out)
}
