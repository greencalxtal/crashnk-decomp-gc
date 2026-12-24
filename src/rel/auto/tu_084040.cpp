// main_rel unit .text 0x84040-0x8410C (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

extern "C" s32 fn_1_840F4(void* self);

extern "C" s32 fn_1_84040(void* self, s32 bit) {
    s32 one = 1;
    FIELD(u32*, self, 0x4)[bit / 32] |= one << (bit % 32);
    return one;
}

extern "C" s32 fn_1_8407C(void* self, void** words, s32* size) {
    *words = FIELD(void*, self, 0x4);
    *size = fn_1_840F4(self);
    return 1;
}

extern "C" s32 fn_1_840B8(void* self, void** words, s32* size) {
    *words = FIELD(void*, self, 0x4);
    *size = fn_1_840F4(self);
    return 1;
}

// size of the word array in bytes
extern "C" s32 fn_1_840F4(void* self) {
    return (FIELD(s32, self, 0x8) / 32 + 1) * 4;
}
