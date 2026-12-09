// Engine unit .text 0x800E08F8..0x800E0A1C: getMetaObject of a class
// (retail igVisualContextCapabilityManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023B008;
extern "C" void igCapabilityManager_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800BB6C8();
extern "C" igMetaObject* fn_800E0A1C();
extern "C" char lbl_802122E0[];
extern "C" void fn_800E0808();
extern "C" void fn_800E0A68();
extern "C" void fn_800C7D3C();
extern "C" char lbl_802122D8[];

extern "C" void igVisualContextCapabilityManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023B008, igCapabilityManager_getMetaObject, fn_800BB6C8, fn_800E0A1C, lbl_802122E0, 0xC,
                (void*)fn_800E0808, (void*)0, (void*)fn_800E0A68, (void*)0, (void*)lbl_802122D8);
    IG_META_RETURN(v, out)
}
