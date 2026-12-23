// REL unit .text 0x8913C..0x891A0 (fn_1_8913C): index of the first of five
// thresholds (+0x14 of each 24-byte row) above which value is not met; -1 if none.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char* fn_1_8931C(char* self, s32 kind, s32 sub);

extern "C" s32 fn_1_8913C(char* self, s32 kind, s32 sub, u32 value) {
    char* base = fn_1_8931C(self, kind, sub);
    for (s32 i = 0; i < 5; i++) {
        if (value < *(u32*)(base + 0x14 + i * 0x18)) return i;
    }
    return -1;
}
