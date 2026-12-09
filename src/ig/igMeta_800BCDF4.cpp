// Engine unit .text 0x800BCDF4..0x800BCF10: getMetaObject of a class
// (retail igGamecubeCapabilityManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A438;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800BCF10();
extern "C" char lbl_80209AF8[];
extern "C" void fn_800BCD64();
extern "C" void fn_800C7D3C();
extern "C" void fn_800BCF5C();

extern "C" void igGamecubeCapabilityManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A438, fn_80058D54, fn_80010750, fn_800BCF10, lbl_80209AF8, 0x8,
                (void*)fn_800BCD64, (void*)0, (void*)0, (void*)fn_800BCF5C, (void*)0);
    IG_META_RETURN(v, out)
}
