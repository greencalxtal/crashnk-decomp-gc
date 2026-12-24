// main_rel unit .text 0x8ABD4-0x8AC04 (fn_1_8ABD4, fn_1_8ABE0)
typedef unsigned char u8;
typedef signed int s32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" u8 fn_1_8ABD4(void* self, s32 idx) {
    return FLD(self, 0xA8 + idx, u8);
}

extern "C" void fn_1_8ABE0(void* self) {
    for (s32 i = 0; i < 26; i++) {
        FLD(self, 0xA8 + i, u8) = 0;
    }
}
