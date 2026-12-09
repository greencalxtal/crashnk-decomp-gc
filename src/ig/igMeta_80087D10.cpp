// Engine unit .text 0x80087D10..0x80087E3C: getMetaObject of a class
// (retail fn_80087D10, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802392A8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80087E3C();
extern "C" char lbl_801FEC4C[];
extern "C" void fn_80087BC4();
extern "C" void fn_80087E88();
extern "C" void fn_80088008();
extern "C" void fn_80088EC4();
extern "C" char lbl_801FEC40[];

extern "C" void fn_80087D10(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802392A8, fn_80058D54, fn_80010750, fn_80087E3C, lbl_801FEC4C, 0x14,
                (void*)fn_80087BC4, (void*)0, (void*)fn_80087E88, (void*)fn_80088008, (void*)lbl_801FEC40);
    IG_META_RETURN(v, out)
}
