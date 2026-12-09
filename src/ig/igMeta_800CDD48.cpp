// Engine unit .text 0x800CDD48..0x800CDE5C: getMetaObject of a class
// (retail igMultiTextureExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023ABB0;
extern "C" void igContextExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800B9430();
extern "C" igMetaObject* fn_800CDE5C();
extern "C" char lbl_802101F0[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800CDEA8();

extern "C" void igMultiTextureExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023ABB0, igContextExt_getMetaObject, fn_800B9430, fn_800CDE5C, lbl_802101F0, 0x14,
                (void*)0, (void*)0, (void*)fn_800CDEA8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
