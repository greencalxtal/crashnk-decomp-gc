// REL unit .text 0xB782C..0xB79AC: turns towards the target at 0xA0.
#include "global.h"
#include "fake_tgmath.h"

extern f32 lbl_1_rodata_15188;
extern f32 lbl_1_rodata_1518C;
extern f32 lbl_1_rodata_151A0;
extern "C" void fn_1_B6EC4(char* self, f32* dir);

extern "C" s32 fn_1_B782C(char* self) {
    f32 d[4];
    d[0] = *(f32*)(self + 0xA0) - *(f32*)(self + 0x10);
    d[1] = *(f32*)(self + 0xA4) - *(f32*)(self + 0x14);
    d[2] = *(f32*)(self + 0xA8) - *(f32*)(self + 0x18);
    d[3] = *(f32*)(self + 0xAC);
    f32 len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (lbl_1_rodata_15188 != len) {
        f32 inv = lbl_1_rodata_1518C / len;
        d[0] *= inv;
        d[1] *= inv;
        d[2] *= inv;
    } else {
        len = lbl_1_rodata_15188;
    }
    if (len > lbl_1_rodata_151A0) {
        fn_1_B6EC4(self, d);
    }
    return 1;
}
