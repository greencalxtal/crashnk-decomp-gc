// REL unit .text 0x18BC10..0x18BCE8: allocates a 0x24-byte igObject, runs its
// constructor and stores the two-level vtable, reads the value at the +0x390
// offset of the engine globals, then destroys the object again. The member at
// +8 is released through fn_8006BD54 when its count reaches zero.
#include "ig/ig_twins.h"

extern "C" char lbl_1_data_1E2F8[], lbl_1_data_224AC[];
extern "C" void fn_8006BD54(void* block, void* chunk);

extern "C" void* fn_1_18BC10() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x24, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_1E2F8;
        *(void**)((char*)obj + 8) = 0;
        *(void**)obj = lbl_1_data_224AC;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_1_data_224AC;
        *(void**)obj = lbl_1_data_1E2F8;
        void* arr = *(void**)((char*)obj + 8);
        if (arr) {
            igS32 n = *(igS32*)((char*)arr - 4) - 1;
            *(igS32*)((char*)arr - 4) = n;
            if (n == 0)
                fn_8006BD54(*(void**)((char*)arr - 8), (char*)arr - 8);
        }
        __dl__8igObjectFPv(obj);
    }
    return result;
}
