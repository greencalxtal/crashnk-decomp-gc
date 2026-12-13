// REL unit .text 0x25BFC0..0x25C348: fn_1_25BFC0 ctor
// (fn_1_25C418 base, stamp lbl_1_data_35B44, arg1 at
// +0x1C, fn_1_25E050 subobject at +0x20, zeros +0x40,
// 0.0f at +0x44, flag byte at +0x48; builds two structs
// for fn_1_25DCB0 from arg3/arg4 fields and the
// lbl_1_bss_68C50 vec, then ceil(-1.0) counts at
// +0x40/+0x44 and fn_1_2A6C20-gated fn_1_231E50 append).
// fn_1_25C2CC deleting dtor (fn_1_25DA3C, fn_1_236D24
// on *(+0x10), fn_1_236F64 free when arg1 > 0).

typedef unsigned char u8;
typedef short s16;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_35B44[];
extern float lbl_1_rodata_1A028;
extern f32 lbl_1_bss_68C50[];

double floor(double);
double ceil(double);

extern "C" {
void* fn_1_25BFC0(void* arg0, void* arg1, void* arg2, void* arg3,
                  void* arg4, s32 arg5);
void* fn_1_25C2CC(void* arg0, s16 arg1);
void fn_1_25C418(void* self);
void fn_1_25E050(void* self, void* ignored);
void fn_1_25DCB0(void* self, void* params, s32 v0, f32 f1, f32 f2,
                 f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8,
                 f32 f9, f32 f10, f32 f11, f32 f12, f32 f13);
s32 fn_1_2A6C20(void* item, void* key);
void fn_1_231E50(void* self, void* end, int one, void* item);
void fn_1_25DA3C(void* self);
void fn_1_236D24(void* ptr);
void* fn_1_236F64(void* ptr, s32 size, s32 align);
}

extern "C" void* fn_1_25BFC0(void* arg0_, void* arg1_, void* arg2_,
                             void* arg3_, void* arg4_, s32 arg5) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    char* arg4 = (char*)arg4_;
    char scratch[16];
    fn_1_25C418(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35B44;
    *(void**)(arg0 + 0x1C) = arg1_;
    fn_1_25E050(arg0 + 0x20, scratch);
    *(s32*)(arg0 + 0x40) = 0;
    *(f32*)(arg0 + 0x44) = lbl_1_rodata_1A028;
    *(u8*)(arg0 + 0x48) = (u8)arg5;
    f32 fl = (f32)floor((f64)0.001f);
    f32 sub = *(f32*)(arg2 + 4) - (0.001f - fl);
    f64 temp = (f64)(*(s32*)(arg2 + 0) - (s32)fl) + (f64)sub;
    f32 varf;
    if (temp > 0.0) {
        varf = (f32)floor(temp);
    } else {
        varf = (f32)ceil(temp);
    }
    f32 frac = (f32)(temp - (f64)varf);
    s32 ivar = (s32)varf;
    char dc1[0x60];
    *(s32*)(dc1 + 0x00) = ivar;
    *(f32*)(dc1 + 0x04) = frac;
    *(f32*)(dc1 + 0x10) = *(f32*)(arg3 + 0x00);
    *(f32*)(dc1 + 0x14) = *(f32*)(arg3 + 0x04);
    *(f32*)(dc1 + 0x18) = *(f32*)(arg3 + 0x08);
    *(f32*)(dc1 + 0x1C) = *(f32*)(arg3 + 0x0C);
    *(f32*)(dc1 + 0x20) = *(f32*)(arg4 + 0x00);
    *(f32*)(dc1 + 0x30) = *(f32*)(arg4 + 0x10);
    *(f32*)(dc1 + 0x34) = *(f32*)(arg4 + 0x14);
    *(f32*)(dc1 + 0x38) = *(f32*)(arg4 + 0x18);
    *(f32*)(dc1 + 0x3C) = *(f32*)(arg4 + 0x1C);
    *(f32*)(dc1 + 0x40) = lbl_1_bss_68C50[0];
    *(f32*)(dc1 + 0x44) = lbl_1_bss_68C50[1];
    *(f32*)(dc1 + 0x48) = lbl_1_bss_68C50[2];
    *(f32*)(dc1 + 0x4C) = lbl_1_bss_68C50[3];
    *(f32*)(dc1 + 0x50) = lbl_1_bss_68C50[0];
    *(f32*)(dc1 + 0x54) = lbl_1_bss_68C50[1];
    *(f32*)(dc1 + 0x58) = lbl_1_bss_68C50[2];
    *(f32*)(dc1 + 0x5C) = lbl_1_bss_68C50[3];
    fn_1_25DCB0(arg0 + 0x20, dc1, ivar, *(f32*)(arg4 + 0x18),
                *(f32*)(arg4 + 0x14), *(f32*)(arg4 + 0x10),
                *(f32*)(arg4 + 0x00), *(f32*)(arg3 + 0x0C),
                *(f32*)(arg3 + 0x08), *(f32*)(arg3 + 0x04),
                *(f32*)(arg3 + 0x00), frac, lbl_1_bss_68C50[0],
                lbl_1_bss_68C50[1], lbl_1_bss_68C50[2],
                lbl_1_bss_68C50[3]);
    char dc2[0x60];
    *(s32*)(dc2 + 0x00) = *(s32*)(arg2 + 0x00);
    *(f32*)(dc2 + 0x04) = *(f32*)(arg2 + 0x04);
    *(f32*)(dc2 + 0x10) = *(f32*)(arg3 + 0x00);
    *(f32*)(dc2 + 0x14) = *(f32*)(arg3 + 0x04);
    *(f32*)(dc2 + 0x18) = *(f32*)(arg3 + 0x08);
    *(f32*)(dc2 + 0x1C) = *(f32*)(arg3 + 0x0C);
    *(f32*)(dc2 + 0x20) = *(f32*)(arg4 + 0x00);
    *(f32*)(dc2 + 0x30) = *(f32*)(arg4 + 0x10);
    *(f32*)(dc2 + 0x34) = *(f32*)(arg4 + 0x14);
    *(f32*)(dc2 + 0x38) = *(f32*)(arg4 + 0x18);
    *(f32*)(dc2 + 0x3C) = *(f32*)(arg4 + 0x1C);
    *(f32*)(dc2 + 0x40) = lbl_1_bss_68C50[0];
    *(f32*)(dc2 + 0x44) = lbl_1_bss_68C50[1];
    *(f32*)(dc2 + 0x48) = lbl_1_bss_68C50[2];
    *(f32*)(dc2 + 0x4C) = lbl_1_bss_68C50[3];
    *(f32*)(dc2 + 0x50) = lbl_1_bss_68C50[0];
    *(f32*)(dc2 + 0x54) = lbl_1_bss_68C50[1];
    *(f32*)(dc2 + 0x58) = lbl_1_bss_68C50[2];
    *(f32*)(dc2 + 0x5C) = lbl_1_bss_68C50[3];
    fn_1_25DCB0(arg0 + 0x20, dc2, *(s32*)(arg2 + 0x00),
                *(f32*)(arg4 + 0x18), *(f32*)(arg4 + 0x14),
                *(f32*)(arg4 + 0x10), *(f32*)(arg4 + 0x00),
                *(f32*)(arg3 + 0x0C), *(f32*)(arg3 + 0x08),
                *(f32*)(arg3 + 0x04), *(f32*)(arg3 + 0x00),
                *(f32*)(arg2 + 0x04), lbl_1_bss_68C50[0],
                lbl_1_bss_68C50[1], lbl_1_bss_68C50[2],
                lbl_1_bss_68C50[3]);
    f32 c = (f32)ceil(-1.0);
    *(s32*)(arg0 + 0x40) = (s32)c;
    *(f32*)(arg0 + 0x44) = -1.0f - c;
    if (fn_1_2A6C20(arg1_, arg0_) == 0) {
        void* pair[2];
        pair[0] = arg0_;
        pair[1] = 0;
        fn_1_231E50(arg1 + 8,
                    *(char**)(arg1 + 0x10) + *(s32*)(arg1 + 0x0C) * 8, 1,
                    pair);
    }
    return arg0_;
}

extern "C" void* fn_1_25C2CC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        if (arg0 != 0) {
            fn_1_25DA3C(arg0_);
            if (arg0 + 4 != 0) {
                if (arg0 + 4 != 0) {
                    if (*(void**)(arg0 + 0x10) != 0) {
                        fn_1_236D24(*(void**)(arg0 + 0x10));
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, 0x1C, 0xE);
        }
    }
    return arg0_;
}
