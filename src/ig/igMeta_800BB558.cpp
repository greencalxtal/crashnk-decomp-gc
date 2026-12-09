// Engine unit .text 0x800BB558..0x800BB66C: getMetaObject of a class
// (retail igExternalImageEntry_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A300;
extern "C" void fn_80038380(igMetaObject**);
extern "C" igU32 fn_800BB6B8();
extern "C" igMetaObject* fn_800BB66C();
extern "C" char lbl_802094A0[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800BB380();

extern "C" void igExternalImageEntry_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A300, fn_80038380, fn_800BB6B8, fn_800BB66C, lbl_802094A0, 0x2C,
                (void*)fn_800BB380, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
