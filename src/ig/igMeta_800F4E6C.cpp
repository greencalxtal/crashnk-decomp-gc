// Engine unit .text 0x800F4E6C..0x800F4F88: getMetaObject of a class
// (retail igAnimationSystem_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EBC0;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_800F4F88();
extern "C" char lbl_80215338[];
extern "C" void fn_800F4FD4();
extern "C" void fn_80125230();
extern "C" char lbl_80215330[];

extern "C" void igAnimationSystem_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 1, &lbl_8023EBC0, igNamedObject_getMetaObject, fn_8002A8B0, fn_800F4F88, lbl_80215338, 0x10,
                (void*)0, (void*)0, (void*)fn_800F4FD4, (void*)0, (void*)lbl_80215330);
    IG_META_RETURN(v, out)
}
