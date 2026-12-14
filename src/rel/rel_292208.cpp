// REL unit .text 0x292208..0x293350 (carved from auto/tu_292208):
// fn_1_292208/fn_1_2925C8 integrate the +0x30 position and +0x40/+0x50
// quaternion by farg0 (fn_1_5B004 product, frsqrte normalisation,
// fn_1_290890 refresh; unset f31 stored at +0x5C in retail becomes
// 0.0f, as in rel_c3564); fn_1_292918 snapshots +0x30..0x7C to
// +0x150..0x19C; fn_1_2929A4 updates the +0x220/+0x230 bounding
// volumes from the +0x290 array (slot-0x28 fits) and tolerance tests
// against arg4, returning the inside flag; fn_1_292EF8 resets the
// volume bounds to lbl_1_bss_66D3C when both flags are set (unset f0
// lanes become 0.0f) and calls fn_1_287C34(arg0, arg1, arg2);
// fn_1_292F50 builds the 0x10/0x30 element arrays with
// fn_1_236CD0+fn_800071D4(block, ctor, 0, size, count), fills them
// via slot 0x30, averages with fn_1_290A30, accumulates the
// covariance struct through fn_1_2F10CC/fn_1_2F1188, calls
// fn_1_28FF3C and frees both blocks at -0x10.  EQUIVALENT, not
// matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern float __float_nan;
extern f32 lbl_1_bss_66D3C;
extern f32 lbl_1_rodata_1B060;
extern f32 lbl_1_rodata_1B070;
extern f32 lbl_1_rodata_1B090;

typedef void (*SlotFn_fn_1_2929A4_1)(void*, void*, void*);
typedef void (*SlotFn_fn_1_292F50_1)(void*, void*, void*, void*);

extern "C" {
void fn_1_292208(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void fn_1_2925C8(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6);
void fn_1_292918(void *arg0);
s32 fn_1_2929A4(void *arg0, void*arg1, u8 arg2, u8 arg3, void*arg4, f32 arg_spC4, f32 arg_spC8, f32 arg_spD0, f32 arg_spD4, f32 arg_spD8);
void fn_1_292EF8(void *arg0, u8 arg1, u8 arg2);
void fn_1_292F50(void *arg0);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void* p);
void fn_1_2493F0(void);
void fn_1_287C34(void* arg0, s32 arg1, s32 arg2);
s32 fn_1_28FF3C(void *, f32 *);
void fn_1_290890(void* self);
s32 fn_1_290A30(void *, f32 *, f32, f32, f32, f32);
void fn_1_290C98(void* obj, f32 val);
s32 fn_1_293350();
void fn_1_293394(void* self);
s32 fn_1_2F10CC(f32 *);
s32 fn_1_2F1188(f32 *);
s32 fn_1_2F190C(void *, void *);
void fn_1_2F1E90(void* a, f32* b);
void fn_1_5B004(void* a, void* b);
void* fn_800071D4(void* base, void* ctor, void* dtor, s32 size, s32 count);

void fn_1_292208(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 _spbuf32[40];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f4;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    s32 temp_r3;
    s32 var_r0;

    temp_f3 = farg0 * *(f32*)((char*)(arg0)  + 0x64);
    temp_f2 = farg0 * *(f32*)((char*)(arg0)  + 0x68);
    *(f32*)((char*)(arg0)  + 0x30) = (f32) (*(f32*)((char*)(arg0)  + 0x30) + (farg0 * *(f32*)((char*)(arg0)  + 0x60)));
    *(f32*)((char*)(arg0)  + 0x34) = (f32) (*(f32*)((char*)(arg0)  + 0x34) + temp_f3);
    temp_f1 = *(f32*)((char*)(arg0)  + 0x38) + temp_f2;
    *(f32*)((char*)(arg0)  + 0x38) = temp_f1;
    *( f32 *)((char*)_spbuf32 + 64) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 80) = *(f32*)((char*)(arg0)  + 0x70);
    *( f32 *)((char*)_spbuf32 + 84) = *(f32*)((char*)(arg0)  + 0x74);
    *( f32 *)((char*)_spbuf32 + 88) = *(f32*)((char*)(arg0)  + 0x78);
    *( f32 *)((char*)_spbuf32 + 92) = *(f32*)((char*)(arg0)  + 0x7c);
    fn_1_5B004(&*( f32 *)((char*)_spbuf32 + 64), (void *)((char*)arg0 + 0x40));
    temp_f8 = *(f32*)((char*)(arg0)  + 0x50);
    temp_f7 = *(f32*)((char*)(arg0)  + 0x54);
    temp_f6 = *(f32*)((char*)(arg0)  + 0x58);
    temp_f5 = *(f32*)((char*)(arg0)  + 0x5c);
    *( f32 *)((char*)_spbuf32 + 48) = temp_f8;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 56) = temp_f6;
    *(f32*)((char*)(arg0)  + 0x50) = (f32) (temp_f8 + (farg0 * (0.5f * *( f32 *)((char*)_spbuf32 + 80))));
    *(f32*)((char*)(arg0)  + 0x54) = (f32) (temp_f7 + (farg0 * (0.5f * *( f32 *)((char*)_spbuf32 + 84))));
    *(f32*)((char*)(arg0)  + 0x58) = (f32) (temp_f6 + (farg0 * (0.5f * *( f32 *)((char*)_spbuf32 + 88))));
    *(f32*)((char*)(arg0)  + 0x5c) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 60) = temp_f5;
    *(f32*)((char*)(arg0)  + 0x40) = (f32) ((farg0 * (0.5f * *( f32 *)((char*)_spbuf32 + 64))) + *(f32*)((char*)(arg0)  + 0x40));
    temp_f2_2 = *(f32*)((char*)(arg0)  + 0x50);
    temp_f1_2 = *(f32*)((char*)(arg0)  + 0x54);
    temp_f3_2 = *(f32*)((char*)(arg0)  + 0x58);
    temp_f4 = *(f32*)((char*)(arg0)  + 0x40);
    var_f4 = (temp_f4 * temp_f4) + ((temp_f3_2 * temp_f3_2) + ((temp_f2_2 * temp_f2_2) + (temp_f1_2 * temp_f1_2)));
    if (var_f4 > 0.0f) {
        temp_f1_3 = __frsqrte(var_f4);
        temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
        temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0);
        var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_5 * -(((f64) var_f4 * (temp_f1_5 * temp_f1_5)) - 3.0)));
    } else if (var_f4 < 0.0f) {
        var_f4 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 0) = var_f4;
        temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
        switch (temp_r3) {                          /* irregular */
        case 0x7F800000:
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:
            if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f4 = __float_nan;
        }
    }
    *(f32*)((char*)(arg0)  + 0x40) = (f32) (*(f32*)((char*)(arg0)  + 0x40) / var_f4);
    temp_f2_3 = 1.0f / var_f4;
    *(f32*)((char*)(arg0)  + 0x50) = (f32) (*(f32*)((char*)(arg0)  + 0x50) * temp_f2_3);
    *(f32*)((char*)(arg0)  + 0x54) = (f32) (*(f32*)((char*)(arg0)  + 0x54) * temp_f2_3);
    *(f32*)((char*)(arg0)  + 0x58) = (f32) (*(f32*)((char*)(arg0)  + 0x58) * temp_f2_3);
    temp_f3_3 = farg0 * *(f32*)((char*)(arg0)  + 0x80);
    temp_f4_2 = *(f32*)((char*)(arg0)  + 0xa4);
    temp_f5_2 = farg0 * *(f32*)((char*)(arg0)  + 0x84);
    temp_f6_2 = farg0 * *(f32*)((char*)(arg0)  + 0x88);
    *( f32 *)((char*)_spbuf32 + 32) = temp_f3_3;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f5_2;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f6_2;
    *(f32*)((char*)(arg0)  + 0x60) = (f32) (*(f32*)((char*)(arg0)  + 0x60) + (temp_f4_2 * temp_f3_3));
    *(f32*)((char*)(arg0)  + 0x64) = (f32) (*(f32*)((char*)(arg0)  + 0x64) + (temp_f4_2 * temp_f5_2));
    *(f32*)((char*)(arg0)  + 0x68) = (f32) (*(f32*)((char*)(arg0)  + 0x68) + (temp_f4_2 * temp_f6_2));
    temp_f4_3 = *(f32*)((char*)(arg0)  + 0x94);
    temp_f7_2 = *(f32*)((char*)(arg0)  + 0x90);
    temp_f8_2 = *(f32*)((char*)(arg0)  + 0x98);
    temp_f3_4 = (*(f32*)((char*)(arg0)  + 0x140) * temp_f8_2) + ((*(f32*)((char*)(arg0)  + 0x120) * temp_f7_2) + (*(f32*)((char*)(arg0)  + 0x130) * temp_f4_3));
    temp_f5_3 = (*(f32*)((char*)(arg0)  + 0x144) * temp_f8_2) + ((*(f32*)((char*)(arg0)  + 0x124) * temp_f7_2) + (*(f32*)((char*)(arg0)  + 0x134) * temp_f4_3));
    temp_f2_4 = *(f32*)((char*)(arg0)  + 0x70);
    temp_f4_4 = (*(f32*)((char*)(arg0)  + 0x148) * temp_f8_2) + ((*(f32*)((char*)(arg0)  + 0x128) * temp_f7_2) + (*(f32*)((char*)(arg0)  + 0x138) * temp_f4_3));
    temp_f6_3 = farg0 * temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f3_4;
    temp_f3_5 = farg0 * temp_f4_4;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f5_3;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f4_4;
    *(f32*)((char*)(arg0)  + 0x70) = (f32) (temp_f2_4 + (farg0 * temp_f3_4));
    *(f32*)((char*)(arg0)  + 0x74) = (f32) (*(f32*)((char*)(arg0)  + 0x74) + temp_f6_3);
    temp_f1_6 = *(f32*)((char*)(arg0)  + 0x78) + temp_f3_5;
    *(f32*)((char*)(arg0)  + 0x78) = temp_f1_6;
    *(f32*)((char*)(arg0)  + 0x88) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x84) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x80) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x98) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x94) = 0.0f;
    *(f32*)((char*)(arg0)  + 0x90) = 0.0f;
    fn_1_290890(arg0);
}
void fn_1_2925C8(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 _spbuf32[32];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f4;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    s32 temp_r3;
    s32 var_r0;
    u8 temp_r0;

    temp_r0 = *(u8*)((char*)(arg0)  + 0x18);
    if (((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) && (farg0 != *(f32*)((char*)(arg0)  + 0x14))) {
        if (farg0 == 0.0f) {
            *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg0)  + 0x150);
            *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg0)  + 0x154);
            *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg0)  + 0x158);
            *(f32*)((char*)(arg0)  + 0x3c) = (f32) *(f32*)((char*)(arg0)  + 0x15c);
            *(f32*)((char*)(arg0)  + 0x40) = (f32) *(f32*)((char*)(arg0)  + 0x160);
            *(f32*)((char*)(arg0)  + 0x50) = (f32) *(f32*)((char*)(arg0)  + 0x170);
            *(f32*)((char*)(arg0)  + 0x54) = (f32) *(f32*)((char*)(arg0)  + 0x174);
            *(f32*)((char*)(arg0)  + 0x58) = (f32) *(f32*)((char*)(arg0)  + 0x178);
            *(f32*)((char*)(arg0)  + 0x5c) = (f32) *(f32*)((char*)(arg0)  + 0x17c);
        } else {
            temp_f30 = farg0 * *(f32*)((char*)(arg0)  + 0x1a0);
            temp_f5 = *(f32*)((char*)(arg0)  + 0x154);
            temp_f4 = temp_f30 * *(f32*)((char*)(arg0)  + 0x184);
            temp_f3 = *(f32*)((char*)(arg0)  + 0x158);
            temp_f1 = temp_f5 + temp_f4;
            temp_f2 = temp_f3 + (temp_f30 * *(f32*)((char*)(arg0)  + 0x188));
            *(f32*)((char*)(arg0)  + 0x30) = (f32) (*(f32*)((char*)(arg0)  + 0x150) + (temp_f30 * *(f32*)((char*)(arg0)  + 0x180)));
            *(f32*)((char*)(arg0)  + 0x34) = temp_f1;
            *(f32*)((char*)(arg0)  + 0x38) = temp_f2;
            *(f32*)((char*)(arg0)  + 0x3c) = farg6;
            *( f32 *)((char*)_spbuf32 + 32) = 0.0f;
            *( f32 *)((char*)_spbuf32 + 48) = *(f32*)((char*)(arg0)  + 0x190);
            *( f32 *)((char*)_spbuf32 + 52) = *(f32*)((char*)(arg0)  + 0x194);
            *( f32 *)((char*)_spbuf32 + 56) = *(f32*)((char*)(arg0)  + 0x198);
            *( f32 *)((char*)_spbuf32 + 60) = *(f32*)((char*)(arg0)  + 0x19c);
            fn_1_5B004(&*( f32 *)((char*)_spbuf32 + 32), (void *)((char*)arg0 + 0x160));
            temp_f8 = *(f32*)((char*)(arg0)  + 0x170);
            temp_f7 = *(f32*)((char*)(arg0)  + 0x174);
            temp_f6 = *(f32*)((char*)(arg0)  + 0x178);
            *( f32 *)((char*)_spbuf32 + 16) = temp_f8;
            *( f32 *)((char*)_spbuf32 + 20) = temp_f7;
            *( f32 *)((char*)_spbuf32 + 24) = temp_f6;
            *(f32*)((char*)(arg0)  + 0x50) = (f32) (temp_f8 + (temp_f30 * (0.5f * *( f32 *)((char*)_spbuf32 + 48))));
            *(f32*)((char*)(arg0)  + 0x54) = (f32) (temp_f7 + (temp_f30 * (0.5f * *( f32 *)((char*)_spbuf32 + 52))));
            *(f32*)((char*)(arg0)  + 0x58) = (f32) (temp_f6 + (temp_f30 * (0.5f * *( f32 *)((char*)_spbuf32 + 56))));
            *(f32*)((char*)(arg0)  + 0x5c) = 0.0f;
            *( f32 *)((char*)_spbuf32 + 28) = *(f32*)((char*)(arg0)  + 0x17c);
            *(f32*)((char*)(arg0)  + 0x40) = (f32) ((temp_f30 * (0.5f * *( f32 *)((char*)_spbuf32 + 32))) + *(f32*)((char*)(arg0)  + 0x160));
            temp_f2_2 = *(f32*)((char*)(arg0)  + 0x50);
            temp_f1_2 = *(f32*)((char*)(arg0)  + 0x54);
            temp_f3_2 = *(f32*)((char*)(arg0)  + 0x58);
            temp_f4_2 = *(f32*)((char*)(arg0)  + 0x40);
            var_f4 = (temp_f4_2 * temp_f4_2) + ((temp_f3_2 * temp_f3_2) + ((temp_f2_2 * temp_f2_2) + (temp_f1_2 * temp_f1_2)));
            if (var_f4 > 0.0f) {
                temp_f1_3 = __frsqrte(var_f4);
                temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
                temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0);
                var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_5 * -(((f64) var_f4 * (temp_f1_5 * temp_f1_5)) - 3.0)));
            } else if (var_f4 < 0.0f) {
                var_f4 = __float_nan;
            } else {
                *( f32 *)((char*)_spbuf32 + 0) = var_f4;
                temp_r3 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
                switch (temp_r3) {                  /* irregular */
                case 0x7F800000:
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 2;
                    }
                    break;
                case 0x0:
                    if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                        var_r0 = 5;
                    } else {
                        var_r0 = 3;
                    }
                    break;
                default:
                    var_r0 = 4;
                    break;
                }
                if (var_r0 == 1) {
                    var_f4 = __float_nan;
                }
            }
            *(f32*)((char*)(arg0)  + 0x40) = (f32) (*(f32*)((char*)(arg0)  + 0x40) / var_f4);
            temp_f1_6 = 1.0f / var_f4;
            *(f32*)((char*)(arg0)  + 0x50) = (f32) (*(f32*)((char*)(arg0)  + 0x50) * temp_f1_6);
            *(f32*)((char*)(arg0)  + 0x54) = (f32) (*(f32*)((char*)(arg0)  + 0x54) * temp_f1_6);
            *(f32*)((char*)(arg0)  + 0x58) = (f32) (*(f32*)((char*)(arg0)  + 0x58) * temp_f1_6);
        }
        fn_1_290890(arg0);
        fn_1_293394(arg0);
        *(f32*)((char*)(arg0)  + 0x14) = farg0;
    }
}
void fn_1_292918(void *arg0) {
    *(f32*)((char*)(arg0)  + 0x150) = (f32) *(f32*)((char*)(arg0)  + 0x30);
    *(f32*)((char*)(arg0)  + 0x154) = (f32) *(f32*)((char*)(arg0)  + 0x34);
    *(f32*)((char*)(arg0)  + 0x158) = (f32) *(f32*)((char*)(arg0)  + 0x38);
    *(f32*)((char*)(arg0)  + 0x15c) = (f32) *(f32*)((char*)(arg0)  + 0x3c);
    *(f32*)((char*)(arg0)  + 0x160) = (f32) *(f32*)((char*)(arg0)  + 0x40);
    *(f32*)((char*)(arg0)  + 0x170) = (f32) *(f32*)((char*)(arg0)  + 0x50);
    *(f32*)((char*)(arg0)  + 0x174) = (f32) *(f32*)((char*)(arg0)  + 0x54);
    *(f32*)((char*)(arg0)  + 0x178) = (f32) *(f32*)((char*)(arg0)  + 0x58);
    *(f32*)((char*)(arg0)  + 0x17c) = (f32) *(f32*)((char*)(arg0)  + 0x5c);
    *(f32*)((char*)(arg0)  + 0x180) = (f32) *(f32*)((char*)(arg0)  + 0x60);
    *(f32*)((char*)(arg0)  + 0x184) = (f32) *(f32*)((char*)(arg0)  + 0x64);
    *(f32*)((char*)(arg0)  + 0x188) = (f32) *(f32*)((char*)(arg0)  + 0x68);
    *(f32*)((char*)(arg0)  + 0x18c) = (f32) *(f32*)((char*)(arg0)  + 0x6c);
    *(f32*)((char*)(arg0)  + 0x190) = (f32) *(f32*)((char*)(arg0)  + 0x70);
    *(f32*)((char*)(arg0)  + 0x194) = (f32) *(f32*)((char*)(arg0)  + 0x74);
    *(f32*)((char*)(arg0)  + 0x198) = (f32) *(f32*)((char*)(arg0)  + 0x78);
    *(f32*)((char*)(arg0)  + 0x19c) = (f32) *(f32*)((char*)(arg0)  + 0x7c);
}
s32 fn_1_2929A4(void *arg0, void*arg1, u8 arg2, u8 arg3, void*arg4, f32 arg_spC4, f32 arg_spC8, f32 arg_spD0, f32 arg_spD4, f32 arg_spD8) {
    f32 _spbuf32[61];
    void* var_r7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    s32 var_r28;
    s32 var_r29;
    s32 var_r31;
    void **temp_r4;

    var_r7 = arg4;
    var_r31 = 0;
    if (((s32) *(u32*)((char*)(arg0)  + 0x1c) <= 0) || (var_r7 != NULL)) {
        if (var_r7 != NULL) {

        } else {
            var_r7 = &lbl_1_rodata_1B090;
        }
        temp_f0 = *(f32*)((char*)(arg0)  + 0x280);
        if (temp_f0 == -1.0f) {
            var_r28 = 0;
            var_f28 = lbl_1_bss_66D3C;
            var_r29 = 0;
            var_f29 = -var_f28;
            var_f24 = var_f28;
            var_f25 = var_f28;
            var_f26 = var_f29;
            var_f27 = var_f29;
loop_20:
            if (var_r28 < (s32) *(u32*)((char*)(arg0)  + 0x28c)) {
                temp_r4 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x290))) + (var_r29));
                (((SlotFn_fn_1_2929A4_1*)(*(void**)((char*)(*temp_r4) + 0)))[10])(*temp_r4, &*( f32 *)((char*)_spbuf32 + 176), temp_r4);
                if (*( f32 *)((char*)_spbuf32 + 176) < var_f28) {
                    var_f28 = *( f32 *)((char*)_spbuf32 + 176);
                }
                if (arg_spC4 < var_f24) {
                    var_f24 = arg_spC4;
                }
                if (arg_spC8 < var_f25) {
                    var_f25 = arg_spC8;
                }
                if (arg_spD0 > var_f29) {
                    var_f29 = arg_spD0;
                }
                if (arg_spD4 > var_f26) {
                    var_f26 = arg_spD4;
                }
                if (arg_spD8 > var_f27) {
                    var_f27 = arg_spD8;
                }
                var_r28 += 1;
                var_r29 += 4;
                goto loop_20;
            }
            temp_f0_2 = var_f29 + var_f28;
            temp_f4 = var_f26 + var_f24;
            temp_f3 = var_f27 + var_f25;
            *( f32 *)((char*)_spbuf32 + 96) = temp_f0_2;
            temp_f0_3 = 0.5f * temp_f0_2;
            temp_f2 = 0.5f * temp_f4;
            *( f32 *)((char*)_spbuf32 + 100) = temp_f4;
            temp_f6 = 0.5f * temp_f3;
            temp_f5 = temp_f0_3 - var_f28;
            temp_f4_2 = temp_f2 - var_f24;
            *( f32 *)((char*)_spbuf32 + 104) = temp_f3;
            temp_f3_2 = temp_f6 - var_f25;
            *( f32 *)((char*)_spbuf32 + 144) = temp_f0_3;
            *( f32 *)((char*)_spbuf32 + 148) = temp_f2;
            *( f32 *)((char*)_spbuf32 + 152) = temp_f6;
            *( f32 *)((char*)_spbuf32 + 160) = temp_f5;
            *( f32 *)((char*)_spbuf32 + 164) = temp_f4_2;
            *(f32*)((char*)(arg0)  + 0x280) = (f32) ((temp_f3_2 * temp_f3_2) + ((temp_f5 * temp_f5) + (temp_f4_2 * temp_f4_2)));
            *( f32 *)((char*)_spbuf32 + 168) = temp_f3_2;
            *(f32*)((char*)(arg0)  + 0x230) = (f32) *(f32*)((char*)(arg0)  + 0x40);
            *(f32*)((char*)(arg0)  + 0x240) = (f32) *(f32*)((char*)(arg0)  + 0x50);
            *(f32*)((char*)(arg0)  + 0x244) = (f32) *(f32*)((char*)(arg0)  + 0x54);
            *(f32*)((char*)(arg0)  + 0x248) = (f32) *(f32*)((char*)(arg0)  + 0x58);
            *(f32*)((char*)(arg0)  + 0x24c) = (f32) *(f32*)((char*)(arg0)  + 0x5c);
            *(f32*)((char*)(arg0)  + 0x260) = (f32) *(f32*)((char*)(arg0)  + 0x230);
            *(f32*)((char*)(arg0)  + 0x270) = (f32) *(f32*)((char*)(arg0)  + 0x240);
            *(f32*)((char*)(arg0)  + 0x274) = (f32) *(f32*)((char*)(arg0)  + 0x244);
            *(f32*)((char*)(arg0)  + 0x278) = (f32) *(f32*)((char*)(arg0)  + 0x248);
            *(f32*)((char*)(arg0)  + 0x27c) = (f32) *(f32*)((char*)(arg0)  + 0x24c);
            *(f32*)((char*)(arg0)  + 0x220) = (f32) *(f32*)((char*)(arg0)  + 0x30);
            *(f32*)((char*)(arg0)  + 0x224) = (f32) *(f32*)((char*)(arg0)  + 0x34);
            *(f32*)((char*)(arg0)  + 0x228) = (f32) *(f32*)((char*)(arg0)  + 0x38);
            *(f32*)((char*)(arg0)  + 0x22c) = (f32) *(f32*)((char*)(arg0)  + 0x3c);
            *(f32*)((char*)(arg0)  + 0x250) = (f32) *(f32*)((char*)(arg0)  + 0x220);
            *(f32*)((char*)(arg0)  + 0x254) = (f32) *(f32*)((char*)(arg0)  + 0x224);
            *(f32*)((char*)(arg0)  + 0x258) = (f32) *(f32*)((char*)(arg0)  + 0x228);
            *(f32*)((char*)(arg0)  + 0x25c) = (f32) *(f32*)((char*)(arg0)  + 0x22c);
        } else if (arg2 != 0) {
            temp_f27 = *(f32*)((char*)(arg0)  + 0x270);
            temp_f10 = *(f32*)((char*)(arg0)  + 0x50);
            temp_f13 = *(f32*)((char*)(arg0)  + 0x274);
            temp_f9 = *(f32*)((char*)(arg0)  + 0x54);
            temp_f6_2 = temp_f27 - temp_f10;
            temp_f12 = *(f32*)((char*)(arg0)  + 0x278);
            temp_f5_2 = temp_f13 - temp_f9;
            temp_f8 = *(f32*)((char*)(arg0)  + 0x58);
            temp_f4_3 = temp_f12 - temp_f8;
            temp_f25 = *(f32*)((char*)(arg0)  + 0x254) - *(f32*)((char*)(arg0)  + 0x34);
            temp_f26 = *(f32*)((char*)(arg0)  + 0x250) - *(f32*)((char*)(arg0)  + 0x30);
            temp_f23 = *(f32*)((char*)(var_r7)  + 0x0);
            temp_f24 = *(f32*)((char*)(arg0)  + 0x258) - *(f32*)((char*)(arg0)  + 0x38);
            temp_f28 = *(f32*)((char*)(arg0)  + 0x260) - *(f32*)((char*)(arg0)  + 0x40);
            *( f32 *)((char*)_spbuf32 + 128) = temp_f26;
            *( f32 *)((char*)_spbuf32 + 132) = temp_f25;
            *( f32 *)((char*)_spbuf32 + 136) = temp_f24;
            *( f32 *)((char*)_spbuf32 + 48) = temp_f27;
            *( f32 *)((char*)_spbuf32 + 52) = temp_f13;
            *( f32 *)((char*)_spbuf32 + 56) = temp_f12;
            *( f32 *)((char*)_spbuf32 + 60) = *(f32*)((char*)(arg0)  + 0x27c);
            *( f32 *)((char*)_spbuf32 + 64) = temp_f10;
            *( f32 *)((char*)_spbuf32 + 68) = temp_f9;
            *( f32 *)((char*)_spbuf32 + 72) = temp_f8;
            *( f32 *)((char*)_spbuf32 + 76) = *(f32*)((char*)(arg0)  + 0x5c);
            *( f32 *)((char*)_spbuf32 + 80) = temp_f6_2;
            *( f32 *)((char*)_spbuf32 + 84) = temp_f5_2;
            *( f32 *)((char*)_spbuf32 + 88) = temp_f4_3;
            if ((((temp_f24 * temp_f24) + ((temp_f26 * temp_f26) + (temp_f25 * temp_f25))) < (temp_f23 * temp_f23)) && (temp_f0_4 = *(f32*)((char*)(var_r7)  + 0x4), (((temp_f0 * ((temp_f28 * temp_f28) + ((temp_f4_3 * temp_f4_3) + ((temp_f6_2 * temp_f6_2) + (temp_f5_2 * temp_f5_2))))) < (temp_f0_4 * temp_f0_4)) != 0))) {
                var_r31 = 1;
            } else {
                *(f32*)((char*)(arg0)  + 0x260) = (f32) *(f32*)((char*)(arg0)  + 0x40);
                *(f32*)((char*)(arg0)  + 0x270) = (f32) *(f32*)((char*)(arg0)  + 0x50);
                *(f32*)((char*)(arg0)  + 0x274) = (f32) *(f32*)((char*)(arg0)  + 0x54);
                *(f32*)((char*)(arg0)  + 0x278) = (f32) *(f32*)((char*)(arg0)  + 0x58);
                *(f32*)((char*)(arg0)  + 0x27c) = (f32) *(f32*)((char*)(arg0)  + 0x5c);
                *(f32*)((char*)(arg0)  + 0x250) = (f32) *(f32*)((char*)(arg0)  + 0x30);
                *(f32*)((char*)(arg0)  + 0x254) = (f32) *(f32*)((char*)(arg0)  + 0x34);
                *(f32*)((char*)(arg0)  + 0x258) = (f32) *(f32*)((char*)(arg0)  + 0x38);
                *(f32*)((char*)(arg0)  + 0x25c) = (f32) *(f32*)((char*)(arg0)  + 0x3c);
                goto block_27;
            }
        } else {
block_27:
            if (arg3 != 0) {
                temp_f13_2 = *(f32*)((char*)(arg0)  + 0x240);
                temp_f9_2 = *(f32*)((char*)(arg0)  + 0x50);
                temp_f12_2 = *(f32*)((char*)(arg0)  + 0x244);
                temp_f8_2 = *(f32*)((char*)(arg0)  + 0x54);
                temp_f5_3 = temp_f13_2 - temp_f9_2;
                temp_f11 = *(f32*)((char*)(arg0)  + 0x248);
                temp_f4_4 = temp_f12_2 - temp_f8_2;
                temp_f7 = *(f32*)((char*)(arg0)  + 0x58);
                temp_f3_3 = temp_f11 - temp_f7;
                temp_f24_2 = *(f32*)((char*)(arg0)  + 0x224) - *(f32*)((char*)(arg0)  + 0x34);
                temp_f27_2 = *(f32*)((char*)(arg0)  + 0x220) - *(f32*)((char*)(arg0)  + 0x30);
                temp_f23_2 = *(f32*)((char*)(var_r7)  + 0x8);
                temp_f25_2 = *(f32*)((char*)(arg0)  + 0x228) - *(f32*)((char*)(arg0)  + 0x38);
                temp_f26_2 = *(f32*)((char*)(arg0)  + 0x230) - *(f32*)((char*)(arg0)  + 0x40);
                *( f32 *)((char*)_spbuf32 + 112) = temp_f27_2;
                *( f32 *)((char*)_spbuf32 + 116) = temp_f24_2;
                *( f32 *)((char*)_spbuf32 + 120) = temp_f25_2;
                *( f32 *)((char*)_spbuf32 + 0) = temp_f13_2;
                *( f32 *)((char*)_spbuf32 + 4) = temp_f12_2;
                *( f32 *)((char*)_spbuf32 + 8) = temp_f11;
                *( f32 *)((char*)_spbuf32 + 12) = *(f32*)((char*)(arg0)  + 0x24c);
                *( f32 *)((char*)_spbuf32 + 16) = temp_f9_2;
                *( f32 *)((char*)_spbuf32 + 20) = temp_f8_2;
                *( f32 *)((char*)_spbuf32 + 24) = temp_f7;
                *( f32 *)((char*)_spbuf32 + 28) = *(f32*)((char*)(arg0)  + 0x5c);
                *( f32 *)((char*)_spbuf32 + 32) = temp_f5_3;
                *( f32 *)((char*)_spbuf32 + 36) = temp_f4_4;
                *( f32 *)((char*)_spbuf32 + 40) = temp_f3_3;
                if ((((temp_f25_2 * temp_f25_2) + ((temp_f27_2 * temp_f27_2) + (temp_f24_2 * temp_f24_2))) < (temp_f23_2 * temp_f23_2)) && (temp_f0_5 = *(f32*)((char*)(var_r7)  + 0xc), (((*(f32*)((char*)(arg0)  + 0x280) * ((temp_f26_2 * temp_f26_2) + ((temp_f3_3 * temp_f3_3) + ((temp_f5_3 * temp_f5_3) + (temp_f4_4 * temp_f4_4))))) < (temp_f0_5 * temp_f0_5)) != 0))) {
                    var_r31 = 1;
                } else {
                    *(f32*)((char*)(arg0)  + 0x230) = (f32) *(f32*)((char*)(arg0)  + 0x40);
                    *(f32*)((char*)(arg0)  + 0x240) = (f32) *(f32*)((char*)(arg0)  + 0x50);
                    *(f32*)((char*)(arg0)  + 0x244) = (f32) *(f32*)((char*)(arg0)  + 0x54);
                    *(f32*)((char*)(arg0)  + 0x248) = (f32) *(f32*)((char*)(arg0)  + 0x58);
                    *(f32*)((char*)(arg0)  + 0x24c) = (f32) *(f32*)((char*)(arg0)  + 0x5c);
                    *(f32*)((char*)(arg0)  + 0x220) = (f32) *(f32*)((char*)(arg0)  + 0x30);
                    *(f32*)((char*)(arg0)  + 0x224) = (f32) *(f32*)((char*)(arg0)  + 0x34);
                    *(f32*)((char*)(arg0)  + 0x228) = (f32) *(f32*)((char*)(arg0)  + 0x38);
                    *(f32*)((char*)(arg0)  + 0x22c) = (f32) *(f32*)((char*)(arg0)  + 0x3c);
                }
            }
        }
    }
    return var_r31;
}
void fn_1_292EF8(void *arg0, u8 arg1, u8 arg2) {
    if ((arg1 != 0) && (arg2 != 0)) {
        *(f32*)((char*)(arg0)  + 0x250) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x254) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x258) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x25c) = (f32) 0.0f;
        *(f32*)((char*)(arg0)  + 0x220) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x224) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x228) = (f32) lbl_1_bss_66D3C;
        *(f32*)((char*)(arg0)  + 0x22c) = (f32) 0.0f;
    }
    fn_1_287C34(arg0, arg1, arg2);
}
void fn_1_292F50(void *arg0) {
    f32 _spbuf32[25];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r31;
    s32 var_ctr;
    s32 var_r24;
    s32 var_r27;
    s32 var_r3;
    void *temp_r23;
    void *temp_r4;
    void *var_r25;
    void *var_r26;
    void *var_r28;
    void *var_r29;
    void *var_r5;
    void *var_r6;

    if ((s8) ((s32) ((*(u32*)((char*)(arg0)  + 0x18) << 0x18) & 0xC0000000) >> 0x1F) != 0) {
        fn_1_290C98(arg0, lbl_1_rodata_1B060);
        return;
    }
    temp_r31 = *(u32*)((char*)(arg0)  + 0x28c);
    var_r29 = fn_1_236CD0((temp_r31 * 0x10) + 0x10, 0xF);
    if (var_r29 != NULL) {
        var_r29 = fn_800071D4(var_r29, &fn_1_2493F0, 0, 0x10, temp_r31);
    }
    var_r28 = fn_1_236CD0((temp_r31 * 0x30) + 0x10, 0xF);
    if (var_r28 != NULL) {
        var_r28 = fn_800071D4(var_r28, &fn_1_293350, 0, 0x30, temp_r31);
    }
    var_r26 = var_r28;
    var_r25 = var_r29;
    var_r24 = 0;
    var_r27 = 0;
    var_f31 = 0.0f;
    *( f32 *)((char*)_spbuf32 + 24) = 0.0f;
    var_f30 = 0.0f;
    *( f32 *)((char*)_spbuf32 + 20) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 16) = 0.0f;
loop_8:
    if (var_r24 < temp_r31) {
        temp_r23 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x290))) + (var_r27));(((SlotFn_fn_1_292F50_1*)(*(void**)((char*)(temp_r23) + 0)))[12])(temp_r23, var_r25, var_r26, &*( f32 *)((char*)_spbuf32 + 0));
        fn_1_2F190C((void *)((char*)temp_r23 + 0x60), var_r26);
        fn_1_2F1E90((void *)((char*)temp_r23 + 0x60), (f32*)var_r25);
        temp_f5 = *(f32*)((char*)(temp_r23)  + 0x134);
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 0x30));
        var_r24 += 1;
        var_f31 += temp_f5;
        temp_f1 = *( f32 *)((char*)_spbuf32 + 24) + (temp_f5 * *(f32*)((char*)(var_r25)  + 0x8));
        temp_f3 = temp_f5 * *(f32*)((char*)(var_r25)  + 0x0);
        var_f30 += *( f32 *)((char*)_spbuf32 + 0);
        *( f32 *)((char*)_spbuf32 + 20) += temp_f5 * *(f32*)((char*)(var_r25)  + 0x4);
        var_r25 = (void *)((char*)(void *)((char*)var_r25 + 0x10));
        *( f32 *)((char*)_spbuf32 + 24) = temp_f1;
        var_r27 += 4;
        *( f32 *)((char*)_spbuf32 + 16) += temp_f3;
        goto loop_8;
    }
    temp_f4 = 1.0f / var_f31;
    temp_f2 = *( f32 *)((char*)_spbuf32 + 16) * temp_f4;
    temp_f1_2 = *( f32 *)((char*)_spbuf32 + 20) * temp_f4;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f2;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f1_2;
    *( f32 *)((char*)_spbuf32 + 24) *= temp_f4;
    *(f32*)((char*)(arg0)  + 0x1b0) = var_f31;
    *(f32*)((char*)(arg0)  + 0xa4) = (f32) (1.0f / *(f32*)((char*)(arg0)  + 0x1b0));
    *(f32*)((char*)(arg0)  + 0x1ac) = var_f30;
    fn_1_290A30(arg0, &*( f32 *)((char*)_spbuf32 + 16), temp_f1_2, temp_f2, 1.0f, temp_f4);
    fn_1_2F10CC(&*( f32 *)((char*)_spbuf32 + 32));
    var_r5 = var_r29;
    var_r6 = var_r28;
    var_r3 = 0;
    var_ctr = temp_r31;
    if (temp_r31 > 0) {
        do {
            temp_f7 = *(f32*)((char*)(var_r5)  + 0x4) - *( f32 *)((char*)_spbuf32 + 20);
            temp_f9 = *(f32*)((char*)(var_r5)  + 0x8) - *( f32 *)((char*)_spbuf32 + 24);
            temp_f1_3 = *(f32*)((char*)(var_r5)  + 0x0);
            temp_f6 = temp_f7 * temp_f7;
            temp_r4 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x290))) + (var_r3));
            var_r5 = (void *)((char*)(void *)((char*)var_r5 + 0x10));
            temp_f8 = temp_f1_3 - *( f32 *)((char*)_spbuf32 + 16);
            temp_f2_2 = *(f32*)((char*)(temp_r4)  + 0x134);
            temp_f4_2 = temp_f9 * temp_f9;
            temp_f0 = temp_f7 * temp_f9;
            var_r3 += 4;
            temp_f5_2 = temp_f8 * temp_f8;
            temp_f7_2 = temp_f7 * temp_f8;
            *(f32*)((char*)(var_r6)  + 0x0) = (f32) (((temp_f6 + temp_f4_2) * temp_f2_2) + *(f32*)((char*)(var_r6)  + 0x0));
            temp_f5_3 = temp_f9 * temp_f8;
            *(f32*)((char*)(var_r6)  + 0x14) = (f32) (((temp_f5_2 + temp_f4_2) * *(f32*)((char*)(temp_r4)  + 0x134)) + *(f32*)((char*)(var_r6)  + 0x14));
            *(f32*)((char*)(var_r6)  + 0x28) = (f32) (((temp_f6 + temp_f5_2) * *(f32*)((char*)(temp_r4)  + 0x134)) + *(f32*)((char*)(var_r6)  + 0x28));
            *(f32*)((char*)(var_r6)  + 0x10) = (f32) -((temp_f7_2 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x10));
            *(f32*)((char*)(var_r6)  + 0x4) = (f32) -((temp_f7_2 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x4));
            *(f32*)((char*)(var_r6)  + 0x20) = (f32) -((temp_f5_3 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x20));
            *(f32*)((char*)(var_r6)  + 0x8) = (f32) -((temp_f5_3 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x8));
            *(f32*)((char*)(var_r6)  + 0x18) = (f32) -((temp_f0 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x18));
            *(f32*)((char*)(var_r6)  + 0x24) = (f32) -((temp_f0 * *(f32*)((char*)(temp_r4)  + 0x134)) - *(f32*)((char*)(var_r6)  + 0x24));
            *( f32 *)((char*)_spbuf32 + 32) += *(f32*)((char*)(var_r6)  + 0x0);
            *(f32*)((char*)_spbuf32 + 36) += *(f32*)((char*)(var_r6)  + 0x4);
            *(f32*)((char*)_spbuf32 + 40) += *(f32*)((char*)(var_r6)  + 0x8);
            *(f32*)((char*)_spbuf32 + 48) += *(f32*)((char*)(var_r6)  + 0x10);
            *(f32*)((char*)_spbuf32 + 52) += *(f32*)((char*)(var_r6)  + 0x14);
            *(f32*)((char*)_spbuf32 + 56) += *(f32*)((char*)(var_r6)  + 0x18);
            *(f32*)((char*)_spbuf32 + 64) += *(f32*)((char*)(var_r6)  + 0x20);
            *(f32*)((char*)_spbuf32 + 68) += *(f32*)((char*)(var_r6)  + 0x24);
            temp_f0_2 = *(f32*)((char*)(var_r6)  + 0x28);
            var_r6 = (void *)((char*)(void *)((char*)var_r6 + 0x30));
            *(f32*)((char*)_spbuf32 + 72) += temp_f0_2;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_1_2F1188(&*( f32 *)((char*)_spbuf32 + 32));
    fn_1_28FF3C(arg0, &*( f32 *)((char*)_spbuf32 + 32));
    if (var_r29 != NULL) {
        fn_1_236D24((void *)((char*)var_r29 - 0x10));
    }
    if (var_r28 != NULL) {
        fn_1_236D24((void *)((char*)var_r28 - 0x10));
    }
}

}
