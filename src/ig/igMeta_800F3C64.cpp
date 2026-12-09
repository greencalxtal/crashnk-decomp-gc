// Engine unit .text 0x800F3C64..0x800F3D88: getMetaObject of a class
// (retail igAnimation_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E758;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_800F3D88();
extern "C" char lbl_80214A24[];
extern "C" void fn_800F3A90();
extern "C" void fn_800F3DD4();
extern "C" void fn_80125230();
extern "C" char lbl_80214A10[];

extern "C" void igAnimation_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E758, igNamedObject_getMetaObject, fn_8002A8B0, fn_800F3D88, lbl_80214A24, 0x40,
                (void*)fn_800F3A90, (void*)0, (void*)fn_800F3DD4, (void*)0, (void*)lbl_80214A10);
    IG_META_RETURN(v, out)
}
