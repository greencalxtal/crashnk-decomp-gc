// REL unit .text 0x18C268..0x18C340: same allocation and vtable pattern as
// fn_1_18BC10 with a 0x34-byte object and the second vtable lbl_1_data_223AC.
#include "ig/ig_twins.h"

extern "C" char lbl_1_data_1E2F8[], lbl_1_data_223AC[];
extern "C" void fn_8006BD54(void* block, void* chunk);

extern "C" void* fn_1_18C268() {
    igObject* obj = (igObject*)__nw__8igObjectFUlP12igMemoryPool(0x34, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        *(void**)obj = lbl_1_data_1E2F8;
        *(void**)((char*)obj + 8) = 0;
        *(void**)obj = lbl_1_data_223AC;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    if (obj) {
        *(void**)obj = lbl_1_data_223AC;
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
