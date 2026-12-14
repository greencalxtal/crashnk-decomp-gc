// REL unit .text 0x28DEE0..0x28E16C region:
// fn_1_28DEE0 calls fn_1_28EB44(arg0,0x10,arg1,
// &lbl_1_bss_68C00,&lbl_1_rodata_1AF68,
// &lbl_1_bss_68C00,*(f32*)lbl_1_rodata_1AF68),
// stamps lbl_1_data_367A8, copies the vec4 at arg2
// to arg0+0x1E0, normalizes it in place (sqrt via
// __frsqrte Newton iterations, NaN for negative or
// NaN length-squared), stores the float arg at
// +0x1F0, zeroes +0x1D0, and calls slot 0x20 with
// (&lbl_1_rodata_1AF8C, *(f32*)lbl_1_rodata_1AF8C).
// fn_1_28E0E8 allocates 0x200 and constructs it with
// fn_1_28DEE0(made,arg1,arg0+0x1E0,*(arg0+0x1F0)),
// then copies +0x1D0/+0x58/+0x54 from arg0.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;

extern char lbl_1_data_367A8[];
extern float lbl_1_rodata_1AF68[];
extern float lbl_1_rodata_1AF8C[];
extern char lbl_1_bss_68C00[];

typedef void (*Slot20Fn)(void* self, void* arg, f32 value);

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" {
void* fn_1_28DEE0(void* arg0, void* arg1, void* arg2, f32 farg0);
void* fn_1_28E0E8(void* arg0, void* arg1);
void fn_1_28EB44(void* arg0, s32 size, void* arg1, void* a,
                 void* b, void* c, f32 value);
void* fn_1_236D64(s32 size, s32 align);
}

extern "C" void* fn_1_28DEE0(void* arg0_, void* arg1, void* arg2_,
                              f32 farg0) {
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    f32 len2;
    f32 len;
    fn_1_28EB44(arg0_, 0x10, arg1, lbl_1_bss_68C00,
                lbl_1_rodata_1AF68, lbl_1_bss_68C00,
                lbl_1_rodata_1AF68[0]);
    *(void**)arg0 = lbl_1_data_367A8;
    *(f32*)(arg0 + 0x1E0) = *(f32*)arg2;
    *(f32*)(arg0 + 0x1E4) = *(f32*)(arg2 + 4);
    *(f32*)(arg0 + 0x1E8) = *(f32*)(arg2 + 8);
    *(f32*)(arg0 + 0x1EC) = *(f32*)(arg2 + 0xC);
    len2 = (*(f32*)(arg0 + 0x1E8) * *(f32*)(arg0 + 0x1E8)) +
           ((*(f32*)(arg0 + 0x1E0) * *(f32*)(arg0 + 0x1E0)) +
            (*(f32*)(arg0 + 0x1E4) * *(f32*)(arg0 + 0x1E4)));
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (len2 < 0.0f || len2 != len2) {
        len = __float_nan;
    } else {
        len = len2;
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        *(f32*)(arg0 + 0x1E0) = *(f32*)(arg0 + 0x1E0) * inv;
        *(f32*)(arg0 + 0x1E4) = *(f32*)(arg0 + 0x1E4) * inv;
        *(f32*)(arg0 + 0x1E8) = *(f32*)(arg0 + 0x1E8) * inv;
    }
    *(f32*)(arg0 + 0x1F0) = farg0;
    *(s32*)(arg0 + 0x1D0) = 0;
    ((Slot20Fn*)(*(char**)arg0_))[8](arg0_, lbl_1_rodata_1AF8C,
                                     lbl_1_rodata_1AF8C[0]);
    return arg0_;
}

extern "C" void* fn_1_28E0E8(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    char* made = (char*)fn_1_236D64(0x200, 8);
    *(s32*)(made + 4) = 0x200;
    if (made != 0) {
        fn_1_28DEE0(made, arg1, arg0 + 0x1E0,
                    *(f32*)(arg0 + 0x1F0));
    }
    *(s32*)(made + 0x1D0) = *(s32*)(arg0 + 0x1D0);
    *(u8*)(made + 0x58) = *(u8*)(arg0 + 0x58);
    *(s32*)(made + 0x54) = *(s32*)(arg0 + 0x54);
    return made;
}
