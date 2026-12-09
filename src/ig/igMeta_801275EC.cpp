// Engine unit .text 0x801275EC..0x80127710: getMetaObject of a class
// (retail igSimpleShader_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241BE8;
extern "C" void igShader2_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8012775C();
extern "C" igMetaObject* fn_80127710();
extern "C" char lbl_8021B6C4[];
extern "C" void fn_80127504();
extern "C" void fn_8012776C();
extern "C" void fn_80125230();
extern "C" char lbl_8021B6B0[];

extern "C" void igSimpleShader_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241BE8, igShader2_getMetaObject, fn_8012775C, fn_80127710, lbl_8021B6C4, 0x34,
                (void*)fn_80127504, (void*)0, (void*)fn_8012776C, (void*)0, (void*)lbl_8021B6B0);
    IG_META_RETURN(v, out)
}
