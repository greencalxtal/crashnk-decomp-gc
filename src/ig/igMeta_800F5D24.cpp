// Engine unit .text 0x800F5D24..0x800F5E48: getMetaObject of a class
// (retail igAttrSet_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EBE8;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_800F5E48();
extern "C" char lbl_80215650[];
extern "C" void fn_800F5B10();
extern "C" void fn_800F5E94();
extern "C" void fn_80125230();
extern "C" char lbl_80215648[];

extern "C" void igAttrSet_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023EBE8, igGroup_getMetaObject, fn_800EB7B8, fn_800F5E48, lbl_80215650, 0x28,
                (void*)fn_800F5B10, (void*)0, (void*)fn_800F5E94, (void*)0, (void*)lbl_80215648);
    IG_META_RETURN(v, out)
}
