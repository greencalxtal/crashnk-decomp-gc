// Engine unit .text 0x800217C0..0x800218E0: getMetaObject with an explicit
// field description table and init chain, without the lazy setup call
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).
//
// The five stack arguments of fn_80057240 are (create, unused, init, unused,
// fields): the retail order is fn_800216DC, fn_80021624, 0, 0, lbl_801F14D0,
// and the class name argument is lbl_801F14D8.

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" igMetaObject* lbl_80232A40;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_800218E0();
extern "C" char lbl_801F14D0[];
extern "C" char lbl_801F14D8[];
extern "C" void fn_800216DC();
extern "C" void fn_80021624();

extern "C" void fn_800217C0(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80232A40, igMetaField_getMetaObject,
                fn_8001F6B0, fn_800218E0, lbl_801F14D8, 0x34,
                (void*)fn_800216DC, (void*)fn_80021624, 0, 0, lbl_801F14D0);
    IG_META_RETURN(v, out)
}
