// Engine unit .text 0x80093A14..0x80093B38: getMetaObject of a class
// (retail fn_80093A14, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239590;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_80093B38();
extern "C" char lbl_80201EB0[];
extern "C" void fn_80093964();
extern "C" void fn_80093B84();
extern "C" void fn_80088EC4();
extern "C" void fn_80093C80();

extern "C" void fn_80093A14(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239590, igVisualAttribute_getMetaObject, fn_80086A54, fn_80093B38, lbl_80201EB0, 0x4C,
                (void*)fn_80093964, (void*)0, (void*)fn_80093B84, (void*)fn_80093C80, (void*)0);
    IG_META_RETURN(v, out)
}
