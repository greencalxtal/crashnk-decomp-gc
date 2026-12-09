// Engine unit .text 0x8011B538..0x8011B65C: getMetaObject of a class
// (retail igMorphSequenceData_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802409E8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8011B65C();
extern "C" char lbl_802198C4[];
extern "C" void fn_8011B3EC();
extern "C" void fn_8011B6A8();
extern "C" void fn_80125230();
extern "C" char lbl_802198B8[];

extern "C" void igMorphSequenceData_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802409E8, fn_80058D54, fn_80010750, fn_8011B65C, lbl_802198C4, 0x20,
                (void*)fn_8011B3EC, (void*)0, (void*)fn_8011B6A8, (void*)0, (void*)lbl_802198B8);
    IG_META_RETURN(v, out)
}
