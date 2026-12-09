// Engine unit .text 0x800AA878..0x800AA99C: getMetaObject of a class
// (retail igPlane_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239A88;
extern "C" void igVolume_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800A252C();
extern "C" igMetaObject* fn_800AA99C();
extern "C" char lbl_802078B8[];
extern "C" void fn_800AA7DC();
extern "C" void fn_800AA9E8();
extern "C" void fn_800A6634();
extern "C" void fn_800AAA78();

extern "C" void igPlane_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239A88, igVolume_getMetaObject, fn_800A252C, fn_800AA99C, lbl_802078B8, 0x1C,
                (void*)fn_800AA7DC, (void*)0, (void*)fn_800AA9E8, (void*)fn_800AAA78, (void*)0);
    IG_META_RETURN(v, out)
}
