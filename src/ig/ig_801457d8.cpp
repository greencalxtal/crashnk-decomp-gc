// ig unit .text 0x801457D8-0x80145874
// Temporary color changer instance: a 0x58-byte object holding four 0x10-byte slots.
#include "ig/ig_twins.h"

extern "C" char lbl_8021F44C[], lbl_8021F3F8[], lbl_8021F3A4[];
extern "C" void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
extern "C" void fn_80145568();

extern "C" void* fn_801457D8() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x58, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_8021F44C;
        *(void**)obj = lbl_8021F3F8;
        fn_80007024((char*)obj + 8, (void*)fn_80145568, 0, 0x10, 4);
        *(void**)obj = lbl_8021F3A4;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    __dl__8igObjectFPv(obj);
    return result;
}
