// REL unit .text 0x80264..0x80310: a progress ratio clamped to [0, 0.999].

#include "rel/progress_state.h"

#define MIN_F(a, b) ((a) < (b) ? (a) : (b))

extern "C" {
extern const f32 lbl_1_rodata_14A30; // 0.0f
extern const f32 lbl_1_rodata_14A34; // 0.999f
f32 fn_1_855EC(void* p, s32 arg);
f32 fn_1_89594(void* p, s32 arg);

f32 fn_1_80264(Self* self, s32 kind, s32 arg) {
    f32 value;
    switch (kind) {
    case 0:
        value = fn_1_855EC(self->x10, arg);
        break;
    case 2:
        value = fn_1_89594(self->x1C, arg);
        break;
    default:
        value = lbl_1_rodata_14A30;
        break;
    }
    return MIN_F(value, lbl_1_rodata_14A34) > lbl_1_rodata_14A30 ? MIN_F(value, lbl_1_rodata_14A34)
                                                              : lbl_1_rodata_14A30;
}
}
