// Engine unit .text 0x800B9FD0..0x800BA0EC: getMetaObject of a class
// (retail igClut_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A2B0;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800BA0EC();
extern "C" char lbl_80208F08[];
extern "C" void fn_800B9F40();
extern "C" void fn_800C7D3C();
extern "C" void fn_800BA138();

extern "C" void igClut_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A2B0, fn_80058D54, fn_80010750, fn_800BA0EC, lbl_80208F08, 0x20,
                (void*)fn_800B9F40, (void*)0, (void*)fn_800BA138, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
