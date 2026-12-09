// Engine unit .text 0x8009FF30..0x800A0054: getMetaObject of a class
// (retail igGamecubeController_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802398A8;
extern "C" void igController_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800A0054();
extern "C" igMetaObject* fn_8009E4AC();
extern "C" char lbl_80205748[];
extern "C" void fn_8009FE34();
extern "C" void fn_800A0064();
extern "C" void fn_8009EEB0();
extern "C" char lbl_80205740[];

extern "C" void igGamecubeController_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 0, &lbl_802398A8, igController_getMetaObject, fn_800A0054, fn_8009E4AC, lbl_80205748, 0x34,
                (void*)fn_8009FE34, (void*)0, (void*)fn_800A0064, (void*)0, (void*)lbl_80205740);
    IG_META_RETURN(v, out)
}
