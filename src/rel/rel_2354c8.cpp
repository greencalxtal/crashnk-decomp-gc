// REL unit .text 0x2354C8..0x235808: fn_1_2354C8 computes the
// bit-trick float from arg2 and self+0x14/0x18, forwards it
// through slot 0x20, runs fn_1_235688 over the list entries and,
// when the byte at self+0x28 is set, accumulates the negated
// registry vector scaled by each entry's +0x1B0 float into the
// entry94 vectors; fn_1_235688 normalises an entry's direction.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_rodata_17AC0;
extern double lbl_1_rodata_17AC8;
extern float lbl_1_rodata_17AE0;
extern float lbl_1_rodata_17AE4;
extern void* lbl_1_bss_60E68;

extern "C" {
void fn_1_2354C8(void* self, void* unused, void* arg2);
void fn_1_235688(void* arg0);
void fn_1_8B9C8(void* arg0);
void fn_1_8B7D0(void* arg0);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void fn_1_2354C8(void* self_, void* unused, void* arg2_) {
    char* self = (char*)self_;
    char* arg2 = (char*)arg2_;
    (void)unused;
    s32 w14 = *(s32*)(self + 0x14);
    s32 w2 = *(s32*)(arg2 + 0);
    f32 f18 = *(f32*)(self + 0x18);
    u32 diffBits = (u32)(w2 - w14) ^ 0x80000000u;
    f32 arg2f = *(f32*)(arg2 + 4);
    u64 dbits = ((u64)*(u32*)(arg2 + 4) << 32) | diffBits;
    f64 dval = *(f64*)&dbits;
    f32 f31v = (f32)(dval - lbl_1_rodata_17AC8) + (arg2f - f18);
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(self + 0x30)) {
        fn_1_235688(*(void**)(*(char**)(self + 0x2C) + off));
        i++;
        off += 4;
    }
    ((void (**)(void*, f32))*(void**)self_)[0x20 / 4](self_, f31v);
    if (*(u8*)(self + 0x28) != 0) {
        char* global = (char*)lbl_1_bss_60E68;
        f32 negX = -*(f32*)(global + 0x30);
        f32 negY = -*(f32*)(global + 0x34);
        f32 negZ = -*(f32*)(global + 0x38);
        f32 gw = *(f32*)(global + 0x3C);
        (void)gw;
        s32 j = 0;
        s32 joff = 0;
        while (j < *(s32*)(self + 0x30)) {
            char* entry = *(char**)(*(char**)(self + 0x2C) + joff);
            char* e94 = *(char**)(entry + 0x94);
            f32 scale = *(f32*)(e94 + 0x1B0);
            *(f32*)(e94 + 0x80) = *(f32*)(e94 + 0x80) + negX * scale;
            *(f32*)(e94 + 0x84) = *(f32*)(e94 + 0x84) + negY * scale;
            *(f32*)(e94 + 0x88) = *(f32*)(e94 + 0x88) + negZ * scale;
            j++;
            joff += 4;
        }
    }
}

extern "C" void fn_1_235688(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_8B9C8(arg0_);
    char* e94 = *(char**)(arg0 + 0x94);
    *(f32*)(arg0 + 0x40) = *(f32*)(e94 + 0x60);
    *(f32*)(arg0 + 0x44) = *(f32*)(e94 + 0x64);
    *(f32*)(arg0 + 0x48) = *(f32*)(e94 + 0x68);
    *(f32*)(arg0 + 0x4C) = *(f32*)(e94 + 0x6C);
    *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x40);
    *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x44);
    *(f32*)(arg0 + 0x58) = *(f32*)(arg0 + 0x48);
    *(f32*)(arg0 + 0x5C) = *(f32*)(arg0 + 0x4C);
    f32 lenSq = *(f32*)(arg0 + 0x58) * *(f32*)(arg0 + 0x58) +
                (*(f32*)(arg0 + 0x50) * *(f32*)(arg0 + 0x50) +
                 *(f32*)(arg0 + 0x54) * *(f32*)(arg0 + 0x54));
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17AC0) {
        len = sqrtApprox(lenSq);
    }
    if (len != lbl_1_rodata_17AC0) {
        f32 inv = lbl_1_rodata_17AE0 / len;
        *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x50) * inv;
        *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x54) * inv;
        *(f32*)(arg0 + 0x58) = *(f32*)(arg0 + 0x58) * inv;
    } else {
        len = 0.0f;
    }
    *(f32*)(arg0 + 0x60) = len;
    if (len <= lbl_1_rodata_17AE4) {
        *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x10);
        *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x14);
        *(f32*)(arg0 + 0x58) = *(f32*)(arg0 + 0x18);
        *(f32*)(arg0 + 0x5C) = *(f32*)(arg0 + 0x1C);
    }
    fn_1_8B7D0(arg0_);
}
