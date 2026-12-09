// Engine unit .text 0x8012E590..0x8012E6AC: getMetaObject of a class
// (retail igObjectPool_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802420A8;
extern "C" void igObjectList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80023988();
extern "C" igMetaObject* fn_8012E6AC();
extern "C" char lbl_8021C940[];
extern "C" void fn_8012E4DC();
extern "C" void fn_80125230();
extern "C" void fn_8012E6F8();

extern "C" void igObjectPool_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802420A8, igObjectList_getMetaObject, fn_80023988, fn_8012E6AC, lbl_8021C940, 0x20,
                (void*)fn_8012E4DC, (void*)0, (void*)fn_8012E6F8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
