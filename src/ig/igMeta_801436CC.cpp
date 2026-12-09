// Engine unit .text 0x801436CC..0x801437F0: getMetaObject of a class
// (retail igBoxModel_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802425F8;
extern "C" void igGuiComponentModel_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8014383C();
extern "C" igMetaObject* fn_801437F0();
extern "C" char lbl_8021EFE8[];
extern "C" void fn_80143578();
extern "C" void fn_8014384C();
extern "C" void fn_8014A2CC();
extern "C" char lbl_8021EFE0[];

extern "C" void igBoxModel_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802425F8, igGuiComponentModel_getMetaObject, fn_8014383C, fn_801437F0, lbl_8021EFE8, 0x28,
                (void*)fn_80143578, (void*)0, (void*)fn_8014384C, (void*)0, (void*)lbl_8021EFE0);
    IG_META_RETURN(v, out)
}
