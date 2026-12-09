// Engine unit .text 0x8014BD68..0x8014BE8C: getMetaObject of a class
// (retail igGuiSystemModel_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242778;
extern "C" void igModel_getMetaObject(igMetaObject**);
extern "C" igU32 fn_801494E4();
extern "C" igMetaObject* fn_8014BE8C();
extern "C" char lbl_802203F8[];
extern "C" void fn_8014BB7C();
extern "C" void fn_8014BED8();
extern "C" void fn_8014A2CC();
extern "C" char lbl_802203F0[];

extern "C" void igGuiSystemModel_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242778, igModel_getMetaObject, fn_801494E4, fn_8014BE8C, lbl_802203F8, 0xB8,
                (void*)fn_8014BB7C, (void*)0, (void*)fn_8014BED8, (void*)0, (void*)lbl_802203F0);
    IG_META_RETURN(v, out)
}
