// Engine unit .text 0x800FA3B8..0x800FA4D4: getMetaObject of a class
// (retail igBitMask_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023ECA0;
extern "C" void igUnsignedIntList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80020E38();
extern "C" igMetaObject* fn_800FA4D4();
extern "C" char lbl_802160F0[];
extern "C" void fn_800FA304();
extern "C" void fn_80125230();
extern "C" void fn_800FA520();

extern "C" void igBitMask_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023ECA0, igUnsignedIntList_getMetaObject, fn_80020E38, fn_800FA4D4, lbl_802160F0, 0x18,
                (void*)fn_800FA304, (void*)0, (void*)fn_800FA520, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
