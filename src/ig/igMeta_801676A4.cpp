// Engine unit .text 0x801676A4..0x80167718: instance creation of a class
// with a vtable chain and immediate delete (retail fn_801676A4, 1 function).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, igU32 flag);
extern "C" void __dl__8igObjectFPv(void* object);
extern "C" void __ct__8igObjectFv(void* object);
extern "C" char lbl_8021F8C8[];
extern "C" char lbl_80224654[];

extern "C" void* fn_801676A4() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0xC, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021F8C8;
        *(void**)obj = lbl_80224654;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return result;
}
