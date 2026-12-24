// REL unit .text 0xB7CD4..0xB7D4C: constructor on top of fn_1_B7744.
#include "global.h"

extern char lbl_1_data_11060;
extern f32 lbl_1_rodata_151A8;
extern f32 lbl_1_rodata_151AC;
extern "C" char* fn_1_B7744(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9);

extern "C" char* fn_1_B7CD4(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9) {
    fn_1_B7744(self, a, b, v, r7, r8, r9);
    *(void**)(self + 4) = &lbl_1_data_11060;
    *(void**)(self + 0x30) = &lbl_1_data_11060 + 0x10;
    *(s32*)(self + 0xB0) = -1;
    *(u8*)(self + 0xD8) = 1;
    *(f32*)(self + 0xDC) = lbl_1_rodata_151A8;
    *(f32*)(self + 0xE0) = lbl_1_rodata_151AC;
    *(u8*)(self + 0xE4) = 0;
    *(u8*)(self + 0xE5) = 0;
    return self;
}
