// Engine unit .text 0x8016A034..0x8016A158: getMetaObject of a class
// (retail igMessenger_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802429C8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8016A158();
extern "C" char lbl_80224FC8[];
extern "C" void fn_80169F50();
extern "C" void fn_8016A1A4();
extern "C" void fn_801688C4();
extern "C" char lbl_80224FC0[];

extern "C" void igMessenger_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 0, &lbl_802429C8, fn_80058D54, fn_80010750, fn_8016A158, lbl_80224FC8, 0xC,
                (void*)fn_80169F50, (void*)0, (void*)fn_8016A1A4, (void*)0, (void*)lbl_80224FC0);
    IG_META_RETURN(v, out)
}
