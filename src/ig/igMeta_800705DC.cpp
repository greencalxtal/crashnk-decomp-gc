// Engine unit .text 0x800705DC..0x800706F0: getMetaObject of a class
// (retail igThread_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233CA8;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_8003F2F8();
extern "C" char lbl_801FD248[];
extern "C" void fn_800706F0();

extern "C" void igThread_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 1, &lbl_80233CA8, igNamedObject_getMetaObject, fn_8002A8B0, fn_8003F2F8, lbl_801FD248, 0x30,
                (void*)0, (void*)0, (void*)fn_800706F0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
