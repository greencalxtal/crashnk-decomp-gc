// main_rel unit .text 0x8AC10-0x8AC40 (fn_1_8AC10, fn_1_8AC20, fn_1_8AC30)
typedef unsigned char u8;
typedef signed int s32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" s32 fn_1_8AC10(void* self, s32 idx) {
    return FLD(self, 0x3C + 4 * idx, s32);
}

extern "C" s32 fn_1_8AC20(void* self, s32 idx) {
    return FLD(self, 0x1C + 4 * idx, s32);
}

extern "C" s32 fn_1_8AC30(void* self) {
    return FLD(self, 0xCC, s32) - FLD(self, 0xC, s32);
}
