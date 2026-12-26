// REL unit .text 0x2987BC..0x299DD8 (carved from auto/tu_2987bc):
// fn_1_2987BC ctor (fn_1_29A8AC forward, stamp, field inits,
// fn_1_297B50/fn_1_2A0364/fn_1_2A0400 blends, fn_1_299694);
// fn_1_299278 matrix build over the +0x20 arrays with
// fn_1_2A1058 passes; fn_1_299694 history interpolation with
// fn_1_2A1058/fn_1_29A5B0/fn_1_2A129C; fn_1_299B2C vec transform
// with fn_1_299EAC; fn_1_299D70 zero-step build via fn_1_2987BC.
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern float __float_nan;
extern f32 lbl_1_rodata_1B4F4;


extern "C" {
s32 fn_1_2987BC(void* *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6);
void fn_1_299278(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void*arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void fn_1_299694(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
void fn_1_299B2C(void *arg0, void*arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_299D70(void*arg0);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
s32 fn_1_299EAC(f32 *, f32 **, f32 **, void*, s32, f32, f32, f32, f32);
s32 fn_1_29A4F0(f32 *, f32);
s32 fn_1_2A0364(f32 *, void*, void *);
s32 fn_1_2A0400(f32 *, void*, void *, f32, f32, f32, f32, f32);
s32 fn_1_2A1058(void *, void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 fn_1_2A129C(void *item, void *srcBase, void *vecBuf);
f64 fn_800821C8(f32 y, f32 x);

s32 fn_1_2987BC(void* *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 *temp_r22;
    f32 *temp_r25_2;
    f32 *temp_r28;
    f32 *var_r5_2;
    f32 *var_r5_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f15;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f7_5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_r4;
    f32 var_f3;
    f32 var_f7;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r6;
    void *temp_r1;
    void *temp_r25;
    void *temp_r26;
    void *temp_r29;
    void *temp_r30;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r8;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *var_r6_2;
    void *var_r7;

    char _framebuf[0x340];
    temp_r1 = _framebuf;
    temp_r30 = *(void **)((char*)(arg0)  + 0xc);
    temp_r29 = *(void **)((char*)(arg0)  + 0x10);
    fn_1_297B50((void *)((char*)temp_r1 + 0x160), temp_r30, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    temp_r26 = (void *)((char*)temp_r1 + 0x160);
    fn_1_297B50((void *)((char*)temp_r1 + 0x120), temp_r29, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    temp_r25 = (void *)((char*)temp_r1 + 0x120);
    fn_1_2A0364((f32 *)((char *)temp_r1 + 0x100), temp_r26, (void *)((char *)arg0 + 0x60));
    fn_1_2A0364((f32 *)((char *)temp_r1 + 0x110), temp_r25, (void *)((char *)arg0 + 0x70));
    fn_1_2A0400((f32 *)((char *)temp_r1 + 0xE0), temp_r26, (void *)((char *)arg0 + 0x80), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A0400((f32 *)((char *)temp_r1 + 0xF0), temp_r25, (void *)((char *)arg0 + 0x90), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A0400((f32 *)((char *)temp_r1 + 0x70), temp_r26, (void *)((char *)arg0 + 0xD0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    temp_f6 = *(f32*)((char*)(temp_r1)  + 0xe8);
    temp_f7 = *(f32*)((char*)(temp_r1)  + 0x70);
    temp_f1 = *(f32*)((char*)(temp_r1)  + 0x78);
    temp_f9 = *(f32*)((char*)(temp_r1)  + 0xe0);
    temp_f4 = *(f32*)((char*)(temp_r1)  + 0xe4);
    temp_f8 = *(f32*)((char*)(temp_r1)  + 0x74);
    var_f3 = 0.0f;
    temp_f5 = (temp_f1 * temp_f9) - (temp_f6 * temp_f7);
    temp_f6_2 = (temp_f8 * temp_f6) - (temp_f4 * temp_f1);
    temp_f4_2 = (temp_f7 * temp_f4) - (temp_f9 * temp_f8);
    var_f7 = (temp_f4_2 * temp_f4_2) + ((temp_f6_2 * temp_f6_2) + (temp_f5 * temp_f5));
    if (var_f7 != 0.0f) {
        if (var_f7 > 0.0f) {
            temp_f1_2 = __frsqrte(var_f7);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f7 * (temp_f1_2 * temp_f1_2)) - 3.0);
            temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f7 * (temp_f1_3 * temp_f1_3)) - 3.0);
            var_f7 = (f32) ((f64) var_f7 * (0.5 * temp_f1_4 * -(((f64) var_f7 * (temp_f1_4 * temp_f1_4)) - 3.0)));
        } else if (var_f7 < 0.0f) {
            var_f7 = __float_nan;
        } else {
            *(f32*)((char*)(temp_r1)  + 0x10) = var_f7;
            temp_r4 = *(f32*)((char*)(temp_r1)  + 0x10);
            temp_r3 = *( s32* )&temp_r4 & 0x7F800000;
            switch (temp_r3) {                      /* irregular */
            case 0x7F800000:
                if (*( s32* )&temp_r4 & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:
                if (*( s32* )&temp_r4 & 0x7FFFFF) {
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
                var_f7 = __float_nan;
            }
        }
        var_f3 = 1.0f / var_f7;
    }
    temp_f21 = temp_f6_2 * var_f3;
    temp_f1_5 = *(f32*)((char*)(temp_r1)  + 0x78);
    temp_f22 = temp_f5 * var_f3;
    temp_f5_2 = *(f32*)((char*)(temp_r1)  + 0x70);
    temp_f23 = temp_f4_2 * var_f3;
    temp_f0 = *(f32*)((char*)(temp_r1)  + 0x74);
    temp_f2 = temp_f0 * temp_f23;
    temp_f1_6 = temp_f1_5 * temp_f21;
    temp_f27 = (temp_f22 * temp_f1_5) - temp_f2;
    temp_f28 = (temp_f23 * temp_f5_2) - temp_f1_6;
    temp_f29 = (temp_f21 * temp_f0) - (temp_f5_2 * temp_f22);
    fn_1_2A0400((f32 *)((char *)temp_r1 + 0x60), temp_r26, (void *)((char *)arg0 + 0xA0), temp_f1_6, temp_f2, temp_f5_2, 0.0f, 0.0f);
    temp_f8_2 = *(f32*)((char*)(temp_r1)  + 0x64);
    temp_f3 = *(f32*)((char*)(temp_r1)  + 0xe8);
    temp_f9_2 = *(f32*)((char*)(temp_r1)  + 0xe0);
    temp_f1_7 = *(f32*)((char*)(temp_r1)  + 0x68);
    temp_f6_3 = *(f32*)((char*)(temp_r1)  + 0xe4);
    temp_f7_2 = *(f32*)((char*)(temp_r1)  + 0x60);
    *(f32*)((char*)(temp_r1)  + 0x50) = (f32) (*(f32 *)((char *)temp_r1 + 0x110) - *(f32*)((char*)(temp_r1)  + 0x100));
    *(f32*)((char*)(temp_r1)  + 0x54) = (f32) (*(f32 *)((char *)temp_r1 + 0x114) - *(f32*)((char*)(temp_r1)  + 0x104));
    *(f32*)((char*)(temp_r1)  + 0x58) = (f32) (*(f32*)((char*)(temp_r1)  + 0x118) - *(f32*)((char*)(temp_r1)  + 0x108));
    temp_f24 = (temp_f8_2 * temp_f3) - (temp_f6_3 * temp_f1_7);
    temp_f25 = (temp_f1_7 * temp_f9_2) - (temp_f3 * temp_f7_2);
    temp_f26 = (temp_f7_2 * temp_f6_3) - (temp_f9_2 * temp_f8_2);
    if (((u32)(*(void **)((char *)arg0 + 0x20)) | *(u8 *)((char *)arg0 + 0x21)) != 0) {
        fn_1_299694(arg1, temp_r30, temp_r29, (void *)((char*)temp_r1 + 0x100), (void *)((char*)temp_r1 + 0x70), (void *)((char*)temp_r1 + 0x50), (void *)((char *)arg0 + 0x20), farg0, farg1, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    if ((*(u8*)((char*)(arg0)  + 0x3c) | *(u8*)((char*)(arg0)  + 0x3d)) != 0) {
        fn_1_2A0400((f32 *)((char *)temp_r1 + 0x40), temp_r25, (void *)((char *)arg0 + 0xB0), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        temp_f2_2 = *(f32*)((char*)(temp_r1)  + 0x44);
        temp_f4_3 = *(f32*)((char*)(temp_r1)  + 0x40);
        temp_f5_3 = *(f32*)((char*)(temp_r1)  + 0x48);
        temp_f3_2 = *(f32*)((char*)(temp_r1)  + 0x68);
        fn_1_299278(arg1, temp_r30, (void *)((char*)temp_r1 + 0xE0), temp_r29, (void *)((char*)arg0 + 0x3C), 0, -(f32) fn_800821C8((temp_f5_3 * temp_f3_2) + ((temp_f4_3 * *(f32*)((char*)(temp_r1)  + 0x60)) + (temp_f2_2 * *(f32*)((char*)(temp_r1)  + 0x64))), (temp_f5_3 * temp_f26) + ((temp_f4_3 * temp_f24) + (temp_f2_2 * temp_f25))), farg0, farg1, 0.0f, 0.0f, 0.0f);
    }
    if (arg2 != NULL) {
        *(void**)((char*)(arg2)  + 0x0) = (void *) ((void*)((char*)arg2 + 0x10));
        *(u32*)((char*)(arg2)  + 0x4) = 4;
        *(u32*)((char*)(arg2)  + 0x8) = 4;
        *(void **)((char *)arg2 + 0x230) = (char *)arg2 + 0x240;
        *(u32*)((char*)(arg2)  + 0x234) = 4;
        *(u32*)((char*)(arg2)  + 0x238) = 4;
        *(void**)((char*)(temp_r1)  + 0x94) = temp_r1;
        *(u32*)((char*)(arg2)  + 0x23c) = 4;
    }
    temp_r25_2 = (f32 *)((char *)arg2 + 0x20);
    *(void **)((char *)arg2 + 0x288) = (char *)temp_r25_2 + 0x10;
    temp_r7 = (f32 *)((char*)temp_r25_2 + 0x150);
    *(void **)((char *)arg2 + 0x294) = (char *)temp_r25_2 + 0x50;
    *(void **)((char *)arg2 + 0x284) = (char *)temp_r25_2 + 0x90;
    *(void**)((char*)(arg2)  + 0x290) = temp_r7;
    *(u32*)((char*)(arg2)  + 0x298) = 0;
    *(u32*)((char*)(arg2)  + 0x29c) = 0;
    var_r5 = (*(u32*)((char*)(arg2)  + 0x23c) * *(u32*)((char*)(arg2)  + 0x234)) - 1;
    var_r6 = var_r5 * 4;
loop_27:
    if (var_r5 >= 0) {
        var_r5 -= 1;
        *(f32 *)((char *)(*(void **)((char *)temp_r25_2 + 0x210)) + var_r6) = 0.0f;
        var_r6 -= 4;
        goto loop_27;
    }
    var_r5_2 = temp_r25_2;
    var_r4 = 0;
loop_30:
    if (var_r4 >= 0) {
        var_r4 -= 1;
        *(f32*)((char*)(var_r5_2)  + 0xc) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x8) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x4) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x0) = 0.0f;
        var_r5_2 = (f32 *)((char*)(f32 *)((char*)var_r5_2 + 0x10));
        goto loop_30;
    }
    temp_f6_4 = *(f32*)((char*)(temp_r1)  + 0x104) - *(f32*)((char*)(temp_r30)  + 0x34);
    temp_f5_4 = *(f32*)((char*)(temp_r1)  + 0x108) - *(f32*)((char*)(temp_r30)  + 0x38);
    temp_r4_2 = (void *)((char *)temp_r25_2 + *(u32 *)((char *)temp_r25_2 + 0x278));
    temp_f12 = (f32) temp_f6_4;
    temp_f4_4 = *(f32*)((char*)(temp_r1)  + 0x100) - *(f32*)((char*)(temp_r30)  + 0x30);
    temp_f9_3 = (f32) temp_f5_4;
    temp_f20 = (f32) temp_f4_4;
    temp_f8_3 = *(f32*)((char*)(temp_r1)  + 0x114) - *(f32*)((char*)(temp_r29)  + 0x34);
    temp_f7_3 = *(f32*)((char*)(temp_r1)  + 0x118) - *(f32*)((char*)(temp_r29)  + 0x38);
    *(f32*)((char*)(temp_r4_2)  + 0x90) = (f32) (1.0f * temp_f27);
    temp_f3_3 = *(f32*)((char*)(temp_r1)  + 0x110) - *(f32*)((char*)(temp_r29)  + 0x30);
    *(f32*)((char*)(temp_r4_2)  + 0x94) = (f32) (1.0f * temp_f28);
    temp_f17 = (f32) temp_f8_3;
    *(f32*)((char*)(temp_r4_2)  + 0x98) = (f32) (1.0f * temp_f29);
    temp_f18 = (f32) temp_f7_3;
    temp_f19 = *(f32*)((char*)(temp_r4_2)  + 0x98);
    temp_f16 = (f32) temp_f3_3;
    temp_f11 = *(f32*)((char*)(temp_r4_2)  + 0x94);
    *(f64*)((char*)(temp_r1)  + 0x1a0) = (f64) (-1.0f * temp_f29);
    temp_f13 = *(f32*)((char*)(temp_r4_2)  + 0x90);
    *(f32*)((char*)(temp_r1)  + 0x30) = temp_f4_4;
    *(f32*)((char*)(temp_r1)  + 0x34) = temp_f6_4;
    *(f32*)((char*)(temp_r4_2)  + 0xa0) = (f32) ((temp_f12 * temp_f19) - (temp_f11 * temp_f9_3));
    *(f32*)((char*)(temp_r4_2)  + 0xa4) = (f32) ((temp_f9_3 * temp_f13) - (temp_f19 * temp_f20));
    *(f32*)((char*)(temp_r4_2)  + 0xa8) = (f32) ((temp_f20 * temp_f11) - (temp_f13 * temp_f12));
    *(f32*)((char*)(temp_r1)  + 0x38) = temp_f5_4;
    *(u32*)((char*)(temp_r4_2)  + 0xb4) = (s32) *(u32*)((char*)(temp_r25_2)  + 0x27c);
    *(u32*)((char*)(temp_r4_2)  + 0xb0) = 0;
    *(f32*)((char*)(temp_r1)  + 0x20) = temp_f3_3;
    temp_r4_3 = (void *)((char *)temp_r7 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r4_3)  + 0x0) = (f32) (-1.0f * temp_f27);
    *(f32*)((char*)(temp_r4_3)  + 0x4) = (f32) (-1.0f * temp_f28);
    *(f32*)((char*)(temp_r4_3)  + 0x8) = (f32) *(f64*)((char*)(temp_r1)  + 0x1a0);
    temp_f1_8 = *(f32*)((char*)(temp_r4_3)  + 0x8);
    temp_f12_2 = *(f32*)((char*)(temp_r4_3)  + 0x4);
    temp_f13_2 = *(f32*)((char*)(temp_r4_3)  + 0x0);
    *(f32*)((char*)(temp_r1)  + 0x24) = temp_f8_3;
    *(f32*)((char*)(temp_r1)  + 0x28) = temp_f7_3;
    *(f32*)((char*)(temp_r4_3)  + 0x10) = (f32) ((temp_f17 * temp_f1_8) - (temp_f12_2 * temp_f18));
    temp_f15 = (f32) temp_f5_4;
    *(f32*)((char*)(temp_r4_3)  + 0x14) = (f32) ((temp_f18 * temp_f13_2) - (temp_f1_8 * temp_f16));
    *(f32*)((char*)(temp_r4_3)  + 0x18) = (f32) ((temp_f16 * temp_f12_2) - (temp_f13_2 * temp_f17));
    temp_f6_5 = (f32) temp_f6_4;
    temp_f4_5 = (f32) temp_f4_4;
    *(u32 *)((char *)temp_r4_3 + 0x24) = *(u32 *)((char *)temp_r25_2 + 0x27c);
    temp_f8_4 = (f32) temp_f8_3;
    *(u32*)((char*)(temp_r4_3)  + 0x20) = 0;
    temp_f3_4 = (f32) temp_f3_3;
    temp_r4_4 = (void *)((char *)temp_r25_2 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r4_4)  + 0xc0) = (f32) (1.0f * temp_f21);
    *(f32*)((char*)(temp_r4_4)  + 0xc4) = (f32) (1.0f * temp_f22);
    *(f32*)((char*)(temp_r4_4)  + 0xc8) = (f32) (1.0f * temp_f23);
    temp_f7_4 = *(f32*)((char*)(temp_r4_4)  + 0xc8);
    temp_f16_2 = *(f32*)((char*)(temp_r4_4)  + 0xc4);
    temp_f17_2 = *(f32*)((char*)(temp_r4_4)  + 0xc0);
    temp_f13_3 = (temp_f15 * temp_f17_2) - (temp_f7_4 * temp_f4_5);
    *(f32*)((char*)(temp_r4_4)  + 0xd0) = (f32) ((temp_f6_5 * temp_f7_4) - (temp_f16_2 * temp_f15));
    temp_f12_3 = (temp_f4_5 * temp_f16_2) - (temp_f17_2 * temp_f6_5);
    *(f32*)((char*)(temp_r4_4)  + 0xd4) = temp_f13_3;
    *(f32*)((char*)(temp_r4_4)  + 0xd8) = temp_f12_3;
    *(u32 *)((char *)temp_r4_4 + 0xe4) = *(u32 *)((char *)temp_r25_2 + 0x27c) + 1;
    *(u32*)((char*)(temp_r4_4)  + 0xe0) = 0;
    temp_r4_5 = (void *)((char *)temp_r7 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r4_5)  + 0x30) = (f32) (-1.0f * temp_f21);
    *(f32*)((char*)(temp_r4_5)  + 0x34) = (f32) (-1.0f * temp_f22);
    *(f32*)((char*)(temp_r4_5)  + 0x38) = (f32) (-1.0f * temp_f23);
    temp_f4_6 = *(f32*)((char*)(temp_r4_5)  + 0x38);
    temp_f10 = *(f32*)((char*)(temp_r4_5)  + 0x34);
    temp_f11_2 = *(f32*)((char*)(temp_r4_5)  + 0x30);
    *(f32*)((char*)(temp_r4_5)  + 0x40) = (f32) ((temp_f8_4 * temp_f4_6) - (temp_f10 * temp_f18));
    *(f32*)((char*)(temp_r4_5)  + 0x44) = (f32) ((temp_f18 * temp_f11_2) - (temp_f4_6 * temp_f3_4));
    *(f32*)((char*)(temp_r4_5)  + 0x48) = (f32) ((temp_f3_4 * temp_f10) - (temp_f11_2 * temp_f8_4));
    *(u32 *)((char *)temp_r4_5 + 0x54) = *(u32 *)((char *)temp_r25_2 + 0x27c) + 1;
    *(u32*)((char*)(temp_r4_5)  + 0x50) = 0;
    temp_r9 = (void *)((char *)temp_r25_2 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r9)  + 0xf8) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0xf4) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0xf0) = 0.0f;
    temp_f8_5 = 1.0f * temp_f24;
    temp_f7_5 = 1.0f * temp_f25;
    temp_f6_6 = 1.0f * temp_f26;
    temp_f5_5 = -1.0f * temp_f24;
    *(f32*)((char*)(temp_r9)  + 0x100) = (f32) (1.0f * *(f32*)((char*)(temp_r1)  + 0x60));
    temp_f4_7 = -1.0f * temp_f25;
    temp_f3_5 = -1.0f * temp_f26;
    *(f32*)((char*)(temp_r9)  + 0x104) = (f32) (1.0f * *(f32*)((char*)(temp_r1)  + 0x64));
    temp_f9_4 = *(f32*)((char*)(temp_r1)  + 0x68);
    *(f32*)((char*)(temp_r9)  + 0x108) = (f32) (1.0f * temp_f9_4);
    *(u32 *)((char *)temp_r9 + 0x114) = *(u32 *)((char *)temp_r25_2 + 0x27c) + 2;
    *(u32*)((char*)(temp_r9)  + 0x110) = 0;
    temp_r9_2 = (void *)((char *)temp_r7 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r9_2)  + 0x68) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x64) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x60) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x70) = (f32) (-1.0f * *(f32*)((char*)(temp_r1)  + 0x60));
    *(f32*)((char*)(temp_r9_2)  + 0x74) = (f32) (-1.0f * *(f32*)((char*)(temp_r1)  + 0x64));
    temp_f2_3 = *(f32*)((char*)(temp_r1)  + 0x68);
    *(f32*)((char*)(temp_r9_2)  + 0x78) = (f32) (-1.0f * temp_f2_3);
    *(u32*)((char*)(temp_r9_2)  + 0x84) = (s32) (*(char**)((char*)(temp_r25_2)  + 0x27c) + 2);
    *(u32*)((char*)(temp_r9_2)  + 0x80) = 0;
    temp_r9_3 = (void *)((char *)temp_r25_2 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r9_3)  + 0x128) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x124) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x120) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x130) = temp_f8_5;
    *(f32*)((char*)(temp_r9_3)  + 0x134) = temp_f7_5;
    *(f32*)((char*)(temp_r9_3)  + 0x138) = temp_f6_6;
    *(u32*)((char*)(temp_r9_3)  + 0x144) = (s32) (*(char**)((char*)(temp_r25_2)  + 0x27c) + 3);
    *(u32*)((char*)(temp_r9_3)  + 0x140) = 0;
    temp_r8 = (void *)((char *)temp_r7 + *(u32 *)((char *)temp_r25_2 + 0x278));
    *(f32*)((char*)(temp_r8)  + 0x98) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0x94) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0x90) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0xa0) = temp_f5_5;
    *(f32*)((char*)(temp_r8)  + 0xa4) = temp_f4_7;
    *(f32*)((char*)(temp_r8)  + 0xa8) = temp_f3_5;
    *(u32*)((char*)(temp_r8)  + 0xb4) = (s32) (*(char**)((char*)(temp_r25_2)  + 0x27c) + 3);
    *(u32*)((char*)(temp_r8)  + 0xb0) = 0;
    *(u32*)((char*)(temp_r25_2)  + 0x27c) = (s32) (*(char**)((char*)(temp_r25_2)  + 0x27c) + 4);
    temp_r7_2 = *(void **)((char*)(temp_r25_2)  + 0x278);
    *(void **)((char *)temp_r25_2 + 0x278) = (char *)temp_r7_2 + 0xC0;
    *(u32*)((char*)(temp_r25_2)  + 0x260) = (s32) *(u32*)((char*)(temp_r25_2)  + 0x27c);
    *(u32*)((char*)(temp_r25_2)  + 0x26c) = (s32) *(u32*)((char*)(temp_r25_2)  + 0x27c);
    fn_1_2A1058(temp_r30, (void *)((char *)temp_r25_2 + 0x260), (void *)((char *)temp_r25_2 + 0x210), (void *)temp_r25_2, temp_r7_2, temp_r8, temp_r9_3, 0.0f, temp_f2_3, temp_f3_5, temp_f4_7, temp_f5_5, temp_f6_6, temp_f7_5, temp_f8_5, temp_f9_4, temp_f10, temp_f11_2, 0.0f, 0.0f);
    temp_r28 = (f32 *)((char*)temp_r25_2 + 0x26C);
    *(u32*)((char*)(temp_r25_2)  + 0x260) = (s32) *(u32*)((char*)(temp_r25_2)  + 0x27c);
    *(u32*)((char*)(temp_r25_2)  + 0x26c) = (s32) *(u32*)((char*)(temp_r25_2)  + 0x27c);
    fn_1_2A1058(temp_r29, (void *)temp_r28, (void *)((char *)temp_r25_2 + 0x210), (void *)temp_r25_2, temp_r7_2, temp_r8, temp_r9_3, 0.0f, temp_f2_3, temp_f3_5, temp_f4_7, temp_f5_5, temp_f6_6, temp_f7_5, temp_f8_5, temp_f9_4, temp_f10, temp_f11_2, 0.0f, 0.0f);
    *(void **)((char *)temp_r1 + 0xb8) = (char *)temp_r1 + 0xC8;
    var_r5_3 = (f32 *)((char*)temp_r25_2 + 0xC);
    var_r6_2 = (void*)((char*)arg2 + 0xC);
    *(u32*)((char*)(temp_r1)  + 0xbc) = 4;
    var_r7 = (void *)((char*)temp_r1 + 0xC4);
    *(u32*)((char*)(temp_r1)  + 0xc0) = 4;
    var_r4_2 = 3;
    temp_f0_2 = *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(*(void**)((char*)(arg2) + 0x0)) + 0x0) = (f32) (temp_f0_2 * ((*(f32*)((char*)(temp_r1)  + 0x58) * temp_f29) + ((*(u32*)((char*)(temp_r1)  + 0x50) * temp_f27) + (*(u32*)((char*)(temp_r1)  + 0x54) * temp_f28))));
    *(f32*)((char*)(*(void**)((char*)(arg2) + 0x0)) + 0x4) = (f32) (temp_f0_2 * ((*(f32*)((char*)(temp_r1)  + 0x58) * temp_f23) + ((*(u32*)((char*)(temp_r1)  + 0x50) * temp_f21) + (*(u32*)((char*)(temp_r1)  + 0x54) * temp_f22))));
    *(f32*)((char*)(*(void**)((char*)(arg2) + 0x0)) + 0x8) = (f32) (temp_f0_2 * ((*(f32*)((char*)(temp_r1)  + 0xf8) * temp_f26) + ((*(f32*)((char*)(temp_r1)  + 0xf0) * temp_f24) + (*(f32*)((char*)(temp_r1)  + 0xf4) * temp_f25))));
    *(f32*)((char*)(*(void**)((char*)(arg2) + 0x0)) + 0xc) = (f32) (temp_f0_2 * -((*(f32*)((char*)(temp_r1)  + 0xf8) * *(f32*)((char*)(temp_r1)  + 0x68)) + ((*(f32*)((char*)(temp_r1)  + 0xf0) * *(f32*)((char*)(temp_r1)  + 0x60)) + (*(f32*)((char*)(temp_r1)  + 0xf4) * *(f32*)((char*)(temp_r1)  + 0x64)))));
    temp_f2_4 = *(f32*)((char*)(arg0)  + 0x18) * farg0;
    temp_f3_6 = -1.0f * *(f32*)((char*)(arg0)  + 0x1c) * farg1;
loop_33:
    if (var_r4_2 > 0) {
        var_r4_2 -= 2;
        *(f32*)((char*)(var_r7)  + 0x10) = (f32) ((*(f32 *)((char *)var_r6_2 + 0x10) * temp_f2_4) + (temp_f3_6 * *(f32 *)((char *)var_r5_3 + 0x0)));
        temp_f0_3 = *(f32 *)((char *)var_r5_3 - 4);
        var_r5_3 = (f32 *)((char*)(f32 *)((char*)var_r5_3 - 8));
        temp_f1_9 = *(f32*)((char*)(var_r6_2)  + 0xc);
        var_r6_2 = (void *)((char*)(void *)((char*)var_r6_2 - 8));
        *(f32*)((char*)(var_r7)  + 0xc) = (f32) ((temp_f1_9 * temp_f2_4) + (temp_f3_6 * temp_f0_3));
        var_r7 = (void *)((char*)(void *)((char*)var_r7 - 8));
        goto loop_33;
    }
    temp_r22 = (f32 *)((char *)temp_r25_2 + 0x210);
    fn_1_29A4F0(temp_r22, 0.0f);
    *(void**)((char*)(temp_r1)  + 0x98) = (f32 *) ((void *)((char*)temp_r1 + 0xA8));
    *(u32*)((char*)(temp_r1)  + 0x9c) = 4;
    *(u32*)((char*)(temp_r1)  + 0xa0) = 4;
    fn_1_299EAC(temp_r22, (f32 **)((char *)temp_r1 + 0xB8), (f32 **)((char *)temp_r1 + 0x98), 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_2A129C(temp_r30, (void *)((f32 *)((char *)temp_r25_2 + 0x260)), (void *)((char *)temp_r1 + 0x10));
    fn_1_2A129C(temp_r29, (void *)temp_r28, (void *)((char *)temp_r1 + 0x10));
    return 0x2A0;
}
void fn_1_299278(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void*arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 _spbuf32[72];
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f0;
    f32 var_f29;
    f32 var_f6;
    s32 temp_r30;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r6_7;
    s32 var_r6;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4;
    void *temp_r7;
    void *temp_r8;
    void *temp_r8_2;
    void *temp_r9;

    var_f29 = farg0;
    temp_r30 = (4 * 1) - 1;
    f32 *unkspB0 = (f32 *)((char *)_spbuf32 + 0xB0);
    *(void **)((char *)_spbuf32 + 0xA0) = (char *)_spbuf32 + 0xB0;
    *(s32 *)((char *)_spbuf32 + 0xA4) = 1;
    var_r6 = temp_r30 * 4;
    var_r4 = temp_r30 + 1;
    *(s32 *)((char *)_spbuf32 + 0xA8) = 1;
    *(s32 *)((char *)_spbuf32 + 0xAC) = 4;
    *( void* *)((char*)_spbuf32 + 200) = &*( f32 *)((char*)_spbuf32 + 32);
    *( void* *)((char*)_spbuf32 + 212) = &*( f32 *)((char*)_spbuf32 + 48);
    *( void* *)((char*)_spbuf32 + 196) = &*( f32 *)((char*)_spbuf32 + 64);
    *( void* *)((char*)_spbuf32 + 208) = &*( f32 *)((char*)_spbuf32 + 112);
    *( void * *)((char*)_spbuf32 + 216) = NULL;
    *( void * *)((char*)_spbuf32 + 220) = NULL;
    if (temp_r30 >= 0) {
        temp_r3 = var_r4 >> 3U;
        var_ctr = temp_r3;
        if (temp_r3 != 0) {
            do {
                *(f32 *)((char *)unkspB0 + var_r6) = 0.0f;
                temp_r6 = var_r6 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6) = 0.0f;
                temp_r6_2 = temp_r6 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_2) = 0.0f;
                temp_r6_3 = temp_r6_2 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_3) = 0.0f;
                temp_r6_4 = temp_r6_3 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_4) = 0.0f;
                temp_r6_5 = temp_r6_4 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_5) = 0.0f;
                temp_r6_6 = temp_r6_5 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_6) = 0.0f;
                temp_r6_7 = temp_r6_6 - 4;
                *(f32 *)((char *)unkspB0 + temp_r6_7) = 0.0f;
                var_r6 = temp_r6_7 - 4;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_4;
            }
        } else {
block_4:
            var_ctr_2 = var_r4;
            do {
                *(f32 *)((char *)unkspB0 + var_r6) = 0.0f;
                var_r6 -= 4;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    temp_r9 = (void *)((char *)_spbuf32 + 64 + *(u32 *)((char *)_spbuf32 + 216));
    *( f32 *)((char*)_spbuf32 + 28) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 24) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 20) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 16) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0x8) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0x4) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0x0) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0x10) = (f32) (1.0f * *(f32*)((char*)(arg2)  + 0x0));
    *(f32*)((char*)(temp_r9)  + 0x14) = (f32) (1.0f * *(f32*)((char*)(arg2)  + 0x4));
    *(f32*)((char*)(temp_r9)  + 0x18) = (f32) (1.0f * *(f32*)((char*)(arg2)  + 0x8));
    *(void**)((char*)(temp_r9)  + 0x24) = *( void * *)((char*)_spbuf32 + 220);
    *(u32*)((char*)(temp_r9)  + 0x20) = 0;
    temp_r8 = (void *)((char *)_spbuf32 + 112 + *(u32 *)((char *)_spbuf32 + 216));
    *(f32*)((char*)(temp_r8)  + 0x8) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0x4) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0x0) = 0.0f;
    *(f32*)((char*)(temp_r8)  + 0x10) = (f32) (-1.0f * *(f32*)((char*)(arg2)  + 0x0));
    *(f32*)((char*)(temp_r8)  + 0x14) = (f32) (-1.0f * *(f32*)((char*)(arg2)  + 0x4));
    *(f32*)((char*)(temp_r8)  + 0x18) = (f32) (-1.0f * *(f32*)((char*)(arg2)  + 0x8));
    *(void**)((char*)(temp_r8)  + 0x24) = *( void * *)((char*)_spbuf32 + 220);
    *(u32*)((char*)(temp_r8)  + 0x20) = 0;
    temp_r7 = *( void * *)((char*)_spbuf32 + 216);
    temp_r8_2 = (void *)((char*)*( void * *)((char*)_spbuf32 + 220) + 1);
    *( void * *)((char*)_spbuf32 + 220) = temp_r8_2;
    *( void * *)((char*)_spbuf32 + 216) = (void *)((char*)temp_r7 + 0x30);
    *( void * *)((char*)_spbuf32 + 192) = temp_r8_2;
    *( void * *)((char*)_spbuf32 + 204) = temp_r8_2;
    fn_1_2A1058(arg1, &*(void **)((char *)_spbuf32 + 192), (void *)&unkspB0, (void *)((char *)_spbuf32 + 16), temp_r7, temp_r8_2, temp_r9, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *( void * *)((char*)_spbuf32 + 192) = *( void * *)((char*)_spbuf32 + 220);
    *( void * *)((char*)_spbuf32 + 204) = *( void * *)((char*)_spbuf32 + 220);
    fn_1_2A1058(arg3, &*(void **)((char *)_spbuf32 + 204), (void *)&unkspB0, (void *)((char *)_spbuf32 + 16), temp_r7, temp_r8_2, temp_r9, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    temp_f1 = 1.0f / *unkspB0;
    var_f0 = 0.0f;
    if ((u8) *(u8*)((char*)(arg4)  + 0x1) != 0) {
        temp_f4 = *(f32*)((char*)(arg4)  + 0x18);
        var_f6 = temp_f4 - var_f29;
        *(f32*)((char*)(arg4)  + 0x18) = (f32) ((*(f32*)((char*)(arg4)  + 0x14) * *(f32*)((char*)(arg0)  + 0x4)) + temp_f4);
        if (var_f6 > 3.1415927f) {
            var_f6 -= 6.2831855f;
            var_f29 += 6.2831855f;
        }
        if (var_f6 < -3.1415927f) {
            var_f6 += 6.2831855f;
            var_f29 -= 6.2831855f;
        }
        temp_f3 = *(f32*)((char*)(arg0)  + 0x8);
        temp_f2 = *(f32*)((char*)(arg4)  + 0x10);
        var_f0 = ((var_f6 * (0.8f * farg1) * temp_f3) - (farg2 * *( f32 *)((char*)_spbuf32 + 16))) * temp_f1;
        temp_f4_2 = (f32) fabsf(var_f0);
        if ((temp_f4_2 * temp_f3) > temp_f2) {
            temp_f4_3 = (temp_f2 / temp_f4_2) * *(f32*)((char*)(arg0)  + 0x4);
            var_f0 *= temp_f4_3;
            *(f32*)((char*)(arg4)  + 0x18) = (f32) -(((1.0f - temp_f4_3) * var_f6) - *(f32*)((char*)(arg4)  + 0x18));
        }
    }
    if ((u8) *(void**)((char*)(arg4)  + 0x0) != 0) {
        temp_f4_4 = *(f32*)((char*)(arg4)  + 0x8);
        temp_f3_2 = (((var_f0 * *unkspB0) + *( f32 *)((char*)_spbuf32 + 16)) * *(f32*)((char*)(arg0)  + 0x4)) + var_f29;
        if (temp_f3_2 > temp_f4_4) {
            var_f0 = -((temp_f1 * (farg1 * (*(f32*)((char*)(arg4)  + 0xc) * (temp_f3_2 - temp_f4_4)) * *(f32*)((char*)(arg0)  + 0x8))) - var_f0);
        } else {
            temp_f2_2 = *(f32*)((char*)(arg4)  + 0x4);
            if (temp_f3_2 < temp_f2_2) {
                var_f0 = -((temp_f1 * (farg1 * (*(f32*)((char*)(arg4)  + 0xc) * (temp_f3_2 - temp_f2_2)) * *(f32*)((char*)(arg0)  + 0x8))) - var_f0);
            }
        }
    }
    if (var_f0 != 0.0f) {
        *( f32 *)((char*)_spbuf32 + 0) = var_f0;
        fn_1_2A129C(arg1, &*( void * *)((char*)_spbuf32 + 192), &*( f32 *)((char*)_spbuf32 + 0));
        fn_1_2A129C(arg3, &*( void * *)((char*)_spbuf32 + 204), &*( f32 *)((char*)_spbuf32 + 0));
    }
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xb0, 0xb4, 0xbc, 0xd8], gap at: 0xc0. */
void fn_1_299694(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 _spbuf32[72];
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f0;
    s32 temp_r23;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r5_7;
    s32 var_r5;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4;
    void *temp_r3_2;
    void *temp_r5_8;
    void *temp_r7;

    temp_r23 = (4 * 1) - 1;
    temp_f31 = (*(f32*)((char*)(arg4)  + 0x8) * *(f32*)((char*)(arg5)  + 0x8)) + ((*(f32*)((char*)(arg4)  + 0x0) * *(f32*)((char*)(arg5)  + 0x0)) + (*(f32*)((char*)(arg4)  + 0x4) * *(f32*)((char*)(arg5)  + 0x4)));
    f32 *unkspB0 = (f32 *)((char *)_spbuf32 + 0xB0);
    *(void **)((char *)_spbuf32 + 0xA0) = (char *)_spbuf32 + 0xB0;
    *(s32 *)((char *)_spbuf32 + 0xA4) = 1;
    var_r5 = temp_r23 * 4;
    *(s32 *)((char *)_spbuf32 + 0xA8) = 1;
    var_r4 = temp_r23 + 1;
    *(s32 *)((char *)_spbuf32 + 0xAC) = 4;
    *(void **)((char *)_spbuf32 + 0xC8) = (char *)_spbuf32 + 32;
    *( void* *)((char*)_spbuf32 + 212) = &*( f32 *)((char*)_spbuf32 + 48);
    *(void **)((char *)_spbuf32 + 0xC4) = (char *)_spbuf32 + 64;
    *( void* *)((char*)_spbuf32 + 208) = &*( f32 *)((char*)_spbuf32 + 112);
    *( s32 *)((char*)_spbuf32 + 216) = 0;
    *( void * *)((char*)_spbuf32 + 220) = NULL;
    if (temp_r23 >= 0) {
        temp_r3 = var_r4 >> 3U;
        var_ctr = temp_r3;
        if (temp_r3 != 0) {
            do {
                *(f32 *)((char *)unkspB0 + var_r5) = 0.0f;
                temp_r5 = var_r5 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5) = 0.0f;
                temp_r5_2 = temp_r5 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_2) = 0.0f;
                temp_r5_3 = temp_r5_2 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_3) = 0.0f;
                temp_r5_4 = temp_r5_3 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_4) = 0.0f;
                temp_r5_5 = temp_r5_4 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_5) = 0.0f;
                temp_r5_6 = temp_r5_5 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_6) = 0.0f;
                temp_r5_7 = temp_r5_6 - 4;
                *(f32 *)((char *)unkspB0 + temp_r5_7) = 0.0f;
                var_r5 = temp_r5_7 - 4;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_4;
            }
        } else {
block_4:
            var_ctr_2 = var_r4;
            do {
                *(f32 *)((char *)unkspB0 + var_r5) = 0.0f;
                var_r5 -= 4;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    temp_r5_8 = &*( f32 *)((char*)_spbuf32 + 64) + *( s32 *)((char*)_spbuf32 + 216);
    *( f32 *)((char*)_spbuf32 + 28) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 24) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 20) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 16) = 0.0f;
    temp_f7 = *(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg1)  + 0x30);
    temp_f5 = *(f32*)((char*)(arg3)  + 0x4) - *(f32*)((char*)(arg1)  + 0x34);
    *(f32*)((char*)(temp_r5_8)  + 0x0) = (f32) (1.0f * *(f32*)((char*)(arg4)  + 0x0));
    temp_f3 = *(f32*)((char*)(arg3)  + 0x8) - *(f32*)((char*)(arg1)  + 0x38);
    *(f32*)((char*)(temp_r5_8)  + 0x4) = (f32) (1.0f * *(f32*)((char*)(arg4)  + 0x4));
    *(f32*)((char*)(temp_r5_8)  + 0x8) = (f32) (1.0f * *(f32*)((char*)(arg4)  + 0x8));
    temp_f2 = *(f32*)((char*)(temp_r5_8)  + 0x8);
    temp_f8 = *(f32*)((char*)(temp_r5_8)  + 0x4);
    temp_f9 = *(f32*)((char*)(temp_r5_8)  + 0x0);
    *(f32*)((char*)(temp_r5_8)  + 0x10) = (f32) ((temp_f5 * temp_f2) - (temp_f8 * temp_f3));
    *(f32*)((char*)(temp_r5_8)  + 0x14) = (f32) ((temp_f3 * temp_f9) - (temp_f2 * temp_f7));
    *(f32*)((char*)(temp_r5_8)  + 0x18) = (f32) ((temp_f7 * temp_f8) - (temp_f9 * temp_f5));
    *(void**)((char*)(temp_r5_8)  + 0x24) = *( void * *)((char*)_spbuf32 + 220);
    *(u32*)((char*)(temp_r5_8)  + 0x20) = 0;
    temp_r3_2 = &*( f32 *)((char*)_spbuf32 + 112) + *( s32 *)((char*)_spbuf32 + 216);
    temp_f6 = *(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg2)  + 0x30);
    temp_f4 = *(f32*)((char*)(arg3)  + 0x4) - *(f32*)((char*)(arg2)  + 0x34);
    *(f32*)((char*)(temp_r3_2)  + 0x0) = (f32) (-1.0f * *(f32*)((char*)(arg4)  + 0x0));
    temp_f2_2 = *(f32*)((char*)(arg3)  + 0x8) - *(f32*)((char*)(arg2)  + 0x38);
    *(f32*)((char*)(temp_r3_2)  + 0x4) = (f32) (-1.0f * *(f32*)((char*)(arg4)  + 0x4));
    *(f32*)((char*)(temp_r3_2)  + 0x8) = (f32) (-1.0f * *(f32*)((char*)(arg4)  + 0x8));
    temp_f1 = *(f32*)((char*)(temp_r3_2)  + 0x8);
    temp_f7_2 = *(f32*)((char*)(temp_r3_2)  + 0x4);
    temp_f8_2 = *(f32*)((char*)(temp_r3_2)  + 0x0);
    temp_f1_2 = temp_f1 * temp_f6;
    temp_f5_2 = (temp_f4 * temp_f1) - (temp_f7_2 * temp_f2_2);
    temp_f3_2 = (temp_f2_2 * temp_f8_2) - temp_f1_2;
    *(f32*)((char*)(temp_r3_2)  + 0x10) = temp_f5_2;
    temp_f2_3 = (temp_f6 * temp_f7_2) - (temp_f8_2 * temp_f4);
    *(f32*)((char*)(temp_r3_2)  + 0x14) = temp_f3_2;
    *(f32*)((char*)(temp_r3_2)  + 0x18) = temp_f2_3;
    *(void**)((char*)(temp_r3_2)  + 0x24) = *( void * *)((char*)_spbuf32 + 220);
    *(u32*)((char*)(temp_r3_2)  + 0x20) = 0;
    temp_r7 = (void *)((char*)*( void * *)((char*)_spbuf32 + 220) + 1);
    *( void * *)((char*)_spbuf32 + 220) = temp_r7;
    *(void **)((char *)_spbuf32 + 0xC0) = temp_r7;
    *( s32 *)((char*)_spbuf32 + 216) += 0x30;
    *( void * *)((char*)_spbuf32 + 204) = temp_r7;
    fn_1_2A1058(arg1, (void *)((char *)_spbuf32 + 0xC0), (void *)&unkspB0, (void *)((char *)_spbuf32 + 16), temp_r7, (void *)(*(u32 *)&temp_f1_2), (void *)(*(u32 *)&temp_f2_3), temp_f3_2, temp_f4, temp_f5_2, temp_f6, temp_f7_2, temp_f8_2, temp_f9, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *(void **)((char *)_spbuf32 + 0xC0) = *(void **)((char *)_spbuf32 + 220);
    *( void * *)((char*)_spbuf32 + 204) = *( void * *)((char*)_spbuf32 + 220);
    fn_1_2A1058(arg2, &*( void * *)((char*)_spbuf32 + 204), (void *)&unkspB0, (void *)((char *)_spbuf32 + 16), temp_r7, (void *)(*(u32 *)&temp_f1_2), (void *)(*(u32 *)&temp_f2_3), temp_f3_2, temp_f4, temp_f5_2, temp_f6, temp_f7_2, temp_f8_2, temp_f9, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    temp_f1_3 = 1.0f / *unkspB0;
    var_f0 = 0.0f;
    if ((u8) *(u8*)((char*)(arg6)  + 0x1) != 0) {
        temp_f4_2 = *(f32*)((char*)(arg6)  + 0x18);
        temp_f6_2 = temp_f31 - temp_f4_2;
        *(f32*)((char*)(arg6)  + 0x18) = (f32) ((*(f32*)((char*)(arg6)  + 0x14) * *(f32*)((char*)(arg0)  + 0x4)) + temp_f4_2);
        temp_f3_3 = *(f32*)((char*)(arg0)  + 0x8);
        temp_f2_4 = *(f32*)((char*)(arg6)  + 0x10);
        var_f0 = ((temp_f6_2 * (0.8f * farg0) * temp_f3_3) - (farg1 * *( f32 *)((char*)_spbuf32 + 16))) * temp_f1_3;
        temp_f4_3 = (f32) fabsf(var_f0);
        if ((temp_f4_3 * temp_f3_3) > temp_f2_4) {
            temp_f4_4 = (temp_f2_4 / temp_f4_3) * *(f32*)((char*)(arg0)  + 0x4);
            var_f0 *= temp_f4_4;
            *(f32*)((char*)(arg6)  + 0x18) = (f32) (((1.0f - temp_f4_4) * temp_f6_2) + *(f32*)((char*)(arg6)  + 0x18));
        }
    }
    if ((u8) *(void**)((char*)(arg6)  + 0x0) != 0) {
        temp_f4_5 = *(f32*)((char*)(arg6)  + 0x8);
        temp_f3_4 = -((((var_f0 * *unkspB0) + *( f32 *)((char*)_spbuf32 + 16)) * *(f32*)((char*)(arg0)  + 0x4)) - temp_f31);
        if (temp_f3_4 > temp_f4_5) {
            var_f0 += temp_f1_3 * (*(f32*)((char*)(arg6)  + 0xc) * (farg0 * (temp_f3_4 - temp_f4_5)) * *(f32*)((char*)(arg0)  + 0x8));
        } else {
            temp_f2_5 = *(f32*)((char*)(arg6)  + 0x4);
            if (temp_f3_4 < temp_f2_5) {
                var_f0 += temp_f1_3 * (*(f32*)((char*)(arg6)  + 0xc) * (farg0 * (temp_f3_4 - temp_f2_5)) * *(f32*)((char*)(arg0)  + 0x8));
            }
        }
    }
    if (var_f0 != 0.0f) {
        *( f32 *)((char*)_spbuf32 + 0) = var_f0;
        fn_1_2A129C(arg1, (void *)((char *)_spbuf32 + 0xC0), &*( f32 *)((char*)_spbuf32 + 0));
        fn_1_2A129C(arg2, &*( void * *)((char*)_spbuf32 + 204), &*( f32 *)((char*)_spbuf32 + 0));
    }
}
void fn_1_299B2C(void *arg0, void*arg1, void *arg2, f32 farg0, f32 farg1) {
    struct { f32 sp38; f32 sp3C; f32 sp40; f32 sp44; } at38; // contiguous in retail, read through its address
    f32 _cspbuf32[25];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 var_r4;
    s32 var_r4_2;
    u8 temp_r0;
    u8 temp_r0_3;
    void *temp_r29;
    void *temp_r30;
    void *temp_r31;
    void *var_r6;
    void *var_r6_2;

    temp_r29 = (void *)((char*)arg2 + 0x20);
    temp_r31 = *(void **)((char*)(arg0)  + 0xc);
    temp_r30 = *(void **)((char*)(arg0)  + 0x10);
    *(f32*)((char*)(arg2)  + 0x2c) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x28) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x24) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x20) = 0.0f;
    temp_r0 = *(u8*)((char*)(temp_r31)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r6 = *(void **)((char*)(temp_r29)  + 0x264);
        var_r4 = *(u32*)((char*)(temp_r29)  + 0x260) - 1;
        do {
            var_r4 -= 1;
            temp_f0 = (*(f32*)((char*)(var_r6)  + 0x0) * *(f32*)((char*)(temp_r31)  + 0x60)) + (*(f32*)((char*)(var_r6)  + 0x4) * *(f32*)((char*)(temp_r31)  + 0x64));
            temp_f4 = *(f32*)((char*)(var_r6)  + 0x8);
            temp_f5 = (*(f32*)((char*)(var_r6)  + 0x18) * *(f32*)((char*)(temp_r31)  + 0x78)) + ((*(f32*)((char*)(var_r6)  + 0x10) * *(f32*)((char*)(temp_r31)  + 0x70)) + (*(f32*)((char*)(var_r6)  + 0x14) * *(f32*)((char*)(temp_r31)  + 0x74)));
            temp_r0_2 = *(u32*)((char*)(var_r6)  + 0x24) * 4;
            var_r6 = (void *)((char*)(void *)((char*)var_r6 + 0x30));
            *(f32 *)((char *)temp_r29 + temp_r0_2) = *(f32 *)((char *)temp_r29 + temp_r0_2) + (temp_f5 + ((temp_f4 * *(f32*)((char*)(temp_r31)  + 0x68)) + temp_f0));
        } while (var_r4 >= 0);
    }
    temp_r0_3 = *(u8*)((char*)(temp_r30)  + 0x18);
    if ((((s32) ((temp_r0_3 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_3 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r6_2 = *(void **)((char*)(temp_r29)  + 0x270);
        var_r4_2 = *(u32*)((char*)(temp_r29)  + 0x26c) - 1;
        do {
            var_r4_2 -= 1;
            temp_f0_2 = (*(f32*)((char*)(var_r6_2)  + 0x0) * *(f32*)((char*)(temp_r30)  + 0x60)) + (*(f32*)((char*)(var_r6_2)  + 0x4) * *(f32*)((char*)(temp_r30)  + 0x64));
            temp_f4_2 = *(f32*)((char*)(var_r6_2)  + 0x8);
            temp_f5_2 = (*(f32*)((char*)(var_r6_2)  + 0x18) * *(f32*)((char*)(temp_r30)  + 0x78)) + ((*(f32*)((char*)(var_r6_2)  + 0x10) * *(f32*)((char*)(temp_r30)  + 0x70)) + (*(f32*)((char*)(var_r6_2)  + 0x14) * *(f32*)((char*)(temp_r30)  + 0x74)));
            temp_r0_4 = *(u32*)((char*)(var_r6_2)  + 0x24) * 4;
            var_r6_2 = (void *)((char*)(void *)((char*)var_r6_2 + 0x30));
            *(f32 *)((char *)temp_r29 + temp_r0_4) = *(f32 *)((char *)temp_r29 + temp_r0_4) + (temp_f5_2 + ((temp_f4_2 * *(f32*)((char*)(temp_r30)  + 0x68)) + temp_f0_2));
        } while (var_r4_2 >= 0);
    }
    *( void* *)((char*)_cspbuf32 + 32) = &at38.sp38;
    ((s32*)_cspbuf32)[9] = 4;
    ((s32*)_cspbuf32)[10] = 4;
    temp_f4_3 = -1.0f * *(f32*)((char*)(arg0)  + 0x1c);
    temp_f3 = *(f32*)((char*)(arg0)  + 0x18) * farg0;
    temp_f2 = temp_f4_3 * farg1;
    at38.sp44 = (*(f32*)((char*)(arg2)  + 0x1c) * temp_f3) + (temp_f2 * *(f32*)((char*)(temp_r29)  + 0xc));
    at38.sp40 = (*(f32*)((char*)(arg2)  + 0x18) * temp_f3) + (temp_f2 * *(f32*)((char*)(temp_r29)  + 0x8));
    at38.sp3C = (*(f32*)((char*)(arg2)  + 0x14) * temp_f3) + (temp_f2 * *(f32*)((char*)(temp_r29)  + 0x4));
    temp_f1 = *(f32*)((char*)(arg2)  + 0x10);
    *( void* *)((char*)_cspbuf32 + 0) = _cspbuf32 + 4;
    ((s32*)_cspbuf32)[1] = 4;
    ((s32*)_cspbuf32)[2] = 4;
    at38.sp38 = (temp_f1 * temp_f3) + (temp_f2 * *(f32*)((char*)(arg2)  + 0x20));
    fn_1_299EAC((f32 *)((char *)temp_r29 + 0x210), (f32 **)(&*(void **)((char *)_cspbuf32 + 32)), (f32 **)(&*(void **)((char *)_cspbuf32 + 0)), &lbl_1_rodata_1B4F4, 4, temp_f1, temp_f2, temp_f3, temp_f4_3);
    fn_1_2A129C(temp_r31, (void *)((char *)temp_r29 + 0x260), (void *)(*(u32 *)((char *)_cspbuf32 + 0)));
    fn_1_2A129C(temp_r30, (void *)((char *)temp_r29 + 0x26C), (void *)(*(u32 *)((char *)_cspbuf32 + 0)));
}
void fn_1_299D70(void*arg0) {
    f32 _spbuf32[161];
    *( void* *)((char*)_spbuf32 + 0) = (void *)((char *)_spbuf32 + 16);
    *( f32 *)((char*)_spbuf32 + 4) = 4;
    *( f32 *)((char*)_spbuf32 + 8) = 4;
    *( void* *)((char*)_spbuf32 + 560) = &*( f32 *)((char*)_spbuf32 + 576);
    *( f32 *)((char*)_spbuf32 + 564) = 4;
    *( f32 *)((char*)_spbuf32 + 568) = 4;
    *( f32 *)((char*)_spbuf32 + 572) = 4;
    fn_1_2987BC(&*(void **)((char *)_spbuf32 + 0), (void *)4, (void *)((char *)_spbuf32 + 16), 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

}
