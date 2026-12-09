// Engine unit .text 0x800BC760..0x800BC884: getMetaObject of a class
// (retail igFileImagePng_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A310;
extern "C" void igFileImage_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800BC8D0();
extern "C" igMetaObject* fn_800BC884();
extern "C" char lbl_802095D8[];
extern "C" void fn_800BC5D8();
extern "C" void fn_800BC8E0();
extern "C" void fn_800C7D3C();
extern "C" char lbl_802095D0[];

extern "C" void igFileImagePng_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A310, igFileImage_getMetaObject, fn_800BC8D0, fn_800BC884, lbl_802095D8, 0x60,
                (void*)fn_800BC5D8, (void*)0, (void*)fn_800BC8E0, (void*)0, (void*)lbl_802095D0);
    IG_META_RETURN(v, out)
}
