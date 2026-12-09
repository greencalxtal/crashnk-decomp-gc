// Engine unit .text 0x8013C8DC..0x8013C9F8: getMetaObject of a class
// (retail igBoolObject_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802424F8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8013C9F8();
extern "C" char lbl_8021DEC8[];
extern "C" void fn_8013C84C();
extern "C" void fn_801405BC();
extern "C" void fn_8013CA44();

extern "C" void igBoolObject_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801405BC();
    fn_80057240(&v[0], 0, &lbl_802424F8, fn_80058D54, fn_80010750, fn_8013C9F8, lbl_8021DEC8, 0xC,
                (void*)fn_8013C84C, (void*)0, (void*)fn_8013CA44, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
