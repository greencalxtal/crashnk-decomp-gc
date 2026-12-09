// Engine unit .text 0x800F7E10..0x800F7F34: getMetaObject of a class
// (retail igAttrStack_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EC08;
extern "C" void igNonRefCountedObjectStack_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8009EE5C();
extern "C" igMetaObject* fn_800F7F34();
extern "C" char lbl_80215848[];
extern "C" void fn_800F7CFC();
extern "C" void fn_800F7F80();
extern "C" void fn_80125230();
extern "C" char lbl_80215838[];

extern "C" void igAttrStack_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023EC08, igNonRefCountedObjectStack_getMetaObject, fn_8009EE5C, fn_800F7F34, lbl_80215848, 0x34,
                (void*)fn_800F7CFC, (void*)0, (void*)fn_800F7F80, (void*)0, (void*)lbl_80215838);
    IG_META_RETURN(v, out)
}
