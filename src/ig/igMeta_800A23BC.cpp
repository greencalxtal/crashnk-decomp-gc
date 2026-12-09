// Engine unit .text 0x800A23BC..0x800A24E0: getMetaObject of a class
// (retail igAABox_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239928;
extern "C" void igVolume_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800A252C();
extern "C" igMetaObject* fn_800A24E0();
extern "C" char lbl_80206550[];
extern "C" void fn_800A2320();
extern "C" void fn_800A253C();
extern "C" void fn_800A6634();
extern "C" void fn_800A2608();

extern "C" void igAABox_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239928, igVolume_getMetaObject, fn_800A252C, fn_800A24E0, lbl_80206550, 0x20,
                (void*)fn_800A2320, (void*)0, (void*)fn_800A253C, (void*)fn_800A2608, (void*)0);
    IG_META_RETURN(v, out)
}
