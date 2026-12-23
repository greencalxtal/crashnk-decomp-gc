// main_rel unit .text 0x20DC28-0x20DCE8: instance creation of a trail class.
#include "ig/ig_twins.h"

extern "C" {
extern char lbl_1_data_1E2F8[], lbl_80219D14[], lbl_80218990[];
extern char lbl_1_data_200C8[], lbl_1_data_2EED0[];
void fn_1_20DCE8(void* obj, int flag);
}

#define W(off) *(void**)((char*)obj + off)

extern "C" void* fn_1_20DC28() {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (obj) {
        __ct__8igObjectFv(obj);
        W(0) = lbl_1_data_1E2F8;
        W(8) = 0;
        W(0) = lbl_80219D14;
        W(0xC) = 0;
        W(0x10) = 0;
        W(0) = lbl_80218990;
        W(0x1C) = 0;
        W(0) = lbl_1_data_200C8;
        W(0x20) = 0;
        W(0x24) = 0;
        W(0x2C) = 0;
        W(0x30) = 0;
        W(0) = lbl_1_data_2EED0;
    }
    void* result = *(void**)((char*)obj + lbl_802329D0->_390);
    fn_1_20DCE8(obj, 1);
    return result;
}
