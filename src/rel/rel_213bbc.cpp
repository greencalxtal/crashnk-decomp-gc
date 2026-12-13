// REL unit .text 0x213BBC..0x213C78: copy a 16-float transform block
// (fn_1_213BBC, negating the +0x20..+0x2C row) and set flag bit 0;
// fn_1_213C60 stores a word at +0x60 and sets flag bit 0x10.

typedef unsigned int u32;
typedef float f32;

extern "C" void fn_1_213BBC(void* dst, void* src) {
    f32* d = (f32*)dst;
    f32* s = (f32*)src;
    d[3] = s[0];
    d[4] = s[1];
    d[5] = s[2];
    d[6] = s[3];
    d[7] = -s[8];
    d[8] = -s[9];
    d[9] = -s[10];
    d[10] = -s[11];
    d[11] = s[4];
    d[12] = s[5];
    d[13] = s[6];
    d[14] = s[7];
    d[15] = s[12];
    d[16] = s[13];
    d[17] = s[14];
    d[18] = s[15];
    u32* flags = (u32*)((char*)dst + 8);
    *flags = (*flags & ~1u) | 1u;
}

extern "C" void fn_1_213C60(void* dst, u32 v) {
    *(u32*)((char*)dst + 0x60) = v;
    u32* flags = (u32*)((char*)dst + 8);
    *flags = (*flags & ~0x10u) | 0x10u;
}
