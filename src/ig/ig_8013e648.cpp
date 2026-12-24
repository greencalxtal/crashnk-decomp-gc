// ig unit .text 0x8013E648-0x8013E6B8 (retail fn_8013E648, 1 function).
// Creates a 0x48-byte instance, stores its vtable, runs the sub-object init
// fn_800A66FC on obj+8, then reads the engine default-value offset (+0x390)
// from the instance and deletes it. Same shape as fn_80093964 (see
// src/ig/igMeta_80093964.cpp). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" char lbl_8021E3BC[];
extern "C" void fn_800A66FC(void* p);

extern "C" void* fn_8013E648() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x48, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021E3BC;
        fn_800A66FC((char*)obj + 0x8);
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return result;
}
