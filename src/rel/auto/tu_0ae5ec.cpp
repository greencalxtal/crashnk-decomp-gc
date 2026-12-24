// main_rel unit .text 0xAE5EC-0xAE790
// Small table lookups (fn_1_AE5EC, fn_1_AE730, fn_1_AE760) and fn_1_AE61C,
// which writes a float triple picked by a kind code.
#include "global.h"

extern void* lbl_1_data_10B94[];
extern void* lbl_1_data_10C6C[];
extern void* lbl_1_data_10DA0[];
extern u8 lbl_1_data_10DE8[];
extern f32 lbl_1_rodata_15048;
extern f32 lbl_1_rodata_1504C;
extern f32 lbl_1_rodata_15050;
extern f32 lbl_1_rodata_15054;
extern f32 lbl_1_rodata_15058;
extern f32 lbl_1_rodata_1505C;
extern f32 lbl_1_rodata_15060;
extern f32 lbl_1_rodata_15064;
extern f32 lbl_1_rodata_15068;
extern f32 lbl_1_rodata_1506C;

// Entry idx of the 0x1D-entry table, or the shared fallback when out of range.
extern "C" char* fn_1_AE5EC(s32 idx) {
    if (idx < 0 || idx >= 0x1D) {
        return (char*)lbl_1_data_10DE8;
    }
    return (char*)lbl_1_data_10B94[idx];
}

extern "C" void fn_1_AE61C(f32* out, s32 kind) {
    f32 x, y, z;

    if (kind == 0x10) {
        x = lbl_1_rodata_1505C;
        y = lbl_1_rodata_15060;
        z = lbl_1_rodata_15050;
    } else if (kind < 0x10) {
        if (kind == 0xE) {
            x = lbl_1_rodata_15048;
            y = lbl_1_rodata_1504C;
            z = lbl_1_rodata_15050;
        } else if (kind > 0xE) {
            x = lbl_1_rodata_15054;
            y = lbl_1_rodata_15058;
            z = lbl_1_rodata_15050;
        } else {
            x = lbl_1_rodata_15050;
            y = lbl_1_rodata_15050;
            z = lbl_1_rodata_15050;
        }
    } else if (kind == 0x12) {
        x = lbl_1_rodata_1506C;
        y = lbl_1_rodata_15050;
        z = lbl_1_rodata_15050;
    } else if (kind < 0x12) {
        x = lbl_1_rodata_15064;
        y = lbl_1_rodata_15068;
        z = lbl_1_rodata_15050;
    } else {
        x = lbl_1_rodata_15050;
        y = lbl_1_rodata_15050;
        z = lbl_1_rodata_15050;
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

extern "C" void* fn_1_AE730(s32 idx) {
    if (idx < 0 || idx >= 8) {
        return (void*)lbl_1_data_10DE8;
    }
    return lbl_1_data_10C6C[idx];
}

extern "C" void* fn_1_AE760(s32 idx) {
    if (idx < 0 || idx >= 0x12) {
        return (void*)lbl_1_data_10DE8;
    }
    return lbl_1_data_10DA0[idx];
}
