// Engine unit .text 0x80143468..0x801434C8: register an object with its class meta,
// creating the meta first when it is missing (retail fn_80143468, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" igMetaObject* lbl_802425F8;
extern "C" void fn_801436A4();
extern "C" void fn_8005A5AC(void* p, igMetaObject* meta);

extern "C" void fn_80143468(void* unused, void* p) {
    if (lbl_802425F8 == 0 || !(lbl_802425F8->_24 & 4))
        fn_801436A4();
    fn_8005A5AC(p, lbl_802425F8);
}
