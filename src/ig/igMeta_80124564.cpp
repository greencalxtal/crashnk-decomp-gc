// Engine unit .text 0x80124564..0x80124680: getMetaObject of a class
// (retail fn_80124564, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241B50;
extern "C" void igObjectPool_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800F03EC();
extern "C" igMetaObject* fn_80124680();
extern "C" char lbl_8021AB18[];
extern "C" void fn_80124498();
extern "C" void fn_80125230();
extern "C" char lbl_8021AB10[];

extern "C" void fn_80124564(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241B50, igObjectPool_getMetaObject, fn_800F03EC, fn_80124680, lbl_8021AB18, 0x20,
                (void*)fn_80124498, (void*)0, (void*)0, (void*)0, (void*)lbl_8021AB10);
    IG_META_RETURN(v, out)
}
