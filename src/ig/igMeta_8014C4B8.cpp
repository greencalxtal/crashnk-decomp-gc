// Engine unit .text 0x8014C4B8..0x8014C5DC: getMetaObject of a class
// (retail igMousePosObserver_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802427B0;
extern "C" void igView_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80144304();
extern "C" igMetaObject* fn_8014C5DC();
extern "C" char lbl_802205A4[];
extern "C" void fn_8014C354();
extern "C" void fn_8014C628();
extern "C" void fn_8014A2CC();
extern "C" char lbl_80220590[];

extern "C" void igMousePosObserver_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802427B0, igView_getMetaObject, fn_80144304, fn_8014C5DC, lbl_802205A4, 0x64,
                (void*)fn_8014C354, (void*)0, (void*)fn_8014C628, (void*)0, (void*)lbl_80220590);
    IG_META_RETURN(v, out)
}
