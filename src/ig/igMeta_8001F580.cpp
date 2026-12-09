// Engine unit .text 0x8001F580..0x8001F6A0: getMetaObject with an explicit
// field description table and init chain, without the lazy setup call
// (1 function). Flags: cflags_engine in configure.py (GC/2.7).
//
// The five stack arguments of fn_80057240 are (create, unused, init, unused,
// fields): the retail order is fn_8001F49C, fn_8001F3E4, 0, 0, lbl_801F1038,
// and the class name argument is lbl_801F1040.

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" igMetaObject* lbl_80232A00;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_8001F6A0();
extern "C" char lbl_801F1038[];
extern "C" char lbl_801F1040[];
extern "C" void fn_8001F49C();
extern "C" void fn_8001F3E4();

extern "C" void fn_8001F580(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_80232A00, igMetaField_getMetaObject,
                fn_8001F6B0, fn_8001F6A0, lbl_801F1040, 0x34,
                (void*)fn_8001F49C, (void*)fn_8001F3E4, 0, 0, lbl_801F1038);
    IG_META_RETURN(v, out)
}
