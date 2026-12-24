// REL unit .text 0xA17E4-0xA1814: fn_1_A17E4 (store a flag byte) and
// fn_1_A17F8 (read it). Index >= 4 is ignored / reads as 1.

typedef unsigned char u8;
typedef signed int s32;

extern "C" void fn_1_A17E4(void* self, s32 idx, u8 val) {
    if (idx >= 4) {
        return;
    }
    ((u8*)self + idx)[0x1c] = val;
}

extern "C" s32 fn_1_A17F8(void* self, s32 idx) {
    if (idx < 4) {
        return ((u8*)self + idx)[0x1c];
    }
    return 1;
}
