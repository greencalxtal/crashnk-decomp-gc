// Engine unit .text 0x800324E8..0x8003260C: getMetaObject of a class
// (retail fn_800324E8, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232C98;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8003260C();
extern "C" char lbl_801F4A08[];
extern "C" void fn_80032458();
extern "C" void fn_80032658();
extern "C" void fn_80032680();

extern "C" void fn_800324E8(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80232C98, fn_80058D54, fn_80010750, fn_8003260C, lbl_801F4A08, 0x8,
                (void*)fn_80032458, (void*)0, (void*)fn_80032658, (void*)fn_80032680, (void*)0);
    IG_META_RETURN(v, out)
}
