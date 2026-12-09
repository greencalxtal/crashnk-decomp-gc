// Engine unit .text 0x800D8038..0x800D815C: getMetaObject of a class
// (retail igTgaLoader_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023ACE0;
extern "C" void igImageLoader_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800D81A8();
extern "C" igMetaObject* fn_800D815C();
extern "C" char lbl_80211008[];
extern "C" void fn_800D7F3C();
extern "C" void fn_800D81B8();
extern "C" void fn_800C7D3C();
extern "C" char lbl_80211000[];

extern "C" void igTgaLoader_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023ACE0, igImageLoader_getMetaObject, fn_800D81A8, fn_800D815C, lbl_80211008, 0x30,
                (void*)fn_800D7F3C, (void*)0, (void*)fn_800D81B8, (void*)0, (void*)lbl_80211000);
    IG_META_RETURN(v, out)
}
