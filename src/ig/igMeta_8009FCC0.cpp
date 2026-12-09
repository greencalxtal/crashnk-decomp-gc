// Engine unit .text 0x8009FCC0..0x8009FDD4: getMetaObject of a class
// (retail igGamecubeControllerManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802398A0;
extern "C" void igControllerManager_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8009FDD4();
extern "C" igMetaObject* fn_8009E204();
extern "C" char lbl_802056D0[];
extern "C" void fn_8009EEB0();
extern "C" void fn_8009FBB4();

extern "C" void igGamecubeControllerManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 0, &lbl_802398A0, igControllerManager_getMetaObject, fn_8009FDD4, fn_8009E204, lbl_802056D0, 0xC,
                (void*)fn_8009FBB4, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
