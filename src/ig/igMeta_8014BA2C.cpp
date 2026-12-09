// Engine unit .text 0x8014BA2C..0x8014BA8C: register an object with its class meta,
// creating the meta first when it is missing (retail fn_8014BA2C, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" igMetaObject* lbl_80242778;
extern "C" void fn_8014BD40();
extern "C" void fn_8005A5AC(void* p, igMetaObject* meta);

extern "C" void fn_8014BA2C(void* unused, void* p) {
    if (lbl_80242778 == 0 || !(lbl_80242778->_24 & 4))
        fn_8014BD40();
    fn_8005A5AC(p, lbl_80242778);
}
