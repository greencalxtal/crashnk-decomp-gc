// Engine unit .text 0x8011BBA0..0x8011BCC4: getMetaObject of a class
// (retail igMorphSequence_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240A10;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8011BCC4();
extern "C" char lbl_80219AAC[];
extern "C" void fn_8011BA88();
extern "C" void fn_8011BD10();
extern "C" void fn_80125230();
extern "C" char lbl_80219AA0[];

extern "C" void igMorphSequence_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240A10, fn_80058D54, fn_80010750, fn_8011BCC4, lbl_80219AAC, 0x40,
                (void*)fn_8011BA88, (void*)0, (void*)fn_8011BD10, (void*)0, (void*)lbl_80219AA0);
    IG_META_RETURN(v, out)
}
