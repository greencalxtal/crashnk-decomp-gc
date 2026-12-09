// Engine unit .text 0x801433F8..0x80143458: register an object with its class meta,
// creating the meta first when it is missing (retail fn_801433F8, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_object.h"

extern "C" igMetaObject* lbl_80242710;
extern "C" void fn_8014934C();
extern "C" void fn_8005A5AC(void* p, igMetaObject* meta);

extern "C" void fn_801433F8(void* unused, void* p) {
    if (lbl_80242710 == 0 || !(lbl_80242710->_24 & 4))
        fn_8014934C();
    fn_8005A5AC(p, lbl_80242710);
}
