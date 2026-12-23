// main_rel unit .text 0x20D74C-0x20D828: instance creation of a trail class.
#include "ig/ig_twins.h"

extern "C" {
extern char lbl_1_data_1E2F8[], lbl_80219D14[], lbl_80218990[];
extern char lbl_802155B8[], lbl_80218628[], lbl_1_data_2C418[], lbl_1_data_2EF64[];
void fn_1_20D828(void* obj, int flag);
}

#define W(off) *(void**)((char*)obj + off)

extern "C" void* fn_1_20D74C() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0xA8, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        W(0) = lbl_1_data_1E2F8;
        W(8) = 0;
        W(0) = lbl_80219D14;
        W(0xC) = 0;
        W(0x10) = 0;
        W(0) = lbl_80218990;
        W(0x1C) = 0;
        W(0) = lbl_802155B8;
        W(0x20) = 0;
        W(0) = lbl_80218628;
        W(0x28) = 0;
        W(0) = lbl_1_data_2C418;
        W(0x38) = 0;
        W(0x40) = 0;
        W(0x44) = 0;
        W(0) = lbl_1_data_2EF64;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    fn_1_20D828(obj, 1);
    return result;
}
