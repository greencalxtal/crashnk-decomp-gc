#include "dolphin/types.h"

// Havok vector-state reset (main_rel .text 0x2B5194-0x2B51C0): five words from
// lbl_1_rodata_1C3C8 (1.0f), then the sixth from lbl_1_rodata_1C3CC (0.5f).
extern "C" f32 lbl_1_rodata_1C3C8;
extern "C" f32 lbl_1_rodata_1C3CC;

extern "C" void fn_1_2B5194(f32* self) {
    f32 half = lbl_1_rodata_1C3CC;
    f32 one = lbl_1_rodata_1C3C8;
    self[0] = one;
    self[1] = one;
    self[2] = one;
    self[3] = one;
    self[4] = one;
    self[5] = half;
}
