// Engine unit .text 0x800ACFA8..0x800AD0CC: getMetaObject of a class
// (retail igSphere_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239AB0;
extern "C" void igVolume_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800A252C();
extern "C" igMetaObject* fn_800AD0CC();
extern "C" char lbl_80207B10[];
extern "C" void fn_800ACF0C();
extern "C" void fn_800AD118();
extern "C" void fn_800A6634();
extern "C" void fn_800AD1D0();

extern "C" void igSphere_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239AB0, igVolume_getMetaObject, fn_800A252C, fn_800AD0CC, lbl_80207B10, 0x18,
                (void*)fn_800ACF0C, (void*)0, (void*)fn_800AD118, (void*)fn_800AD1D0, (void*)0);
    IG_META_RETURN(v, out)
}
