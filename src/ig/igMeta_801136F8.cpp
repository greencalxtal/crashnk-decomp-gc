// Engine unit .text 0x801136F8..0x8011381C: getMetaObject of a class
// (retail igGroup_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802408D8;
extern "C" void igNode_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FBA78();
extern "C" igMetaObject* fn_8011381C();
extern "C" char lbl_80218A20[];
extern "C" void fn_80113538();
extern "C" void fn_80113868();
extern "C" void fn_80125230();
extern "C" char lbl_80218A18[];

extern "C" void igGroup_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802408D8, igNode_getMetaObject, fn_800FBA78, fn_8011381C, lbl_80218A20, 0x20,
                (void*)fn_80113538, (void*)0, (void*)fn_80113868, (void*)0, (void*)lbl_80218A18);
    IG_META_RETURN(v, out)
}
