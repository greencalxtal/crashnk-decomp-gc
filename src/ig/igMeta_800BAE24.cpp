// Engine unit .text 0x800BAE24..0x800BAF38: getMetaObject of a class
// (retail igDecalExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A2F0;
extern "C" void igContextExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800B9430();
extern "C" igMetaObject* fn_800BAF38();
extern "C" char lbl_802093C0[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800BAF84();

extern "C" void igDecalExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023A2F0, igContextExt_getMetaObject, fn_800B9430, fn_800BAF38, lbl_802093C0, 0x18,
                (void*)0, (void*)0, (void*)fn_800BAF84, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
