// Engine unit .text 0x80151290..0x801512F0: register an object with its class meta,
// creating the meta first when it is missing (retail fn_80151290, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" igMetaObject* lbl_80242890;
extern "C" void fn_801514D8();
extern "C" void fn_8005A5AC(void* p, igMetaObject* meta);

extern "C" void fn_80151290(void* unused, void* p) {
    if (lbl_80242890 == 0 || !(lbl_80242890->_24 & 4))
        fn_801514D8();
    fn_8005A5AC(p, lbl_80242890);
}
