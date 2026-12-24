// REL unit .text 0xB6F3C..0xB6F94: constructor on top of fn_1_B61C8.
#include "global.h"

extern char lbl_1_data_10FB8;
extern f32 lbl_1_rodata_15150;
extern "C" void fn_1_B61C8(char* self, void* a, s16 h);

extern "C" char* fn_1_B6F3C(char* self, void* a, s16 h) {
    fn_1_B61C8(self, a, h);
    *(void**)(self + 4) = &lbl_1_data_10FB8;
    *(f32*)(self + 0x30) = lbl_1_rodata_15150;
    *(f32*)(self + 0x34) = lbl_1_rodata_15150;
    *(f32*)(self + 0x38) = lbl_1_rodata_15150;
    *(u8*)(self + 0x50) = 0;
    return self;
}
