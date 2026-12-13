// REL unit .text 0x213C98..0x213D9C: float/vector setters, each
// storing at its field and setting the matching flag bit at +0xC.
// fn_1_213CB0 clamps its argument to [-1, 1].

typedef unsigned int u32;
typedef float f32;

extern "C" void fn_1_213C98(void* o, f32 v) {
    *(f32*)((char*)o + 0x1C) = v;
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~4u) | 4u;
}

extern "C" void fn_1_213CB0(void* o, f32 v) {
    f32 clamped = v;
    if (v < -1.0f) clamped = -1.0f;
    if (clamped > 1.0f) clamped = 1.0f;
    *(f32*)((char*)o + 0x20) = clamped;
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~8u) | 8u;
}

extern "C" void fn_1_213D14(void* o, void* src) {
    f32* s = (f32*)src;
    *(f32*)((char*)o + 0x24) = s[0];
    *(f32*)((char*)o + 0x28) = s[1];
    *(f32*)((char*)o + 0x2C) = s[2];
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~0x10u) | 0x10u;
}

extern "C" void fn_1_213D40(void* o, void* src) {
    f32* s = (f32*)src;
    *(f32*)((char*)o + 0x30) = s[0];
    *(f32*)((char*)o + 0x34) = s[1];
    *(f32*)((char*)o + 0x38) = s[2];
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~0x20u) | 0x20u;
}

extern "C" void fn_1_213D6C(void* o, f32 v) {
    *(f32*)((char*)o + 0x3C) = v;
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~0x40u) | 0x40u;
}

extern "C" void fn_1_213D84(void* o, f32 v) {
    *(f32*)((char*)o + 0x40) = v;
    u32* flags = (u32*)((char*)o + 0xC);
    *flags = (*flags & ~0x80u) | 0x80u;
}
