// REL unit .text 0x299EAC..0x29A764 (carved from auto/tu_299eac):
// matrix/vector builders over the +0x34-style arrays with
// fn_1_29A1CC registration, fn_1_2A129C vec updates and the
// cross-product normalise in fn_1_29A4F0's caller chain.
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



extern "C" {
void fn_1_299EAC(void *arg0, s32 *arg1, void *arg2, void*arg3, void*arg4);
s32 fn_1_29A0C4(void *arg0);
void fn_1_29A1CC(s32 arg0, s32 arg1, s32 arg2, f32 *arg3, void*arg4, void*arg5, void*arg6, void*arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
s32 fn_1_29A4F0(void *arg0);
s32 fn_1_29A5B0(void *arg0, f32 farg0);

void fn_1_299EAC(void *arg0, s32 *arg1, void *arg2, void*arg3, void*arg4) {
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r17;
    s32 temp_r19;
    s32 temp_r21;
    s32 temp_r23;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 var_ctr_2;
    s32 var_r10;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r27;
    s32 var_r7;
    s32 var_r8;
    u32 var_ctr;

    temp_r29 = *(u32*)((char*)(arg0)  + 0x4);
    var_r7 = *(u32*)((char*)(arg2)  + 0x4) - 1;
    var_r8 = var_r7 * 4;
    do {
        var_r7 -= 1;
        *(f32 *)((char *)(*(void **)((char *)arg2 + 0x0)) + var_r8) = 0.0f;
        var_r8 -= 4;
    } while (var_r7 >= 0);
    var_r25 = 0;
    var_r26 = 0;
loop_10:
    if (var_r25 < (s32) *(u32*)((char*)(arg0)  + 0x8)) {
        var_r24 = 0;
        if (temp_r29 > 0) {
            temp_r7 = temp_r29 - 8;
            if (temp_r29 > 8) {
                temp_r30 = *(u32*)((char*)(arg0)  + 0x0);
                temp_r12 = *arg1;
                var_r27 = 0;
                var_ctr = (u32) (temp_r7 + 7) >> 3U;
                if (temp_r7 > 0) {
                    do {
                        temp_r10 = var_r24 + (var_r25 * *(u32*)((char*)(arg0)  + 0xc));
                        temp_r9 = *(u32*)((char*)(arg2)  + 0x0);
                        temp_r10_2 = var_r27 + 4;
                        *(f32 *)((char *)temp_r9 + var_r27) = (*(f32 *)((char *)temp_r30 + (temp_r10 * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r9 + var_r27);
                        temp_r8 = var_r27 + 8;
                        temp_r11 = *(u32*)((char*)(arg2)  + 0x0);
                        temp_r6 = var_r27 + 0xC;
                        temp_r17 = var_r27 + 0x10;
                        temp_r19 = var_r27 + 0x14;
                        temp_f0 = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 1) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r11 + temp_r10_2);
                        temp_r21 = var_r27 + 0x18;
                        temp_r23 = var_r27 + 0x1C;
                        var_r27 += 0x20;
                        var_r24 += 8;
                        *(f32 *)((char *)temp_r11 + temp_r10_2) = temp_f0;
                        temp_r10_3 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r10_3 + temp_r8) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 2) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r10_3 + temp_r8);
                        temp_r8_2 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r8_2 + temp_r6) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 3) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r8_2 + temp_r6);
                        temp_r6_2 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r6_2 + temp_r17) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 4) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r6_2 + temp_r17);
                        temp_r6_3 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r6_3 + temp_r19) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 5) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r6_3 + temp_r19);
                        temp_r6_4 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r6_4 + temp_r21) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 6) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r6_4 + temp_r21);
                        temp_r6_5 = *(u32*)((char*)(arg2)  + 0x0);
                        *(f32 *)((char *)temp_r6_5 + temp_r23) = (*(f32 *)((char *)temp_r30 + ((temp_r10 + 7) * 4)) * *(f32 *)((char *)var_r26 + temp_r12)) + *(f32 *)((char *)temp_r6_5 + temp_r23);
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            var_r10 = var_r24 * 4;
            var_ctr_2 = temp_r29 - var_r24;
            if (var_r24 < temp_r29) {
                do {
                    temp_r6_6 = *(u32*)((char*)(arg2)  + 0x0);
                    temp_f2 = *(f32 *)((char *)(*(void **)((char *)arg0 + 0x0)) + ((var_r24 + (var_r25 * *(s32 *)((char *)arg0 + 0xc))) * 4));
                    var_r24 += 1;
                    *(f32 *)((char *)temp_r6_6 + var_r10) = (temp_f2 * *(f32 *)((char *)var_r26 + *arg1)) + *(f32 *)((char *)temp_r6_6 + var_r10);
                    var_r10 += 4;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        var_r26 += 4;
        var_r25 += 1;
        goto loop_10;
    }
}
s32 fn_1_29A0C4(void *arg0) {
    f32 _cspbuf32[52];
    f32 sp8;

    fn_1_29A1CC((s32)((void *)((char *)arg0 + 0x10)), 8, 5, &sp8, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    *(f32*)((char*)(arg0)  + 0x10) = sp8;
    *(f32*)((char*)(arg0)  + 0x14) = *( f32 *)((char*)_cspbuf32 + 0);
    *(f32*)((char*)(arg0)  + 0x18) = *( f32 *)((char*)_cspbuf32 + 4);
    *(f32*)((char*)(arg0)  + 0x1c) = *( f32 *)((char*)_cspbuf32 + 8);
    *(f32*)((char*)(arg0)  + 0x20) = *( f32 *)((char*)_cspbuf32 + 12);
    *(f32*)((char*)(arg0)  + 0x30) = *( f32 *)((char*)_cspbuf32 + 28);
    *(f32*)((char*)(arg0)  + 0x34) = *( f32 *)((char*)_cspbuf32 + 32);
    *(f32*)((char*)(arg0)  + 0x38) = *( f32 *)((char*)_cspbuf32 + 36);
    *(f32*)((char*)(arg0)  + 0x3c) = *( f32 *)((char*)_cspbuf32 + 40);
    *(f32*)((char*)(arg0)  + 0x40) = *( f32 *)((char*)_cspbuf32 + 44);
    *(f32*)((char*)(arg0)  + 0x50) = *( f32 *)((char*)_cspbuf32 + 60);
    *(f32*)((char*)(arg0)  + 0x54) = *( f32 *)((char*)_cspbuf32 + 64);
    *(f32*)((char*)(arg0)  + 0x58) = *( f32 *)((char*)_cspbuf32 + 68);
    *(f32*)((char*)(arg0)  + 0x5c) = *( f32 *)((char*)_cspbuf32 + 72);
    *(f32*)((char*)(arg0)  + 0x60) = *( f32 *)((char*)_cspbuf32 + 76);
    *(f32*)((char*)(arg0)  + 0x70) = *( f32 *)((char*)_cspbuf32 + 92);
    *(f32*)((char*)(arg0)  + 0x74) = *( f32 *)((char*)_cspbuf32 + 96);
    *(f32*)((char*)(arg0)  + 0x78) = *( f32 *)((char*)_cspbuf32 + 100);
    *(f32*)((char*)(arg0)  + 0x7c) = *( f32 *)((char*)_cspbuf32 + 104);
    *(f32*)((char*)(arg0)  + 0x80) = *( f32 *)((char*)_cspbuf32 + 108);
    *(f32*)((char*)(arg0)  + 0x90) = *( f32 *)((char*)_cspbuf32 + 124);
    *(f32*)((char*)(arg0)  + 0x94) = *( f32 *)((char*)_cspbuf32 + 128);
    *(f32*)((char*)(arg0)  + 0x98) = *( f32 *)((char*)_cspbuf32 + 132);
    *(f32*)((char*)(arg0)  + 0x9c) = *( f32 *)((char*)_cspbuf32 + 136);
    *(f32*)((char*)(arg0)  + 0xa0) = *( f32 *)((char*)_cspbuf32 + 140);
    return 0;
}
void fn_1_29A1CC(s32 arg0, s32 arg1, s32 arg2, f32 *arg3, void*arg4, void*arg5, void*arg6, void*arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 *temp_r12;
    f32 *temp_r9;
    f32 *temp_r9_2;
    f32 *temp_r9_3;
    f32 *temp_r9_4;
    f32 *temp_r9_5;
    f32 *temp_r9_6;
    f32 *temp_r9_7;
    f32 *var_r27;
    f32 *var_r28;
    f32 *var_r4;
    f32 *var_r4_2;
    f32 *var_r6;
    f32 *var_r7_4;
    f32 *var_r7_5;
    f32 *var_r8;
    f32 *var_r8_2;
    f32 *var_r8_3;
    f32 *var_r8_4;
    f32 *var_r8_5;
    f32 *var_r9;
    f32 *var_r9_4;
    f32 *var_r9_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f3;
    f32 temp_f4;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9_8;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r10_3;
    s32 var_r11;
    s32 var_r12;
    s32 var_r29;
    s32 var_r30;
    s32 var_r31;
    s32 var_r31_2;
    s32 var_r3;
    s32 var_r7_3;
    s32 var_r8_6;
    s32 var_r9_2;
    s32 var_r9_3;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_r7;
    u32 var_r7_2;

    var_r3 = arg0;
    var_r6 = arg3;
    temp_r7 = (arg2 * (arg1 >> 1)) - 1;
    var_r8 = var_r6;
    var_r7 = temp_r7 + 1;
    if (temp_r7 >= 0) {
        temp_r0 = var_r7 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                *(f32*)((char*)(var_r8)  + 0x0) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x4) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x8) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0xc) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x10) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x14) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x18) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x1c) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x20) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x24) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x28) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x2c) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x30) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x34) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x38) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x3c) = 0.0f;
                var_r8 = (f32 *)((char*)(f32 *)((char*)var_r8 + 0x40));
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r7 &= 7;
            if (var_r7 != 0) {
                goto block_4;
            }
        } else {
block_4:
            var_ctr_2 = var_r7;
            do {
                *(f32*)((char*)(var_r8)  + 0x0) = 0.0f;
                *(f32*)((char*)(var_r8)  + 0x4) = 0.0f;
                var_r8 = (f32 *)((char*)(f32 *)((char*)var_r8 + 8));
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    temp_r10 = arg2 - 1;
    var_r9 = var_r6;
    temp_r8 = (arg1 + 1) * 4;
    var_r7_2 = temp_r10 + 1;
    if (temp_r10 >= 0) {
        temp_r0_2 = var_r7_2 >> 3U;
        var_ctr_3 = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                *var_r9 = 1.0f;
                temp_r9 = (f32 *)((char*)var_r9 + temp_r8);
                *temp_r9 = 1.0f;
                temp_r9_2 = (f32 *)((char*)temp_r9 + temp_r8);
                *temp_r9_2 = 1.0f;
                temp_r9_3 = (f32 *)((char*)temp_r9_2 + temp_r8);
                *temp_r9_3 = 1.0f;
                temp_r9_4 = (f32 *)((char*)temp_r9_3 + temp_r8);
                *temp_r9_4 = 1.0f;
                temp_r9_5 = (f32 *)((char*)temp_r9_4 + temp_r8);
                *temp_r9_5 = 1.0f;
                temp_r9_6 = (f32 *)((char*)temp_r9_5 + temp_r8);
                *temp_r9_6 = 1.0f;
                temp_r9_7 = (f32 *)((char*)temp_r9_6 + temp_r8);
                *temp_r9_7 = 1.0f;
                var_r9 = (f32 *)((char*)temp_r9_7 + temp_r8);
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
            var_r7_2 &= 7;
            if (var_r7_2 != 0) {
                goto block_10;
            }
        } else {
block_10:
            var_ctr_4 = var_r7_2;
            do {
                *var_r9 = 1.0f;
                var_r9 += temp_r8;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
        }
    }
    var_r7_3 = 0;
    var_r10 = 0;
    temp_r11 = arg1 * 4;
    var_r30 = 0;
loop_25:
    if (var_r30 < arg2) {
        temp_r12 = (f32 *)((char *)var_r3 + var_r7_3);
        var_r9_2 = var_r30;
        temp_f1 = 1.0f / *(f32 *)((char *)var_r3 + var_r10);
        var_r8_2 = temp_r12;
        do {
            var_r9_2 += 1;
            *var_r8_2 *= temp_f1;
            var_r8_2 = (f32 *)((char*)(f32 *)((char*)var_r8_2 + 4));
        } while (var_r9_2 < arg2);
        var_r8_3 = var_r6;
        var_r9_3 = 0;
        do {
            var_r9_3 += 1;
            *var_r8_3 *= temp_f1;
            var_r8_3 = (f32 *)((char*)(f32 *)((char*)var_r8_3 + 4));
        } while (var_r9_3 <= var_r30);
        temp_r27 = var_r30 + 1;
        var_r29 = var_r3;
        var_r28 = var_r6;
        var_ctr_5 = arg2 - temp_r27;
        if (temp_r27 < arg2) {
            do {
                var_r29 += temp_r11;
                var_r28 += temp_r11;
                temp_f4 = *(f32 *)((char *)var_r10 + var_r29);
                if (temp_f4 != 0.0f) {
                    var_r8_4 = var_r6;
                    var_r9_4 = var_r28;
                    var_r31 = 0;
                    do {
                        temp_f1_2 = *var_r8_4;
                        var_r31 += 1;
                        var_r8_4 = (f32 *)((char*)(f32 *)((char*)var_r8_4 + 4));
                        *var_r9_4 = -((temp_f4 * temp_f1_2) - *var_r9_4);
                        var_r9_4 = (f32 *)((char*)(f32 *)((char*)var_r9_4 + 4));
                    } while (var_r31 <= var_r30);
                    var_r31_2 = var_r30;
                    var_r8_5 = temp_r12;
                    var_r9_5 = (f32 *)((char *)var_r29 + var_r7_3);
                    do {
                        temp_f1_3 = *var_r8_5;
                        var_r31_2 += 1;
                        var_r8_5 = (f32 *)((char*)(f32 *)((char*)var_r8_5 + 4));
                        *var_r9_5 = -((temp_f4 * temp_f1_3) - *var_r9_5);
                        var_r9_5 = (f32 *)((char*)(f32 *)((char*)var_r9_5 + 4));
                    } while (var_r31_2 < arg2);
                }
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
        }
        var_r3 += temp_r11;
        var_r6 += temp_r11;
        var_r10 += 4;
        var_r30 += 1;
        var_r7_3 += 4;
        goto loop_25;
    }
    var_r11 = arg2 - 1;
    temp_r9_8 = arg1 * 4;
    var_r8_6 = var_r11 * 4;
loop_35:
    if (var_r11 >= 0) {
        temp_r28 = var_r11 - 1;
        var_r3 -= temp_r9_8;
        var_r6 -= temp_r9_8;
        var_r12 = var_r3;
        var_r27 = var_r6;
        var_ctr_6 = temp_r28 + 1;
        if (temp_r28 >= 0) {
            do {
                var_r12 -= temp_r9_8;
                var_r27 -= temp_r9_8;
                temp_f3 = *(f32 *)((char *)var_r8_6 + var_r12);
                if (temp_f3 != 0.0f) {
                    var_r10_2 = arg2 - 1;
                    temp_r0_3 = var_r10_2 * 4;
                    var_r4 = (f32 *)((char*)var_r6 + temp_r0_3);
                    var_r7_4 = (f32 *)((char*)var_r27 + temp_r0_3);
                    do {
                        temp_f1_4 = *var_r4;
                        var_r10_2 -= 1;
                        var_r4 = (f32 *)((char*)(f32 *)((char*)var_r4 - 4));
                        *var_r7_4 = -((temp_f3 * temp_f1_4) - *var_r7_4);
                        var_r7_4 = (f32 *)((char*)(f32 *)((char*)var_r7_4 - 4));
                    } while (var_r10_2 >= 0);
                    var_r10_3 = arg2 - 1;
                    temp_r0_4 = var_r10_3 * 4;
                    var_r4_2 = (f32 *)((char *)var_r3 + temp_r0_4);
                    var_r7_5 = (f32 *)((char *)var_r12 + temp_r0_4);
                    do {
                        temp_f1_5 = *var_r4_2;
                        var_r10_3 -= 1;
                        var_r4_2 = (f32 *)((char*)(f32 *)((char*)var_r4_2 - 4));
                        *var_r7_5 = -((temp_f3 * temp_f1_5) - *var_r7_5);
                        var_r7_5 = (f32 *)((char*)(f32 *)((char*)var_r7_5 - 4));
                    } while (var_r10_3 >= var_r11);
                }
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
        var_r8_6 -= 4;
        var_r11 -= 1;
        goto loop_35;
    }
}
s32 fn_1_29A4F0(void *arg0) {
    f32 _cspbuf32[31];
    f32 sp8;

    fn_1_29A1CC((s32)((void *)((char *)arg0 + 0x10)), 4, 4, &sp8, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    *(f32*)((char*)(arg0)  + 0x10) = sp8;
    *(f32*)((char*)(arg0)  + 0x14) = *( f32 *)((char*)_cspbuf32 + 0);
    *(f32*)((char*)(arg0)  + 0x18) = *( f32 *)((char*)_cspbuf32 + 4);
    *(f32*)((char*)(arg0)  + 0x1c) = *( f32 *)((char*)_cspbuf32 + 8);
    *(f32*)((char*)(arg0)  + 0x20) = *( f32 *)((char*)_cspbuf32 + 12);
    *(f32*)((char*)(arg0)  + 0x24) = *( f32 *)((char*)_cspbuf32 + 16);
    *(f32*)((char*)(arg0)  + 0x28) = *( f32 *)((char*)_cspbuf32 + 20);
    *(f32*)((char*)(arg0)  + 0x2c) = *( f32 *)((char*)_cspbuf32 + 24);
    *(f32*)((char*)(arg0)  + 0x30) = *( f32 *)((char*)_cspbuf32 + 28);
    *(f32*)((char*)(arg0)  + 0x34) = *( f32 *)((char*)_cspbuf32 + 32);
    *(f32*)((char*)(arg0)  + 0x38) = *( f32 *)((char*)_cspbuf32 + 36);
    *(f32*)((char*)(arg0)  + 0x3c) = *( f32 *)((char*)_cspbuf32 + 40);
    *(f32*)((char*)(arg0)  + 0x40) = *( f32 *)((char*)_cspbuf32 + 44);
    *(f32*)((char*)(arg0)  + 0x44) = *( f32 *)((char*)_cspbuf32 + 48);
    *(f32*)((char*)(arg0)  + 0x48) = *( f32 *)((char*)_cspbuf32 + 52);
    *(f32*)((char*)(arg0)  + 0x4c) = *( f32 *)((char*)_cspbuf32 + 56);
    return 0;
}
s32 fn_1_29A5B0(void *arg0, f32 farg0) {
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f8;
    f32 temp_f9;
    s32 temp_r0;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;

    temp_r5 = *(void **)((char*)(arg0)  + 0x0);
    temp_r0 = *(u32*)((char*)(arg0)  + 0xc) * 4;
    temp_r6 = (void *)((char*)temp_r5 + temp_r0);
    temp_f25 = *(f32*)((char*)(temp_r5)  + 0x4);
    temp_r7 = (void *)((char*)temp_r6 + temp_r0);
    temp_f31 = *(f32*)((char*)(temp_r6)  + 0x8);
    temp_f11 = *(f32*)((char*)(temp_r7)  + 0x0);
    temp_f6 = *(f32*)((char*)(temp_r7)  + 0x8);
    temp_f27 = *(f32*)((char*)(temp_r6)  + 0x0);
    temp_f26 = *(f32*)((char*)(temp_r6)  + 0x4);
    temp_f5 = *(f32*)((char*)(temp_r7)  + 0x4);
    temp_f24 = *(f32*)((char*)(temp_r5)  + 0x0);
    temp_f30 = *(f32*)((char*)(temp_r5)  + 0x8);
    temp_f9 = (temp_f31 * temp_f11) - (temp_f6 * temp_f27);
    temp_f10 = (temp_f26 * temp_f6) - (temp_f5 * temp_f31);
    temp_f8 = (temp_f27 * temp_f5) - (temp_f11 * temp_f26);
    temp_f28 = (temp_f30 * temp_f8) + ((temp_f24 * temp_f10) + (temp_f25 * temp_f9));
    if ((f32) fabsf(temp_f28) < (farg0 * (farg0 * farg0))) {
        return 1;
    }
    temp_f6_2 = 1.0f / temp_f28;
    *(f32*)((char*)(temp_r5)  + 0x0) = (f32) (temp_f6_2 * temp_f10);
    *(f32*)((char*)(temp_r5)  + 0x4) = (f32) (temp_f6_2 * temp_f9);
    *(f32*)((char*)(temp_r5)  + 0x8) = (f32) (temp_f6_2 * temp_f8);
    *(f32*)((char*)(temp_r6)  + 0x0) = (f32) (temp_f6_2 * ((temp_f5 * temp_f30) - (temp_f25 * temp_f6)));
    *(f32*)((char*)(temp_r6)  + 0x4) = (f32) (temp_f6_2 * ((temp_f6 * temp_f24) - (temp_f30 * temp_f11)));
    *(f32*)((char*)(temp_r6)  + 0x8) = (f32) (temp_f6_2 * ((temp_f11 * temp_f25) - (temp_f24 * temp_f5)));
    *(f32*)((char*)(temp_r7)  + 0x0) = (f32) (temp_f6_2 * ((temp_f25 * temp_f31) - (temp_f26 * temp_f30)));
    *(f32*)((char*)(temp_r7)  + 0x4) = (f32) (temp_f6_2 * ((temp_f30 * temp_f27) - (temp_f31 * temp_f24)));
    *(f32*)((char*)(temp_r7)  + 0x8) = (f32) (temp_f6_2 * ((temp_f24 * temp_f26) - (temp_f27 * temp_f25)));
    return 0;
}

}
