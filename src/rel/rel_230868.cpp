// REL unit .text 0x230868..0x230B7C: fn_1_230868 initialises an
// object (byte flag at +4, vectors at +0x10/+0x30/+0x40 normalised
// in place, list fields at +0x68..+0x74 created through
// fn_1_2322C0), fn_1_230A30 drains the +0x68 list through
// fn_1_230F80, frees it, tears down the +0x74 sub-object and the
// lbl_60E6C singleton, and fn_1_230B40 creates that singleton.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_rodata_17A50;
extern float lbl_1_rodata_17A54;
extern float lbl_1_rodata_17A68;
extern float lbl_1_rodata_17A6C;
extern float lbl_1_rodata_17A70;
extern void* lbl_1_bss_60E6C;
extern void* lbl_1_bss_60EF8;
extern void* lbl_1_bss_60EFC;

extern "C" {
void* fn_1_2322C0();
void* fn_1_232304(void* obj);
void fn_1_2361F0();
void fn_1_236124();
void* fn_1_235F58();
void fn_1_230F80(void* arg0, void* first);
void fn_1_236F64(void* p, u32 size, int four);
void fn_80006E00(void* p);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void* fn_1_230868(void* arg0_, s32 arg1, f32 farg0) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0) = arg1;
    *(void**)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0x6C) = 0;
    *(u32*)(arg0 + 0x70) = 0x80000000;
    *(u8*)(arg0 + 4) = 1;
    *(s32*)(arg0 + 8) = 1;
    *(s32*)(arg0 + 0xC) = 0;
    *(f32*)(arg0 + 0x10) = lbl_1_rodata_17A50;
    *(f32*)(arg0 + 0x14) = lbl_1_rodata_17A50;
    *(f32*)(arg0 + 0x18) = lbl_1_rodata_17A54;
    *(f32*)(arg0 + 0x1C) = farg0;
    *(s32*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x2C) = 0;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg0 + 0x10);
    *(f32*)(arg0 + 0x34) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x38) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x3C) = *(f32*)(arg0 + 0x1C);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg0 + 0x30);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg0 + 0x34);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x38);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x3C);
    f32 lenSq = *(f32*)(arg0 + 0x40) * *(f32*)(arg0 + 0x40) +
                *(f32*)(arg0 + 0x44) * *(f32*)(arg0 + 0x44) +
                *(f32*)(arg0 + 0x48) * *(f32*)(arg0 + 0x48);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17A50) {
        len = sqrtApprox(lenSq);
    }
    if (len != lbl_1_rodata_17A50) {
        f32 inv = lbl_1_rodata_17A68 / len;
        *(f32*)(arg0 + 0x40) = *(f32*)(arg0 + 0x40) * inv;
        *(f32*)(arg0 + 0x44) = *(f32*)(arg0 + 0x44) * inv;
        *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x48) * inv;
    }
    *(f32*)(arg0 + 0x50) = lbl_1_rodata_17A50;
    *(f32*)(arg0 + 0x54) = lbl_1_rodata_17A50;
    *(void**)(arg0 + 0x64) = 0;
    *(f32*)(arg0 + 0x58) = lbl_1_rodata_17A6C;
    *(f32*)(arg0 + 0x5C) = lbl_1_rodata_17A70;
    *(s32*)(arg0 + 0x60) = 2;
    *(void**)(arg0 + 0x74) = fn_1_2322C0();
    return arg0_;
}

extern "C" void* fn_1_230A30(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        while (*(s32*)(arg0 + 0x6C) != 0) {
            fn_1_230F80(arg0_, *(void**)*(char**)(arg0 + 0x68));
        }
        u32 cap = *(u32*)(arg0 + 0x70);
        if ((cap & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0x68), cap * 0x10, 4);
        }
        *(void**)(arg0 + 0x68) = 0;
        *(s32*)(arg0 + 0x6C) = 0;
        *(u32*)(arg0 + 0x70) = 0x80000000;
        fn_1_232304(*(void**)(arg0 + 0x74));
        *(void**)(arg0 + 0x74) = 0;
        fn_1_2361F0();
        lbl_1_bss_60EF8 = 0;
        lbl_1_bss_60EFC = 0;
        void* obj = lbl_1_bss_60E6C;
        ((void (**)(void*))*(void**)obj)[0x14 / 4](obj);
        lbl_1_bss_60E6C = 0;
        if (arg0 + 0x68 != 0) {
            u32 cap2 = *(u32*)(arg0 + 0x70);
            if ((cap2 & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 0x68), cap2 * 0x10, 4);
            }
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" void fn_1_230B40() {
    void* obj = fn_1_235F58();
    lbl_1_bss_60E6C = obj;
    lbl_1_bss_60EF8 = obj;
    lbl_1_bss_60EFC = obj;
    fn_1_236124();
}
