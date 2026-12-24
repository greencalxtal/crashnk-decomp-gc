// REL unit .text 0xB7744..0xB77C4: constructor on top of fn_1_B6774.
#include "global.h"

extern char lbl_1_data_10FE8;
extern f32 lbl_1_rodata_15188;
extern "C" void fn_1_B6774(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9);

extern "C" char* fn_1_B7744(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9) {
    f32 vec[4]; // retail copies the never-written vec[3] into self+0xAC
    fn_1_B6774(self, a, b, v, r7, r8, r9);
    *(void**)(self + 4) = &lbl_1_data_10FE8;
    *(void**)(self + 0x30) = &lbl_1_data_10FE8 + 0x10;
    vec[0] = lbl_1_rodata_15188;
    vec[1] = lbl_1_rodata_15188;
    vec[2] = lbl_1_rodata_15188;
    *(f32*)(self + 0xA0) = vec[0];
    *(f32*)(self + 0xA4) = vec[1];
    *(f32*)(self + 0xA8) = vec[2];
    *(f32*)(self + 0xAC) = vec[3];
    return self;
}
