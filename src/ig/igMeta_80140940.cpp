// Engine unit .text 0x80140940..0x80140A5C: getMetaObject of a class
// (retail igMemberFunctionAction_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802425A8;
extern "C" void igAction_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80140AA8();
extern "C" igMetaObject* fn_80140A5C();
extern "C" char lbl_8021E970[];
extern "C" void fn_801408A4();
extern "C" void fn_8014A2CC();
extern "C" void fn_80140AB8();

extern "C" void igMemberFunctionAction_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802425A8, igAction_getMetaObject, fn_80140AA8, fn_80140A5C, lbl_8021E970, 0x18,
                (void*)fn_801408A4, (void*)0, (void*)fn_80140AB8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
