// Engine unit .text 0x800C4124..0x800C4238: getMetaObject of a class
// (retail igGenericCapabilityManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A998;
extern "C" void igCapabilityManager_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800BB6C8();
extern "C" igMetaObject* fn_800C4238();
extern "C" char lbl_8020C4B8[];
extern "C" void fn_800C7D3C();
extern "C" void fn_800C4088();

extern "C" void igGenericCapabilityManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A998, igCapabilityManager_getMetaObject, fn_800BB6C8, fn_800C4238, lbl_8020C4B8, 0x8,
                (void*)fn_800C4088, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
