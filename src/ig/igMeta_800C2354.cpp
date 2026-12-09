// Engine unit .text 0x800C2354..0x800C2478: getMetaObject of a class
// (retail igGamecubeScissorExt_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A6D8;
extern "C" void igScissorExt_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800C24C4();
extern "C" igMetaObject* fn_800C2478();
extern "C" char lbl_8020ABA8[];
extern "C" void fn_800C21E8();
extern "C" void fn_800C24D4();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020ABA0[];

extern "C" void igGamecubeScissorExt_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A6D8, igScissorExt_getMetaObject, fn_800C24C4, fn_800C2478, lbl_8020ABA8, 0x2C,
                (void*)fn_800C21E8, (void*)0, (void*)fn_800C24D4, (void*)0, (void*)lbl_8020ABA0);
    IG_META_RETURN(v, out)
}
