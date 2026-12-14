// REL unit .text 0x29FAD4..0x29F8B8 (carved from auto/tu_29fad4):
// fn_1_29FAD4 gated item integrals with fn_1_2A129C updates;
// fn_1_29FCA8 zero-step build via fn_1_29FD04; fn_1_29FD04
// history interpolation with fn_1_297B50/fn_1_2A1058 passes.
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

extern float __float_nan;


extern float lbl_1_rodata_1B8D4;

extern "C" {
void fn_1_29FAD4(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_29FCA8(void *arg0, void *arg1);
s32 fn_1_29FD04(void *arg0, void *arg1, void *arg2, s32 arg3, void *arg4, f32 farg0, f32 farg1);
void fn_1_297AD4(void *arg0, void *arg1, void *arg2);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
s32 fn_1_2A1058(void *, void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 fn_1_2A129C(void *item, void *srcBase, void *vecBuf);

void fn_1_29FAD4(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1) {
    f32 _spbuf32[17];
    f32 *temp_r6_2;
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
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r0;
    u8 temp_r0_3;
    void *temp_r31;
    void *temp_r6;
    void *var_r7;
    void *var_r7_2;

    *(f32*)((char*)(arg2)  + 0x0) = 0.0f;
    temp_r6 = *(void **)((char*)(arg0)  + 0xc);
    temp_r31 = *(void **)((char*)(arg0)  + 0x10);
    temp_r0 = *(u8*)((char*)(temp_r6)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r7 = *(void **)((char*)(arg2)  + 0xb4);
        var_r5 = *(u32*)((char*)(arg2)  + 0xb0) - 1;
        do {
            var_r5 -= 1;
            temp_f0 = (*(f32*)((char*)(var_r7)  + 0x0) * *(f32*)((char*)(temp_r6)  + 0x60)) + (*(f32*)((char*)(var_r7)  + 0x4) * *(f32*)((char*)(temp_r6)  + 0x64));
            temp_f4 = *(f32*)((char*)(var_r7)  + 0x8);
            temp_f5 = (*(f32*)((char*)(var_r7)  + 0x18) * *(f32*)((char*)(temp_r6)  + 0x78)) + ((*(f32*)((char*)(var_r7)  + 0x10) * *(f32*)((char*)(temp_r6)  + 0x70)) + (*(f32*)((char*)(var_r7)  + 0x14) * *(f32*)((char*)(temp_r6)  + 0x74)));
            temp_r0_2 = *(u32*)((char*)(var_r7)  + 0x24) * 4;
            var_r7 = (void *)((char*)(void *)((char*)var_r7 + 0x30));
            *(f32 *)((char *)arg2 + temp_r0_2) = *(f32 *)((char *)arg2 + temp_r0_2) + (temp_f5 + ((temp_f4 * *(f32*)((char*)(temp_r6)  + 0x68)) + temp_f0));
        } while (var_r5 >= 0);
    }
    temp_r0_3 = *(u8*)((char*)(temp_r31)  + 0x18);
    if ((((s32) ((temp_r0_3 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_3 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r7_2 = *(void **)((char*)(arg2)  + 0xc0);
        var_r5_2 = *(u32*)((char*)(arg2)  + 0xbc) - 1;
        do {
            var_r5_2 -= 1;
            temp_f0_2 = (*(f32*)((char*)(var_r7_2)  + 0x0) * *(f32*)((char*)(temp_r31)  + 0x60)) + (*(f32*)((char*)(var_r7_2)  + 0x4) * *(f32*)((char*)(temp_r31)  + 0x64));
            temp_f4_2 = *(f32*)((char*)(var_r7_2)  + 0x8);
            temp_f5_2 = (*(f32*)((char*)(var_r7_2)  + 0x18) * *(f32*)((char*)(temp_r31)  + 0x78)) + ((*(f32*)((char*)(var_r7_2)  + 0x10) * *(f32*)((char*)(temp_r31)  + 0x70)) + (*(f32*)((char*)(var_r7_2)  + 0x14) * *(f32*)((char*)(temp_r31)  + 0x74)));
            temp_r0_4 = *(u32*)((char*)(var_r7_2)  + 0x24) * 4;
            var_r7_2 = (void *)((char*)(void *)((char*)var_r7_2 + 0x30));
            *(f32 *)((char *)arg2 + temp_r0_4) = *(f32 *)((char *)arg2 + temp_r0_4) + (temp_f5_2 + ((temp_f4_2 * *(f32*)((char*)(temp_r31)  + 0x68)) + temp_f0_2));
        } while (var_r5_2 >= 0);
    }
    temp_f4_3 = farg0 * *(f32*)((char*)(arg0)  + 0x40);
    temp_r6_2 = *(f32 **)((char*)(arg2)  + 0x90);
    temp_f2 = temp_f4_3 * *(f32*)((char*)(arg1)  + 0x8);
    temp_f3 = *(f32*)((char*)(arg2)  + 0xd0);
    temp_f1 = (temp_f3 * temp_f2) - (*(f32*)((char*)(arg2)  + 0x0) * (farg1 * *(f32*)((char*)(arg0)  + 0x44)));
    *( f32 *)((char*)_spbuf32 + 0) = temp_f1 * *temp_r6_2;
    fn_1_2A129C(temp_r6, (void *)((char*)arg2 + 0xB0), &*( f32 *)((char*)_spbuf32 + 0));
    fn_1_2A129C(temp_r31, (void *)((char*)arg2 + 0xBC), &*( f32 *)((char*)_spbuf32 + 0));
}
void fn_1_29FCA8(void *arg0, void *arg1) {
    char local[0xF0];
    *(void **)(local + 0xA0) = local + 0xB0;
    *(s32 *)(local + 0xA4) = 1;
    *(s32 *)(local + 0xA8) = 1;
    *(s32 *)(local + 0xAC) = 4;
    fn_1_29FD04(arg0, arg1, local + 0x10, 1, local + 0xB0, lbl_1_rodata_1B8D4, lbl_1_rodata_1B8D4);
}
s32 fn_1_29FD04(void *arg0, void *arg1, void *arg2, s32 arg3, void *arg4, f32 farg0, f32 farg1) {
    void* var_r5_2;
    f32 *temp_r6;
    f32 *temp_r6_2;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_r4;
    f32 var_f7;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3;
    s32 temp_r7_2;
    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;
    void *temp_r25;
    void *temp_r29;
    void *temp_r30;
    void *temp_r7;
    void *temp_r9;

    char _framebuf[0x160];
    temp_r1 = _framebuf;
    if (arg2 != NULL) {
        *(void **)((char *)arg2 + 0x90) = (f32 *) ((void*)((char*)arg2 + 0xA0));
        *(u32*)((char*)(arg2)  + 0x94) = 1;
        *(u32*)((char*)(arg2)  + 0x98) = 1;
        *(void**)((char*)(temp_r1)  + 0x44) = temp_r1;
        *(u32*)((char*)(arg2)  + 0x9c) = 4;
    }
    temp_r30 = *(void **)((char*)(arg0)  + 0xc);
    temp_r29 = *(void **)((char*)(arg0)  + 0x10);
    fn_1_297B50((void *)((char *)temp_r1 + 0xB0), temp_r30, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297AD4((void *)((char*)temp_r1 + 0x50), (void *)((char*)temp_r1 + 0xB0), (void*)((char*)arg0 + 0x20));
    fn_1_297B50((void *)((char *)temp_r1 + 0x70), temp_r29, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297AD4((void *)((char*)temp_r1 + 0x60), (void *)((char*)temp_r1 + 0x70), (void*)((char*)arg0 + 0x30));
    temp_f5 = *(f32*)((char*)(temp_r1)  + 0x64) - *(f32*)((char*)(temp_r1)  + 0x54);
    temp_f6 = *(f32*)((char*)(temp_r1)  + 0x60) - *(f32*)((char*)(temp_r1)  + 0x50);
    temp_f4 = *(f32*)((char*)(temp_r1)  + 0x68) - *(f32*)((char*)(temp_r1)  + 0x58);
    var_f7 = (temp_f4 * temp_f4) + ((temp_f6 * temp_f6) + (temp_f5 * temp_f5));
    if (var_f7 > 0.0f) {
        temp_f1 = __frsqrte(var_f7);
        temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f7 * (temp_f1 * temp_f1)) - 3.0);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f7 * (temp_f1_2 * temp_f1_2)) - 3.0);
        var_f7 = (f32) ((f64) var_f7 * (0.5 * temp_f1_3 * -(((f64) var_f7 * (temp_f1_3 * temp_f1_3)) - 3.0)));
    } else if (var_f7 < 0.0f) {
        var_f7 = __float_nan;
    } else {
        *(f32*)((char*)(temp_r1)  + 0x10) = var_f7;
        temp_r4 = *(f32*)((char*)(temp_r1)  + 0x10);
        temp_r3 = *( s32* )&temp_r4 & 0x7F800000;
        switch (temp_r3) {                          /* irregular */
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
    temp_f1_4 = 1.0f / var_f7;
    temp_r0 = (void*)((char*)arg2 + 0x60);
    *(f32*)((char*)(arg2)  + 0xd0) = (f32) (var_f7 - *(f32*)((char*)(arg0)  + 0x48));
    *(void **)((char *)arg2 + 0xb8) = (void *) ((void*)((char*)arg2 + 0x10));
    *(void **)((char *)arg2 + 0xc4) = (void *) ((void*)((char*)arg2 + 0x20));
    temp_f10 = temp_f6 * temp_f1_4;
    temp_f9 = temp_f5 * temp_f1_4;
    *(void **)((char *)arg2 + 0xb4) = (void *) ((void*)((char*)arg2 + 0x30));
    temp_f8 = temp_f4 * temp_f1_4;
    *(void**)((char*)(arg2)  + 0xc0) = temp_r0;
    *(u32*)((char*)(arg2)  + 0xc8) = 0;
    *(u32*)((char*)(arg2)  + 0xcc) = 0;
    var_r5 = (*(u32*)((char*)(arg2)  + 0x9c) * *(u32*)((char*)(arg2)  + 0x94)) - 1;
    var_r6 = var_r5 * 4;
loop_21:
    if (var_r5 >= 0) {
        var_r5 -= 1;
        *(f32 *)((char *)(*(void **)((char *)arg2 + 0x90)) + var_r6) = 0.0f;
        var_r6 -= 4;
        goto loop_21;
    }
    var_r5_2 = arg2;
    var_r4 = 0;
loop_24:
    if (var_r4 >= 0) {
        var_r4 -= 1;
        *(f32*)((char*)(var_r5_2)  + 0xc) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x8) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x4) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x0) = 0.0f;
        var_r5_2 = (void*)((char*)(void*)((char*)var_r5_2 + 0x10));
        goto loop_24;
    }
    temp_r9 = (void *)((char *)arg2 + *(u32 *)((char *)arg2 + 0xc8));
    temp_f11 = *(f32*)((char*)(temp_r1)  + 0x50) - *(f32*)((char*)(temp_r30)  + 0x30);
    temp_f7 = *(f32*)((char*)(temp_r1)  + 0x54) - *(f32*)((char*)(temp_r30)  + 0x34);
    *(f32*)((char*)(temp_r9)  + 0x30) = (f32) (1.0f * temp_f10);
    temp_f5_2 = *(f32*)((char*)(temp_r1)  + 0x58) - *(f32*)((char*)(temp_r30)  + 0x38);
    *(f32*)((char*)(temp_r9)  + 0x34) = (f32) (1.0f * temp_f9);
    *(f32*)((char*)(temp_r9)  + 0x38) = (f32) (1.0f * temp_f8);
    temp_f4_2 = *(f32*)((char*)(temp_r9)  + 0x38);
    temp_f9_2 = *(f32*)((char*)(temp_r9)  + 0x34);
    temp_f10_2 = *(f32*)((char*)(temp_r9)  + 0x30);
    *(f32*)((char*)(temp_r9)  + 0x40) = (f32) ((temp_f7 * temp_f4_2) - (temp_f9_2 * temp_f5_2));
    *(f32*)((char*)(temp_r9)  + 0x44) = (f32) ((temp_f5_2 * temp_f10_2) - (temp_f4_2 * temp_f11));
    *(f32*)((char*)(temp_r9)  + 0x48) = (f32) ((temp_f11 * temp_f9_2) - (temp_f10_2 * temp_f7));
    *(u32 *)((char *)temp_r9 + 0x54) = *(u32 *)((char *)arg2 + 0xcc);
    *(u32*)((char*)(temp_r9)  + 0x50) = 0;
    temp_r7 = (void *)((char *)temp_r0 + *(u32 *)((char *)arg2 + 0xc8));
    temp_f7_2 = *(f32*)((char*)(temp_r1)  + 0x50) - *(f32*)((char*)(temp_r29)  + 0x30);
    temp_f5_3 = *(f32*)((char*)(temp_r1)  + 0x54) - *(f32*)((char*)(temp_r29)  + 0x34);
    *(f32*)((char*)(temp_r7)  + 0x0) = (f32) (-1.0f * temp_f10);
    temp_f2 = *(f32*)((char*)(temp_r1)  + 0x58) - *(f32*)((char*)(temp_r29)  + 0x38);
    *(f32*)((char*)(temp_r7)  + 0x4) = (f32) (-1.0f * temp_f9);
    *(f32*)((char*)(temp_r7)  + 0x8) = (f32) (-1.0f * temp_f8);
    temp_f1_5 = *(f32*)((char*)(temp_r7)  + 0x8);
    temp_f6_2 = *(f32*)((char*)(temp_r7)  + 0x4);
    temp_f8_2 = *(f32*)((char*)(temp_r7)  + 0x0);
    temp_f1_6 = temp_f1_5 * temp_f7_2;
    temp_f4_3 = (temp_f5_3 * temp_f1_5) - (temp_f6_2 * temp_f2);
    temp_f3 = (temp_f2 * temp_f8_2) - temp_f1_6;
    *(f32*)((char*)(temp_r7)  + 0x10) = temp_f4_3;
    temp_f2_2 = (temp_f7_2 * temp_f6_2) - (temp_f8_2 * temp_f5_3);
    *(f32*)((char*)(temp_r7)  + 0x14) = temp_f3;
    *(f32*)((char*)(temp_r7)  + 0x18) = temp_f2_2;
    *(u32*)((char*)(temp_r7)  + 0x24) = (s32) *(u32*)((char*)(arg2)  + 0xcc);
    *(u32*)((char*)(temp_r7)  + 0x20) = 0;
    *(u32*)((char*)(arg2)  + 0xcc) = (s32) (*(char**)((char*)(arg2)  + 0xcc) + 1);
    temp_r7_2 = *(u32*)((char*)(arg2)  + 0xc8);
    *(u32*)((char*)(arg2)  + 0xc8) = (s32) (temp_r7_2 + 0x30);
    *(u32*)((char*)(arg2)  + 0xb0) = (s32) *(u32*)((char*)(arg2)  + 0xcc);
    *(u32*)((char*)(arg2)  + 0xbc) = (s32) *(u32*)((char*)(arg2)  + 0xcc);
    fn_1_2A1058(temp_r30, (void*)((char*)arg2 + 0xB0), (void*)((char*)arg2 + 0x90), arg2, (void *)(u32)temp_r7_2, (void *)0, temp_r9, temp_f1_6, temp_f2_2, temp_f3, temp_f4_3, temp_f5_3, temp_f6_2, temp_f7_2, temp_f8_2, temp_f9_2, temp_f10_2, temp_f11, 0.0f, 0.0f);
    temp_r25 = (void*)((char*)arg2 + 0xBC);
    *(u32*)((char*)(arg2)  + 0xb0) = (s32) *(u32*)((char*)(arg2)  + 0xcc);
    *(u32*)((char*)(arg2)  + 0xbc) = (s32) *(u32*)((char*)(arg2)  + 0xcc);
    fn_1_2A1058(temp_r29, temp_r25, (void *)((char *)arg2 + 0x90), arg2, (void *)(u32)temp_r7_2, (void *)0, temp_r9, temp_f1_6, temp_f2_2, temp_f3, temp_f4_3, temp_f5_3, temp_f6_2, temp_f7_2, temp_f8_2, temp_f9_2, temp_f10_2, temp_f11, 0.0f, 0.0f);
    temp_r6 = *(f32 **)((char*)(arg2)  + 0x90);
    *temp_r6 = 1.0f / *temp_r6;
    temp_r6_2 = *(f32 **)((char*)(arg2)  + 0x90);
    temp_f2_3 = farg0 * *(f32*)((char*)(arg0)  + 0x40) * *(f32*)((char*)(arg1)  + 0x8);
    temp_f3_2 = *(f32*)((char*)(arg2)  + 0xd0);
    temp_f1_7 = (temp_f3_2 * temp_f2_3) - (*(f32*)((char*)(arg2)  + 0x0) * (farg1 * *(f32*)((char*)(arg0)  + 0x44)));
    *(f32*)((char*)(temp_r1)  + 0x20) = (f32) (temp_f1_7 * *temp_r6_2);
    fn_1_2A129C(temp_r30, (void*)((char*)arg2 + 0xB0), (void *)((char*)temp_r1 + 0x20));
    fn_1_2A129C(temp_r29, temp_r25, (void *)((char*)temp_r1 + 0x20));
    return 0xE0;
}

}
