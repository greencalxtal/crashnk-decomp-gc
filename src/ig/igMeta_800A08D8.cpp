// Engine unit .text 0x800A08D8..0x800A09FC: getMetaObject of a class
// (retail igGamecubeWindow_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802398D8;
extern "C" void igWindow_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800A0A48();
extern "C" igMetaObject* fn_800A09FC();
extern "C" char lbl_80205A50[];
extern "C" void fn_800A07A8();
extern "C" void fn_800A0A58();
extern "C" void fn_8009EEB0();
extern "C" char lbl_80205A48[];

extern "C" void igGamecubeWindow_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 0, &lbl_802398D8, igWindow_getMetaObject, fn_800A0A48, fn_800A09FC, lbl_80205A50, 0x30,
                (void*)fn_800A07A8, (void*)0, (void*)fn_800A0A58, (void*)0, (void*)lbl_80205A48);
    IG_META_RETURN(v, out)
}
