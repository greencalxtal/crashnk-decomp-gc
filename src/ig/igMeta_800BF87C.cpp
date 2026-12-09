// Engine unit .text 0x800BF87C..0x800BF998: getMetaObject of a class
// (retail igGamecubeImage_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A440;
extern "C" void igMemoryImage_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800BF9E4();
extern "C" igMetaObject* fn_800BF998();
extern "C" char lbl_80209E08[];
extern "C" void fn_800BF72C();
extern "C" void fn_800C7D3C();
extern "C" void fn_800BF9F4();

extern "C" void igGamecubeImage_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A440, igMemoryImage_getMetaObject, fn_800BF9E4, fn_800BF998, lbl_80209E08, 0xD8,
                (void*)fn_800BF72C, (void*)0, (void*)fn_800BF9F4, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
