// main_rel unit .text 0x13BB68-0x13BBF4
//
// Base device constructor.

#include "vvfs.h"

extern "C" void* lbl_1_data_1AFA0[];
extern "C" char lbl_1_data_1AF90[];

extern "C" void* fn_1_13BB68(void* self, void* heap, void* name) {
    *(void**)self = heap;
    *(void**)STR(self, 4) = lbl_1_data_1AFA0;
    *(void**)STR(self, 8) = name;
    *(u8*)STR(self, 0x38E) = 0;
    I32(self, 0x390) = 0;
    strcpy(STR(self, 0x28C), lbl_1_data_1AF90);
    strcpy(STR(self, 0x30C), lbl_1_data_1AF90);
    strcpy(STR(self, 0x20C), lbl_1_data_1AF90);
    strcpy(STR(self, 0xC), lbl_1_data_1AF90);
    return self;
}
