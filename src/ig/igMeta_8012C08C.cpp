// Engine unit .text 0x8012C08C..0x8012C1A8: getMetaObject of a class
// (retail fn_8012C08C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241FE8;
extern "C" void igObjectPool_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800F03EC();
extern "C" igMetaObject* fn_8012C1A8();
extern "C" char lbl_8021BFD8[];
extern "C" void fn_8012BFC0();
extern "C" void fn_80125230();
extern "C" char lbl_8021BFD0[];

extern "C" void fn_8012C08C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241FE8, igObjectPool_getMetaObject, fn_800F03EC, fn_8012C1A8, lbl_8021BFD8, 0x20,
                (void*)fn_8012BFC0, (void*)0, (void*)0, (void*)0, (void*)lbl_8021BFD0);
    IG_META_RETURN(v, out)
}
