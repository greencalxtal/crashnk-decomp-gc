// REL unit .text: fn_1_8931C, row base for (kind, sub): kind 0 -> +0x4c, 1 -> +0xc4, 2 -> +0x13c, else NULL; stride 0x168 per sub (same body as fn_1_892BC).
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char* fn_1_8931C(char* self, s32 kind, s32 sub) {
    if (kind == 1) return self + sub * 0x168 + 0xc4;
    if (kind == 0) return self + sub * 0x168 + 0x4c;
    if (kind == 2) return self + sub * 0x168 + 0x13c;
    return 0;
}
