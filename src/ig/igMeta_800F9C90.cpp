// Engine unit .text 0x800F9C90..0x800F9DB4: getMetaObject of a class
// (retail igBillboard_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EC88;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_800F9DB4();
extern "C" char lbl_80215F18[];
extern "C" void fn_800F9A7C();
extern "C" void fn_800F9E00();
extern "C" void fn_80125230();
extern "C" char lbl_80215F10[];

extern "C" void igBillboard_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023EC88, igGroup_getMetaObject, fn_800EB7B8, fn_800F9DB4, lbl_80215F18, 0x40,
                (void*)fn_800F9A7C, (void*)0, (void*)fn_800F9E00, (void*)0, (void*)lbl_80215F10);
    IG_META_RETURN(v, out)
}
