// REL unit .text 0x29DF14..0x29F47C (carved from auto/tu_29df14):
// fn_1_29DF14 gated item integrals; fn_1_29DFF4 matrix build via
// fn_1_297B50/fn_1_2A0364/fn_1_2A0400; fn_1_29E538 interpolation
// build with fn_1_2A1058 passes; fn_1_29E8C4 history build;
// fn_1_29F394 conditional registration; fn_1_29F3F8 dtor.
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

static inline f32 floatNaN(void) { u32 bits = 0x7FC00000; return *(f32*)&bits; }
extern f32 lbl_1_data_37674;
extern f32 lbl_1_rodata_1B7F4;


extern "C" {
void fn_1_29DF14(void *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1);
void fn_1_29DFF4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void*arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7);
void fn_1_29E538(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_29E7FC(void *arg0, void *arg1);
s32 fn_1_29E8C4(void *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
s32 fn_1_29F394(s32 arg0, s16 arg1);
void * fn_1_29F3F8(void *arg0, s16 arg1);
void fn_1_236F64(char* self, unsigned index);
void* fn_1_25FD64(void* arg0, s32 arg1);
void fn_1_297AD4(void *arg0, void *arg1, void *arg2);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
s32 fn_1_297E1C();
void fn_1_299278(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void*arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
s32 fn_1_29A5B0(void *arg0, f32 farg0);
void * fn_1_29A940(void *arg0, s16 arg1);
void fn_1_29CD10(void *arg0);
s32 fn_1_2A0400(f32 *, void*, void *, f32, f32, f32, f32, f32);
s32 fn_1_2A0464(void *, void *, void *);
s32 fn_1_2A1058(void *, void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 fn_1_2A129C(void *item, void *srcBase, void *vecBuf);
void fn_80006E00(void* p);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
f64 fn_800821C8(f32 y, f32 x);

void fn_1_29DF14(void *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1) {
    f32 temp_f0;
    s32 var_r27;
    void *temp_r30;
    void *temp_r31;
    void *var_r28;
    void *var_r29;
    void *var_r7;

    temp_f0 = *(f32*)((char*)(arg2)  + 0x21c);
    temp_r31 = *(void **)((char*)(arg0)  + 0xc);
    temp_r30 = *(void **)((char*)(arg0)  + 0x10);
    fn_1_299278(arg1, temp_r31, (void*)((char*)arg2 + 0x210), temp_r30, (void *)((char*)arg0 + 0xA0), (void *)0, *(f32*)((char*)(arg2)  + 0x200), farg0 * temp_f0, farg1 * temp_f0, 0.0f, 0.0f, 0.0f);
    var_r29 = (void *)((char*)arg0 + 0x38);
    var_r28 = (void*)((char*)arg2 + 8);
    var_r27 = 2;
    do {
        if (var_r27 == 1) {
            var_r7 = (void*)((char*)arg2 + 0x220);
        } else {
            var_r7 = (void*)((char*)arg2 + 0x240);
        }
        fn_1_29DFF4(arg1, temp_r31, temp_r30, (void*)((char*)arg2 + 0x230), var_r7, (void *)((char*)var_r29 + 0xA0), (void *)0, *(f32*)((char*)(var_r28)  + 0x200), farg0, farg1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        var_r27 -= 1;
        var_r28 = (void *)((char*)(void *)((char*)var_r28 - 4));
        var_r29 = (void *)((char*)(void *)((char*)var_r29 - 0x1C));
    } while (var_r27 >= 1);
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xb0, 0xb4, 0xbc, 0xd8], gap at: 0xc0. */
void fn_1_29DFF4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void*arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 _spbuf32[72];
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f1;
    f32 var_f2;
    f32 var_f7;
    f32 var_f8;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    s32 temp_r24;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r5_7;
    s32 temp_r7;
    s32 temp_r8_3;
    s32 var_r3;
    s32 var_r5;
    u32 temp_r3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r4;
    void *temp_r8;
    void *temp_r8_2;

    temp_r24 = (4 * 1) - 1;
    f32 *unkspB0 = (f32 *)((char *)_spbuf32 + 0xB0);
    void *unkspD0;
    *(void **)((char *)_spbuf32 + 0xA0) = (char *)_spbuf32 + 0xB0;
    *(s32 *)((char *)_spbuf32 + 0xA4) = 1;
    var_r5 = temp_r24 * 4;
    var_r4 = temp_r24 + 1;
    *(s32 *)((char *)_spbuf32 + 0xA8) = 1;
    *(s32 *)((char *)_spbuf32 + 0xAC) = 4;
    *(void **)((char *)_spbuf32 + 0xC8) = (char *)_spbuf32 + 32;
    *( void* *)((char*)_spbuf32 + 212) = &*( f32 *)((char*)_spbuf32 + 48);
    *(void **)((char *)_spbuf32 + 0xC4) = (char *)_spbuf32 + 64;
    *( void* *)((char*)_spbuf32 + 208) = &*( f32 *)((char*)_spbuf32 + 112);
    *( s32 *)((char*)_spbuf32 + 216) = 0;
    *( s32 *)((char*)_spbuf32 + 220) = 0;
    if (temp_r24 >= 0) {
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
    var_f7 = 0.0f;
    *( f32 *)((char*)_spbuf32 + 28) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 24) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 20) = 0.0f;
    *( f32 *)((char*)_spbuf32 + 16) = 0.0f;
    temp_f0 = *(f32*)((char*)(arg4)  + 0x8);
    temp_f9 = *(f32*)((char*)(arg3)  + 0x0);
    temp_f1 = *(f32*)((char*)(arg3)  + 0x4);
    temp_f6 = *(f32*)((char*)(arg4)  + 0x0);
    temp_f2 = *(f32*)((char*)(arg3)  + 0x8);
    temp_f8 = *(f32*)((char*)(arg4)  + 0x4);
    var_f1 = (temp_f2 * temp_f6) - (temp_f0 * temp_f9);
    var_f0 = (temp_f1 * temp_f0) - (temp_f8 * temp_f2);
    var_f2 = (temp_f9 * temp_f8) - (temp_f6 * temp_f1);
    var_f8 = (var_f2 * var_f2) + ((var_f0 * var_f0) + (var_f1 * var_f1));
    if (var_f8 < 0.01f) {
        0.0f;
        if (var_f8 != 1e-16f) {
            if (var_f8 != 0.0f) {
                if (var_f8 > 0.0f) {
                    temp_f4 = __frsqrte(var_f8);
                    temp_f4_2 = 0.5 * temp_f4 * -(((f64) var_f8 * (temp_f4 * temp_f4)) - 3.0);
                    temp_f4_3 = 0.5 * temp_f4_2 * -(((f64) var_f8 * (temp_f4_2 * temp_f4_2)) - 3.0);
                    var_f8 = (f32) ((f64) var_f8 * (0.5 * temp_f4_3 * -(((f64) var_f8 * (temp_f4_3 * temp_f4_3)) - 3.0)));
                } else if (var_f8 < 0.0f) {
                    var_f8 = floatNaN();
                } else {
                    *( f32 *)((char*)_spbuf32 + 0) = var_f8;
                    temp_r4 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
                    switch (temp_r4) {              /* irregular */
                    case 0x7F800000:
                        if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                            var_r3 = 1;
                        } else {
                            var_r3 = 2;
                        }
                        break;
                    case 0x0:
                        if (*( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7FFFFF) {
                            var_r3 = 5;
                        } else {
                            var_r3 = 3;
                        }
                        break;
                    default:
                        var_r3 = 4;
                        break;
                    }
                    if (var_r3 == 1) {
                        var_f8 = floatNaN();
                    }
                }
                var_f7 = 1.0f / var_f8;
            }
            var_f0 = var_f0 * var_f7 * 0.1f;
            var_f1 = var_f1 * var_f7 * 0.1f;
            var_f2 = var_f2 * var_f7 * 0.1f;
            goto block_28;
        }
    } else {
block_28:
        temp_r8 = &*( f32 *)((char*)_spbuf32 + 64) + *( s32 *)((char*)_spbuf32 + 216);
        *(f32*)((char*)(temp_r8)  + 0x8) = 0.0f;
        *(f32*)((char*)(temp_r8)  + 0x4) = 0.0f;
        *(f32*)((char*)(temp_r8)  + 0x0) = 0.0f;
        temp_f6_2 = 1.0f * var_f1;
        temp_f5 = 1.0f * var_f2;
        *(f32*)((char*)(temp_r8)  + 0x10) = (f32) (1.0f * var_f0);
        temp_f3 = -1.0f * var_f0;
        temp_f1_2 = -1.0f * var_f1;
        *(f32*)((char*)(temp_r8)  + 0x14) = temp_f6_2;
        *(f32*)((char*)(temp_r8)  + 0x18) = temp_f5;
        *(u32*)((char*)(temp_r8)  + 0x24) = *( s32 *)((char*)_spbuf32 + 220);
        *(u32*)((char*)(temp_r8)  + 0x20) = 0;
        temp_r8_2 = &*( f32 *)((char*)_spbuf32 + 112) + *( s32 *)((char*)_spbuf32 + 216);
        *(f32*)((char*)(temp_r8_2)  + 0x8) = 0.0f;
        *(f32*)((char*)(temp_r8_2)  + 0x4) = 0.0f;
        *(f32*)((char*)(temp_r8_2)  + 0x0) = 0.0f;
        *(f32*)((char*)(temp_r8_2)  + 0x10) = temp_f3;
        *(f32*)((char*)(temp_r8_2)  + 0x14) = temp_f1_2;
        *(f32*)((char*)(temp_r8_2)  + 0x18) = (f32) (-1.0f * var_f2);
        *(u32*)((char*)(temp_r8_2)  + 0x24) = *( s32 *)((char*)_spbuf32 + 220);
        *(u32*)((char*)(temp_r8_2)  + 0x20) = 0;
        temp_r7 = *( s32 *)((char*)_spbuf32 + 216);
        temp_r8_3 = *( s32 *)((char*)_spbuf32 + 220) + 1;
        *( s32 *)((char*)_spbuf32 + 220) = temp_r8_3;
        *( s32 *)((char*)_spbuf32 + 216) = temp_r7 + 0x30;
        unkspD0 = (void *)(u32)temp_r8_3;
        *( s32 *)((char*)_spbuf32 + 204) = temp_r8_3;
        fn_1_2A1058(arg1, (void *)&unkspD0, (void *)(void *)&unkspB0, (void *)((char *)_spbuf32 + 16), (void *)(u32)temp_r7, (void *)(u32)temp_r8_3, (void *)0, temp_f1_2, temp_f3, -1.0f, temp_f5, temp_f6_2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        unkspD0 = (void *)(*(u32 *)((char *)_spbuf32 + 220));
        *( s32 *)((char*)_spbuf32 + 204) = *( s32 *)((char*)_spbuf32 + 220);
        fn_1_2A1058(arg2, (void *)((char *)_spbuf32 + 204), (void *)&unkspB0, (void *)((char *)_spbuf32 + 16), (void *)(u32)temp_r7, (void *)(u32)temp_r8_3, (void *)0, temp_f1_2, temp_f3, -1.0f, temp_f5, temp_f6_2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        temp_f1_3 = 1.0f / *unkspB0;
        var_f0_2 = 0.0f;
        if ((u8) *(u8*)((char*)(arg5)  + 0x1) != 0) {
            temp_f4_4 = *(f32*)((char*)(arg5)  + 0x18);
            temp_f6_3 = farg0 - temp_f4_4;
            *(f32*)((char*)(arg5)  + 0x18) = (f32) ((*(f32*)((char*)(arg5)  + 0x14) * *(f32*)((char*)(arg0)  + 0x4)) + temp_f4_4);
            temp_f3_2 = *(f32*)((char*)(arg0)  + 0x8);
            temp_f2_2 = *(f32*)((char*)(arg5)  + 0x10);
            var_f0_2 = ((temp_f6_3 * (0.8f * farg1) * temp_f3_2) - (farg2 * *( f32 *)((char*)_spbuf32 + 16))) * temp_f1_3;
            temp_f4_5 = (f32) fabsf(var_f0_2);
            if ((temp_f4_5 * temp_f3_2) > temp_f2_2) {
                temp_f4_6 = (temp_f2_2 / temp_f4_5) * *(f32*)((char*)(arg0)  + 0x4);
                var_f0_2 *= temp_f4_6;
                *(f32*)((char*)(arg5)  + 0x18) = (f32) (((1.0f - temp_f4_6) * temp_f6_3) + *(f32*)((char*)(arg5)  + 0x18));
            }
        }
        if ((u8) *(void**)((char*)(arg5)  + 0x0) != 0) {
            temp_f4_7 = *(f32*)((char*)(arg5)  + 0x8);
            temp_f3_3 = -((((var_f0_2 * *unkspB0) + *( f32 *)((char*)_spbuf32 + 16)) * *(f32*)((char*)(arg0)  + 0x4)) - farg0);
            if (temp_f3_3 > temp_f4_7) {
                var_f0_2 += temp_f1_3 * (*(f32*)((char*)(arg5)  + 0xc) * (farg1 * (temp_f3_3 - temp_f4_7)) * *(f32*)((char*)(arg0)  + 0x8));
            } else {
                temp_f2_3 = *(f32*)((char*)(arg5)  + 0x4);
                if (temp_f3_3 < temp_f2_3) {
                    var_f0_2 += temp_f1_3 * (*(f32*)((char*)(arg5)  + 0xc) * (farg1 * (temp_f3_3 - temp_f2_3)) * *(f32*)((char*)(arg0)  + 0x8));
                }
            }
        }
        if (var_f0_2 != 0.0f) {
            *( f32 *)((char*)_spbuf32 + 4) = var_f0_2;
            fn_1_2A129C(arg1, (void *)&unkspD0, &*( f32 *)((char*)_spbuf32 + 4));
            fn_1_2A129C(arg2, &*( s32 *)((char*)_spbuf32 + 204), &*( f32 *)((char*)_spbuf32 + 4));
        }
    }
}
void fn_1_29E538(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1) {
    f32 _spbuf32[23];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 var_r3;
    s32 var_r3_2;
    u8 temp_r0;
    u8 temp_r0_3;
    void *temp_r29;
    void *temp_r30;
    void *temp_r31;
    void *temp_r6;
    void *temp_r7;
    void *temp_r8;
    void *var_r4;
    void *var_r4_2;

    temp_r31 = *(void **)((char*)(arg0)  + 0xc);
    temp_r30 = *(void **)((char*)(arg0)  + 0x10);
    fn_1_29DF14(arg0, arg1, arg2, farg0, farg1);
    temp_r29 = (void *)((char*)arg2 + 0x10);
    *(f32*)((char*)(arg2)  + 0x1c) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x18) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x14) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x10) = 0.0f;
    temp_r0 = *(u8*)((char*)(temp_r31)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r4 = *(void **)((char*)(temp_r29)  + 0x1d4);
        var_r3 = *(u32*)((char*)(temp_r29)  + 0x1d0) - 1;
        do {
            var_r3 -= 1;
            temp_f0 = (*(f32*)((char*)(var_r4)  + 0x0) * *(f32*)((char*)(temp_r31)  + 0x60)) + (*(f32*)((char*)(var_r4)  + 0x4) * *(f32*)((char*)(temp_r31)  + 0x64));
            temp_f2 = *(f32*)((char*)(var_r4)  + 0x8);
            temp_f3 = (*(f32*)((char*)(var_r4)  + 0x18) * *(f32*)((char*)(temp_r31)  + 0x78)) + ((*(f32*)((char*)(var_r4)  + 0x10) * *(f32*)((char*)(temp_r31)  + 0x70)) + (*(f32*)((char*)(var_r4)  + 0x14) * *(f32*)((char*)(temp_r31)  + 0x74)));
            temp_r0_2 = *(u32*)((char*)(var_r4)  + 0x24) * 4;
            var_r4 = (void *)((char*)(void *)((char*)var_r4 + 0x30));
            *(f32 *)((char *)temp_r29 + temp_r0_2) = *(f32 *)((char *)temp_r29 + temp_r0_2) + (temp_f3 + ((temp_f2 * *(f32*)((char*)(temp_r31)  + 0x68)) + temp_f0));
        } while (var_r3 >= 0);
    }
    temp_r0_3 = *(u8*)((char*)(temp_r30)  + 0x18);
    if ((((s32) ((temp_r0_3 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_3 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r4_2 = *(void **)((char*)(temp_r29)  + 0x1e0);
        var_r3_2 = *(u32*)((char*)(temp_r29)  + 0x1dc) - 1;
        do {
            var_r3_2 -= 1;
            temp_f0_2 = (*(f32*)((char*)(var_r4_2)  + 0x0) * *(f32*)((char*)(temp_r30)  + 0x60)) + (*(f32*)((char*)(var_r4_2)  + 0x4) * *(f32*)((char*)(temp_r30)  + 0x64));
            temp_f2_2 = *(f32*)((char*)(var_r4_2)  + 0x8);
            temp_f3_2 = (*(f32*)((char*)(var_r4_2)  + 0x18) * *(f32*)((char*)(temp_r30)  + 0x78)) + ((*(f32*)((char*)(var_r4_2)  + 0x10) * *(f32*)((char*)(temp_r30)  + 0x70)) + (*(f32*)((char*)(var_r4_2)  + 0x14) * *(f32*)((char*)(temp_r30)  + 0x74)));
            temp_r0_4 = *(u32*)((char*)(var_r4_2)  + 0x24) * 4;
            var_r4_2 = (void *)((char*)(void *)((char*)var_r4_2 + 0x30));
            *(f32 *)((char *)temp_r29 + temp_r0_4) = *(f32 *)((char *)temp_r29 + temp_r0_4) + (temp_f3_2 + ((temp_f2_2 * *(f32*)((char*)(temp_r30)  + 0x68)) + temp_f0_2));
        } while (var_r3_2 >= 0);
    }
    temp_r0_5 = *(u32*)((char*)(temp_r29)  + 0x19c) * 4;
    temp_r8 = *(void **)((char*)(temp_r29)  + 0x190);
    temp_f7 = farg0 * *(f32*)((char*)(arg0)  + 0xfc) * *(f32*)((char*)(arg1)  + 0x8);
    temp_r6 = (void *)((char*)temp_r8 + temp_r0_5);
    temp_f5 = temp_f7 * *(f32*)((char*)(arg2)  + 0x0);
    temp_f8 = -1.0f * farg1 * *(f32*)((char*)(arg0)  + 0xf8);
    temp_f4 = temp_f7 * *(f32*)((char*)(arg2)  + 0x4);
    temp_f6 = (temp_f8 * *(f32*)((char*)(arg2)  + 0x10)) + temp_f5;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f5;
    temp_f7_2 = temp_f7 * *(f32*)((char*)(arg2)  + 0x8);
    temp_r7 = (void *)((char*)temp_r6 + temp_r0_5);
    temp_f3_3 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 20) = temp_f4;
    temp_f5_2 = (temp_f8 * *(f32*)((char*)(temp_r29)  + 0x4)) + temp_f4;
    temp_f4_2 = (temp_f8 * *(f32*)((char*)(temp_r29)  + 0x8)) + temp_f7_2;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f7_2;
    *( f32 *)((char*)_spbuf32 + 0) = temp_f3_3;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f6;
    temp_f2_3 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x4);
    *( f32 *)((char*)_spbuf32 + 20) = temp_f5_2;
    *( f32 *)((char*)_spbuf32 + 4) = temp_f2_3;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f4_2;
    temp_f1 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 8) = temp_f1;
    temp_f3_4 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x0)) + temp_f3_3;
    *( f32 *)((char*)_spbuf32 + 0) = temp_f3_4;
    temp_f2_4 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x4)) + temp_f2_3;
    *( f32 *)((char*)_spbuf32 + 4) = temp_f2_4;
    temp_f1_2 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x8)) + temp_f1;
    *( f32 *)((char*)_spbuf32 + 8) = temp_f1_2;
    *( f32 *)((char*)_spbuf32 + 0) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x0)) + temp_f3_4;
    *( f32 *)((char*)_spbuf32 + 4) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x4)) + temp_f2_4;
    *( f32 *)((char*)_spbuf32 + 8) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x8)) + temp_f1_2;
    fn_1_2A129C(temp_r31, (void *)((char*)temp_r29 + 0x1D0), &*( f32 *)((char*)_spbuf32 + 0));
    fn_1_2A129C(temp_r30, (void *)((char*)temp_r29 + 0x1DC), &*( f32 *)((char*)_spbuf32 + 0));
}
void fn_1_29E7FC(void *arg0, void *arg1) {
    f32 _spbuf32[165];
    *( void* *)((char*)_spbuf32 + 416) = &*( f32 *)((char*)_spbuf32 + 0) + 0x1B0;
    *( f32 *)((char*)_spbuf32 + 420) = 3;
    *( f32 *)((char*)_spbuf32 + 424) = 3;
    *( f32 *)((char*)_spbuf32 + 428) = 4;
    fn_80007024(&*( f32 *)((char*)_spbuf32 + 0) + 0x250, &fn_1_29CD10, &fn_1_297E1C, 0xD0, 3);
    fn_1_29E8C4(arg0, arg1, &*(f32 *)((char *)_spbuf32 + 0), 1.0f, 1.0f, 0.0f, 0.0f);
    fn_80006FAC(&*( f32 *)((char*)_spbuf32 + 592), &fn_1_297E1C, 0xD0, 3);
}
s32 fn_1_29E8C4(void *arg0, void *arg1, void*arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 *temp_r23;
    f32 *temp_r26;
    f32 *temp_r28_2;
    f32 *var_r5_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_5;
    f32 temp_f1_9;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_10;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f5_6;
    f32 temp_f5_7;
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
    f32 temp_f7_6;
    f32 temp_f7_7;
    f32 temp_f7_8;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_r4;
    f32 temp_r4_2;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f6;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_6;
    f64 temp_f1_7;
    f64 temp_f1_8;
    s32 temp_r0_2;
    s32 temp_r11;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r7;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    void *temp_r0;
    void *temp_r1;
    void *temp_r27;
    void *temp_r28;
    void *temp_r29;
    void *temp_r30;
    void *temp_r4_3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7_2;
    void *temp_r8;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;

    char _framebuf[0x220];
    temp_r1 = _framebuf;
    if (arg2 != NULL) {
        *(u32*)((char*)(arg2)  + 0x1a0) = (s32) ((void*)((char*)arg2 + 0x1B0));
        *(u32*)((char*)(arg2)  + 0x1a4) = 3;
        *(u32*)((char*)(arg2)  + 0x1a8) = 3;
        *(void**)((char*)(temp_r1)  + 0x84) = temp_r1;
        *(u32*)((char*)(arg2)  + 0x1ac) = 4;
        fn_80007024((void*)((char*)arg2 + 0x250), &fn_1_29CD10, &fn_1_297E1C, 0xD0, 3);
    }
    temp_r30 = *(void **)((char*)(arg0)  + 0xc);
    temp_r29 = *(void **)((char*)(arg0)  + 0x10);
    fn_1_297B50((void *)((char *)temp_r1 + 0x120), temp_r30, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    temp_r28 = (void *)((char*)temp_r1 + 0x120);
    fn_1_297B50((void *)((char *)temp_r1 + 0xE0), temp_r29, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    temp_f3 = *(f32*)((char*)(arg0)  + 0x24);
    temp_r27 = (void *)((char*)temp_r1 + 0xE0);
    temp_f7 = *(f32*)((char*)(arg0)  + 0x20);
    temp_f8 = *(f32*)((char*)(arg0)  + 0x28);
    *(f32*)((char*)(arg2)  + 0x220) = (f32) ((*(u32*)((char*)(temp_r28)  + 0x20) * temp_f8) + ((*(u32*)((char*)(temp_r1)  + 0x120) * temp_f7) + (*(u32*)((char*)(temp_r28)  + 0x10) * temp_f3)));
    *(f32*)((char*)(arg2)  + 0x224) = (f32) ((*(u32*)((char*)(temp_r28)  + 0x24) * temp_f8) + ((*(u32*)((char*)(temp_r28)  + 0x4) * temp_f7) + (*(u32*)((char*)(temp_r28)  + 0x14) * temp_f3)));
    *(f32*)((char*)(arg2)  + 0x228) = (f32) ((*(f32*)((char*)(temp_r28)  + 0x28) * temp_f8) + ((*(f32*)((char*)(temp_r28)  + 0x8) * temp_f7) + (*(f32*)((char*)(temp_r28)  + 0x18) * temp_f3)));
    temp_f4 = *(f32*)((char*)(arg0)  + 0x44);
    temp_f7_2 = *(f32*)((char*)(arg0)  + 0x40);
    temp_f8_2 = *(f32*)((char*)(arg0)  + 0x48);
    *(f32*)((char*)(arg2)  + 0x240) = (f32) ((*(u32*)((char*)(temp_r28)  + 0x20) * temp_f8_2) + ((*(u32*)((char*)(temp_r1)  + 0x120) * temp_f7_2) + (*(u32*)((char*)(temp_r28)  + 0x10) * temp_f4)));
    *(f32*)((char*)(arg2)  + 0x244) = (f32) ((*(u32*)((char*)(temp_r28)  + 0x24) * temp_f8_2) + ((*(u32*)((char*)(temp_r28)  + 0x4) * temp_f7_2) + (*(u32*)((char*)(temp_r28)  + 0x14) * temp_f4)));
    *(f32*)((char*)(arg2)  + 0x248) = (f32) ((*(f32*)((char*)(temp_r28)  + 0x28) * temp_f8_2) + ((*(f32*)((char*)(temp_r28)  + 0x8) * temp_f7_2) + (*(f32*)((char*)(temp_r28)  + 0x18) * temp_f4)));
    temp_f4_2 = *(f32*)((char*)(arg0)  + 0x64);
    temp_f7_3 = *(f32*)((char*)(arg0)  + 0x60);
    temp_f8_3 = *(f32*)((char*)(arg0)  + 0x68);
    *(f32*)((char*)(arg2)  + 0x230) = (f32) ((*(f32*)((char*)(temp_r1)  + 0x100) * temp_f8_3) + ((*(f32*)((char*)(temp_r1)  + 0xe0) * temp_f7_3) + (*(u32*)((char*)(temp_r1)  + 0xf0) * temp_f4_2)));
    *(f32*)((char*)(arg2)  + 0x234) = (f32) ((*(f32*)((char*)(temp_r1)  + 0x104) * temp_f8_3) + ((*(f32*)((char*)(temp_r1)  + 0xe4) * temp_f7_3) + (*(u32*)((char*)(temp_r1)  + 0xf4) * temp_f4_2)));
    *(f32*)((char*)(arg2)  + 0x238) = (f32) ((*(f32*)((char*)(temp_r1)  + 0x108) * temp_f8_3) + ((*(f32*)((char*)(temp_r1)  + 0xe8) * temp_f7_3) + (*(f32*)((char*)(temp_r1)  + 0xf8) * temp_f4_2)));
    *(f32*)((char*)(arg2)  + 0x210) = (f32) (*(f32*)((char*)(arg2)  + 0x220) + *(f32*)((char*)(arg2)  + 0x230));
    *(f32*)((char*)(arg2)  + 0x214) = (f32) (*(f32*)((char*)(arg2)  + 0x224) + *(f32*)((char*)(arg2)  + 0x234));
    *(f32*)((char*)(arg2)  + 0x218) = (f32) (*(f32*)((char*)(arg2)  + 0x228) + *(f32*)((char*)(arg2)  + 0x238));
    temp_f2 = *(f32*)((char*)(arg2)  + 0x210);
    temp_f1 = *(f32*)((char*)(arg2)  + 0x214);
    temp_f3_2 = *(f32*)((char*)(arg2)  + 0x218);
    var_f4 = (temp_f3_2 * temp_f3_2) + ((temp_f2 * temp_f2) + (temp_f1 * temp_f1));
    if (var_f4 > 0.0f) {
        temp_f1_2 = __frsqrte(var_f4);
        temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
        temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
        var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0)));
    } else if (var_f4 < 0.0f) {
        var_f4 = floatNaN();
    } else {
        *(f32*)((char*)(temp_r1)  + 0x14) = var_f4;
        temp_r4 = *(f32*)((char*)(temp_r1)  + 0x14);
        temp_r3 = *( s32* )&temp_r4 & 0x7F800000;
        switch (temp_r3) {                          /* switch 1; irregular */
        case 0x7F800000:                            /* switch 1 */
            if (*( s32* )&temp_r4 & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:                                   /* switch 1 */
            if (*( s32* )&temp_r4 & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
            break;
        default:                                    /* switch 1 */
            var_r0 = 4;
            break;
        }
        if (var_r0 == 1) {
            var_f4 = floatNaN();
        }
    }
    temp_f5 = 1.0f / var_f4;
    var_f6 = 0.0f;
    *(f32*)((char*)(arg2)  + 0x210) = (f32) (*(f32*)((char*)(arg2)  + 0x210) * temp_f5);
    *(f32*)((char*)(arg2)  + 0x214) = (f32) (*(f32*)((char*)(arg2)  + 0x214) * temp_f5);
    *(f32*)((char*)(arg2)  + 0x218) = (f32) (*(f32*)((char*)(arg2)  + 0x218) * temp_f5);
    *(f32*)((char*)(arg2)  + 0x21c) = (f32) (0.5f * var_f4);
    temp_f3_3 = *(f32*)((char*)(arg2)  + 0x210);
    *(f32*)((char*)(temp_r1)  + 0xb0) = temp_f3_3;
    temp_f2_2 = *(f32*)((char*)(arg2)  + 0x214);
    *(f32*)((char*)(temp_r1)  + 0xb4) = temp_f2_2;
    temp_f0 = *(f32*)((char*)(arg2)  + 0x218);
    *(f32*)((char*)(temp_r1)  + 0xb8) = temp_f0;
    temp_f9 = *(f32*)((char*)(arg2)  + 0x248);
    temp_f8_4 = *(f32*)((char*)(arg2)  + 0x240);
    temp_f7_4 = *(f32*)((char*)(arg2)  + 0x244);
    temp_f5_2 = (temp_f2_2 * temp_f9) - (temp_f7_4 * temp_f0);
    temp_f4_3 = (temp_f0 * temp_f8_4) - (temp_f9 * temp_f3_3);
    temp_f1_5 = (f32) temp_f5_2;
    *(f32*)((char*)(temp_r1)  + 0xc0) = temp_f5_2;
    temp_f2_3 = (f32) temp_f4_3;
    temp_f3_4 = (temp_f3_3 * temp_f7_4) - (temp_f8_4 * temp_f2_2);
    *(f32*)((char*)(temp_r1)  + 0xc4) = temp_f4_3;
    temp_f2_4 = (f32) temp_f3_4;
    *(f32*)((char*)(temp_r1)  + 0xc8) = temp_f3_4;
    var_f4_2 = (temp_f2_4 * temp_f2_4) + ((temp_f1_5 * temp_f1_5) + (temp_f2_3 * temp_f2_3));
    if (var_f4_2 != 0.0f) {
        if (var_f4_2 > 0.0f) {
            temp_f1_6 = __frsqrte(var_f4_2);
            temp_f1_7 = 0.5 * temp_f1_6 * -(((f64) var_f4_2 * (temp_f1_6 * temp_f1_6)) - 3.0);
            temp_f1_8 = 0.5 * temp_f1_7 * -(((f64) var_f4_2 * (temp_f1_7 * temp_f1_7)) - 3.0);
            var_f4_2 = (f32) ((f64) var_f4_2 * (0.5 * temp_f1_8 * -(((f64) var_f4_2 * (temp_f1_8 * temp_f1_8)) - 3.0)));
        } else if (var_f4_2 < 0.0f) {
            var_f4_2 = floatNaN();
        } else {
            *(f32*)((char*)(temp_r1)  + 0x10) = var_f4_2;
            temp_r4_2 = *(f32*)((char*)(temp_r1)  + 0x10);
            temp_r3_2 = *( s32* )&temp_r4_2 & 0x7F800000;
            switch (temp_r3_2) {                    /* switch 2; irregular */
            case 0x7F800000:                        /* switch 2 */
                if (*( s32* )&temp_r4_2 & 0x7FFFFF) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 2;
                }
                break;
            case 0x0:                               /* switch 2 */
                if (*( s32* )&temp_r4_2 & 0x7FFFFF) {
                    var_r0_2 = 5;
                } else {
                    var_r0_2 = 3;
                }
                break;
            default:                                /* switch 2 */
                var_r0_2 = 4;
                break;
            }
            if (var_r0_2 == 1) {
                var_f4_2 = floatNaN();
            }
        }
        var_f6 = 1.0f / var_f4_2;
    }
    temp_f2_5 = *(u32*)((char*)(temp_r1)  + 0xc4) * var_f6;
    temp_f1_9 = *(f32*)((char*)(temp_r1)  + 0xc8) * var_f6;
    temp_f9_2 = *(f32*)((char*)(temp_r1)  + 0xb8);
    temp_f0_2 = *(f32*)((char*)(temp_r1)  + 0xc0) * var_f6;
    temp_f7_5 = *(f32*)((char*)(temp_r1)  + 0xb0);
    temp_f6 = (f32) temp_f2_5;
    temp_f5_3 = *(f32*)((char*)(temp_r1)  + 0xb4);
    temp_f3_5 = (f32) temp_f1_9;
    *(f32*)((char*)(temp_r1)  + 0xc0) = temp_f0_2;
    temp_f8_5 = (f32) temp_f0_2;
    *(f32*)((char*)(temp_r1)  + 0xc4) = temp_f2_5;
    *(f32*)((char*)(temp_r1)  + 0xc8) = temp_f1_9;
    temp_f1_10 = temp_f9_2 * temp_f8_5;
    temp_f4_4 = (temp_f6 * temp_f9_2) - (temp_f5_3 * temp_f3_5);
    temp_f3_6 = (temp_f3_5 * temp_f7_5) - temp_f1_10;
    *(f32*)((char*)(temp_r1)  + 0xd0) = temp_f4_4;
    temp_f2_6 = (temp_f8_5 * temp_f5_3) - (temp_f7_5 * temp_f6);
    *(f32*)((char*)(temp_r1)  + 0xd4) = temp_f3_6;
    *(f32*)((char*)(temp_r1)  + 0xd8) = temp_f2_6;
    fn_1_2A0400((f32 *)((char *)temp_r1 + 0x60), temp_r27, (void *)((char*)arg0 + 0x80), temp_f1_10, temp_f2_6, temp_f3_6, temp_f4_4, temp_f5_3);
    fn_1_2A0464((void *)((char*)temp_r1 + 0x50), (void *)((char*)temp_r1 + 0xB0), (void *)((char*)temp_r1 + 0x60));
    *(f32*)((char*)(arg2)  + 0x200) = (f32) -(f32) fn_800821C8(*(f32*)((char*)(temp_r1)  + 0x54), *(f32*)((char*)(temp_r1)  + 0x58));
    *(f32*)((char*)(arg2)  + 0x204) = (f32) ((*(f32*)((char*)(arg2)  + 0x228) * *(f32*)((char*)(arg2)  + 0x238)) + ((*(f32*)((char*)(arg2)  + 0x220) * *(f32*)((char*)(arg2)  + 0x230)) + (*(f32*)((char*)(arg2)  + 0x224) * *(f32*)((char*)(arg2)  + 0x234))));
    temp_f4_5 = *(f32*)((char*)(arg2)  + 0x240);
    temp_f3_7 = *(f32*)((char*)(arg2)  + 0x230);
    temp_f6_2 = *(f32*)((char*)(arg2)  + 0x248);
    temp_f5_4 = *(f32*)((char*)(arg2)  + 0x238);
    *(f32*)((char*)(arg2)  + 0x208) = (f32) ((temp_f6_2 * temp_f5_4) + ((temp_f4_5 * temp_f3_7) + (*(f32*)((char*)(arg2)  + 0x244) * *(f32*)((char*)(arg2)  + 0x234))));
    fn_1_29DF14(arg0, arg1, arg2, farg0, farg1);
    temp_r26 = (f32 *)((char *)arg2 + 0x10);
    fn_1_297AD4((void *)((char*)temp_r1 + 0x90), temp_r28, (void *)((char*)arg0 + 0x50));
    fn_1_297AD4((void *)((char*)temp_r1 + 0xA0), temp_r27, (void *)((char*)arg0 + 0x90));
    temp_r0 = (f32 *)((char*)temp_r26 + 0x100);
    *(f32*)((char*)(arg2)  + 0x0) = (f32) (*(f32*)((char*)(temp_r1)  + 0xa0) - *(f32 *)((char *)temp_r1 + 0x90));
    *(f32*)((char*)(arg2)  + 0x4) = (f32) (*(f32*)((char*)(temp_r1)  + 0xa4) - *(f32 *)((char *)temp_r1 + 0x94));
    *(f32*)((char*)(arg2)  + 0x8) = (f32) (*(f32*)((char*)(temp_r1)  + 0xa8) - *(f32*)((char*)(temp_r1)  + 0x98));
    *(void **)((char *)temp_r26 + 0x1d8) = (void *) ((f32 *)((char*)temp_r26 + 0x10));
    *(void **)((char *)temp_r26 + 0x1e4) = (void *) ((f32 *)((char*)temp_r26 + 0x40));
    *(void **)((char *)temp_r26 + 0x1d4) = (void *) ((f32 *)((char*)temp_r26 + 0x70));
    *(void**)((char*)(temp_r26)  + 0x1e0) = temp_r0;
    *(u32*)((char*)(temp_r26)  + 0x1e8) = 0;
    *(u32*)((char*)(temp_r26)  + 0x1ec) = 0;
    var_r5 = (*(u32*)((char*)(temp_r26)  + 0x19c) * *(u32*)((char*)(temp_r26)  + 0x194)) - 1;
    var_r6 = var_r5 * 4;
loop_41:
    if (var_r5 >= 0) {
        var_r5 -= 1;
        *(f32 *)((char *)(*(void **)((char *)temp_r26 + 0x190)) + var_r6) = 0.0f;
        var_r6 -= 4;
        goto loop_41;
    }
    var_r5_2 = temp_r26;
    var_r4 = 0;
loop_44:
    if (var_r4 >= 0) {
        var_r4 -= 1;
        *(f32*)((char*)(var_r5_2)  + 0xc) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x8) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x4) = 0.0f;
        *(f32*)((char*)(var_r5_2)  + 0x0) = 0.0f;
        var_r5_2 = (f32 *)((char*)(f32 *)((char*)var_r5_2 + 0x10));
        goto loop_44;
    }
    temp_f13 = *(f32 *)((char *)temp_r1 + 0x94) - *(f32*)((char*)(temp_r30)  + 0x34);
    temp_f7_6 = *(f32*)((char*)(temp_r1)  + 0x98) - *(f32*)((char*)(temp_r30)  + 0x38);
    temp_f12 = *(f32*)((char*)(temp_r1)  + 0x90) - *(f32*)((char*)(temp_r30)  + 0x30);
    temp_f0_3 = (f32) temp_f13;
    temp_r6 = (void *)((char *)temp_r26 + *(u32 *)((char *)temp_r26 + 0x1e8));
    temp_f6_3 = *(f32*)((char*)(temp_r1)  + 0xa4) - *(f32*)((char*)(temp_r29)  + 0x34);
    temp_f27 = (f32) temp_f7_6;
    temp_f4_6 = *(f32*)((char*)(temp_r1)  + 0xa8) - *(f32*)((char*)(temp_r29)  + 0x38);
    *(f32*)((char*)(temp_r6)  + 0x78) = 0.0f;
    temp_f11 = *(f32*)((char*)(temp_r1)  + 0xa0) - *(f32*)((char*)(temp_r29)  + 0x30);
    temp_f1_11 = (f32) temp_f6_3;
    *(f32*)((char*)(temp_r6)  + 0x74) = 0.0f;
    temp_f5_5 = (f32) temp_f4_6;
    *(f32*)((char*)(temp_r6)  + 0x70) = 0.0f;
    *(f32*)((char*)(temp_r6)  + 0x70) = 1.0f;
    *(f32*)((char*)(temp_r6)  + 0x80) = 0.0f;
    *(f32*)((char*)(temp_r6)  + 0x84) = (f32) (1.0f * temp_f27);
    *(f32*)((char*)(temp_r6)  + 0x88) = (f32) (-temp_f0_3 * 1.0f);
    *(f32*)((char*)(temp_r1)  + 0x40) = temp_f12;
    *(u32 *)((char *)temp_r6 + 0x94) = *(u32 *)((char *)temp_r26 + 0x1ec);
    *(u32*)((char*)(temp_r6)  + 0x90) = 0;
    *(f32*)((char*)(temp_r1)  + 0x44) = temp_f13;
    temp_r4_3 = (void *)((char *)temp_r0 + *(u32 *)((char *)temp_r26 + 0x1e8));
    *(f32*)((char*)(temp_r4_3)  + 0x8) = 0.0f;
    *(f32*)((char*)(temp_r4_3)  + 0x4) = 0.0f;
    *(f32*)((char*)(temp_r4_3)  + 0x0) = 0.0f;
    *(f32*)((char*)(temp_r4_3)  + 0x0) = -1.0f;
    *(f32*)((char*)(temp_r4_3)  + 0x10) = 0.0f;
    *(f32*)((char*)(temp_r4_3)  + 0x14) = (f32) (-1.0f * temp_f5_5);
    *(f32*)((char*)(temp_r4_3)  + 0x18) = (f32) (-temp_f1_11 * -1.0f);
    *(f32*)((char*)(temp_r1)  + 0x48) = temp_f7_6;
    *(u32 *)((char *)temp_r4_3 + 0x24) = *(u32 *)((char *)temp_r26 + 0x1ec);
    *(u32*)((char*)(temp_r4_3)  + 0x20) = 0;
    *(f32*)((char*)(temp_r1)  + 0x30) = temp_f11;
    temp_r9 = (void *)((char *)temp_r26 + *(u32 *)((char *)temp_r26 + 0x1e8));
    *(f32*)((char*)(temp_r1)  + 0x34) = temp_f6_3;
    *(f32*)((char*)(temp_r1)  + 0x38) = temp_f4_6;
    *(f32*)((char*)(temp_r9)  + 0xa8) = 0.0f;
    temp_f7_7 = (f32) temp_f12;
    *(f32*)((char*)(temp_r9)  + 0xa4) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0xa0) = 0.0f;
    *(f32*)((char*)(temp_r9)  + 0xa4) = 1.0f;
    temp_f6_4 = (f32) temp_f11;
    temp_f7_8 = temp_f7_7 * 1.0f;
    *(f32*)((char*)(temp_r9)  + 0xb0) = (f32) (-temp_f27 * 1.0f);
    *(f32*)((char*)(temp_r9)  + 0xb4) = 0.0f;
    temp_f3_8 = temp_f0_3 * 1.0f;
    temp_f5_6 = -temp_f5_5 * -1.0f;
    *(f32*)((char*)(temp_r9)  + 0xb8) = temp_f7_8;
    temp_f6_5 = temp_f6_4 * -1.0f;
    temp_f4_7 = -temp_f7_7 * 1.0f;
    temp_f2_7 = -temp_f6_4;
    *(u32 *)((char *)temp_r9 + 0xc4) = *(u32 *)((char *)temp_r26 + 0x1ec) + 1;
    temp_f1_12 = temp_f2_7 * -1.0f;
    *(u32*)((char*)(temp_r9)  + 0xc0) = 0;
    temp_r9_2 = (void *)((char *)temp_r0 + *(u32 *)((char *)temp_r26 + 0x1e8));
    *(f32*)((char*)(temp_r9_2)  + 0x38) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x34) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x30) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x34) = -1.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x40) = temp_f5_6;
    *(f32*)((char*)(temp_r9_2)  + 0x44) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0x48) = temp_f6_5;
    *(u32 *)((char *)temp_r9_2 + 0x54) = *(u32 *)((char *)temp_r26 + 0x1ec) + 1;
    *(u32*)((char*)(temp_r9_2)  + 0x50) = 0;
    temp_r9_3 = (void *)((char *)temp_r26 + *(u32 *)((char *)temp_r26 + 0x1e8));
    *(f32*)((char*)(temp_r9_3)  + 0xd8) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0xd4) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0xd0) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0xd8) = 1.0f;
    *(f32*)((char*)(temp_r9_3)  + 0xe0) = temp_f3_8;
    *(f32*)((char*)(temp_r9_3)  + 0xe4) = temp_f4_7;
    *(f32*)((char*)(temp_r9_3)  + 0xe8) = 0.0f;
    *(u32 *)((char *)temp_r9_3 + 0xf4) = *(u32 *)((char *)temp_r26 + 0x1ec) + 2;
    *(u32*)((char*)(temp_r9_3)  + 0xf0) = 0;
    temp_r9_4 = (void *)((char *)temp_r0 + *(u32 *)((char *)temp_r26 + 0x1e8));
    *(f32*)((char*)(temp_r9_4)  + 0x68) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0x64) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0x60) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0x68) = -1.0f;
    *(f32*)((char*)(temp_r9_4)  + 0x70) = (f32) (temp_f1_11 * -1.0f);
    *(f32*)((char*)(temp_r9_4)  + 0x74) = temp_f1_12;
    *(f32*)((char*)(temp_r9_4)  + 0x78) = 0.0f;
    *(u32 *)((char *)temp_r9_4 + 0x84) = *(u32 *)((char *)temp_r26 + 0x1ec) + 2;
    *(u32*)((char*)(temp_r9_4)  + 0x80) = 0;
    *(u32*)((char*)(temp_r26)  + 0x1ec) = (s32) (*(char**)((char*)(temp_r26)  + 0x1ec) + 3);
    temp_r7 = *(u32*)((char*)(temp_r26)  + 0x1e8);
    *(u32*)((char*)(temp_r26)  + 0x1e8) = (s32) (temp_r7 + 0x90);
    *(u32*)((char*)(temp_r26)  + 0x1d0) = (s32) *(u32*)((char*)(temp_r26)  + 0x1ec);
    *(u32*)((char*)(temp_r26)  + 0x1dc) = (s32) *(u32*)((char*)(temp_r26)  + 0x1ec);
    fn_1_2A1058(temp_r30, (void *)((char *)temp_r26 + 0x1D0), (void *)((char *)temp_r26 + 0x190), (void *)temp_r26, (void *)(u32)temp_r7, (void *)0, temp_r9_4, temp_f1_12, temp_f2_7, temp_f3_8, temp_f4_7, temp_f5_6, temp_f6_5, temp_f7_8, -1.0f, 1.0f, 0.0f, temp_f11, temp_f12, 0.0f);
    temp_r28_2 = (f32 *)((char*)temp_r26 + 0x1DC);
    *(u32*)((char*)(temp_r26)  + 0x1d0) = (s32) *(u32*)((char*)(temp_r26)  + 0x1ec);
    *(u32*)((char*)(temp_r26)  + 0x1dc) = (s32) *(u32*)((char*)(temp_r26)  + 0x1ec);
    fn_1_2A1058(temp_r29, (void *)temp_r28_2, (void *)((char *)temp_r26 + 0x190), (void *)temp_r26, (void *)(u32)temp_r7, (void *)0, temp_r9_4, temp_f1_12, temp_f2_7, temp_f3_8, temp_f4_7, temp_f5_6, temp_f6_5, temp_f7_8, -1.0f, 1.0f, 0.0f, temp_f11, temp_f12, 0.0f);
    temp_r23 = (f32 *)((char*)temp_r26 + 0x190);
    temp_f5_7 = farg0 * *(f32*)((char*)(arg0)  + 0xfc) * *(f32*)((char*)(arg1)  + 0x8);
    temp_f4_8 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f3_9 = *(f32*)((char*)(arg2)  + 0x10);
    temp_f6_6 = -1.0f * *(f32*)((char*)(arg0)  + 0xf8) * farg1;
    temp_f2_8 = *(f32*)((char*)(temp_r26)  + 0x4);
    temp_f31 = (temp_f6_6 * temp_f3_9) + (temp_f5_7 * *(f32*)((char*)(arg2)  + 0x0));
    temp_f30 = (temp_f6_6 * temp_f2_8) + (temp_f5_7 * temp_f4_8);
    temp_f29 = (temp_f6_6 * *(f32*)((char*)(temp_r26)  + 0x8)) + (temp_f5_7 * *(f32*)((char*)(arg2)  + 0x8));
    fn_1_29A5B0((void *)temp_r23, lbl_1_rodata_1B7F4);
    temp_r8 = *(void **)((char*)(temp_r26)  + 0x190);
    temp_r0_2 = *(u32*)((char*)(temp_r23)  + 0xc) * 4;
    temp_f0_4 = temp_f31 * *(f32*)((char*)(temp_r8)  + 0x0);
    temp_r6_2 = (void *)((char*)temp_r8 + temp_r0_2);
    temp_r7_2 = (void *)((char*)temp_r6_2 + temp_r0_2);
    *(f32*)((char*)(temp_r1)  + 0x20) = temp_f0_4;
    temp_f0_5 = temp_f31 * *(f32*)((char*)(temp_r8)  + 0x4);
    *(f32*)((char*)(temp_r1)  + 0x24) = temp_f0_5;
    temp_f0_6 = temp_f31 * *(f32*)((char*)(temp_r8)  + 0x8);
    *(f32*)((char*)(temp_r1)  + 0x28) = temp_f0_6;
    temp_f2_9 = (temp_f30 * *(f32*)((char*)(temp_r6_2)  + 0x0)) + (f32) temp_f0_4;
    *(f32*)((char*)(temp_r1)  + 0x20) = temp_f2_9;
    temp_f1_13 = (temp_f30 * *(f32*)((char*)(temp_r6_2)  + 0x4)) + (f32) temp_f0_5;
    *(f32*)((char*)(temp_r1)  + 0x24) = temp_f1_13;
    temp_f0_7 = (temp_f30 * *(f32*)((char*)(temp_r6_2)  + 0x8)) + (f32) temp_f0_6;
    *(f32*)((char*)(temp_r1)  + 0x28) = temp_f0_7;
    temp_f3_10 = *(f32*)((char*)(temp_r7_2)  + 0x0);
    *(f32*)((char*)(temp_r1)  + 0x20) = (f32) ((temp_f29 * temp_f3_10) + (f32) temp_f2_9);
    temp_f2_10 = *(f32*)((char*)(temp_r7_2)  + 0x4);
    *(f32*)((char*)(temp_r1)  + 0x24) = (f32) ((temp_f29 * temp_f2_10) + (f32) temp_f1_13);
    temp_f1_14 = *(f32*)((char*)(temp_r7_2)  + 0x8);
    *(f32*)((char*)(temp_r1)  + 0x28) = (f32) ((temp_f29 * temp_f1_14) + (f32) temp_f0_7);
    fn_1_2A129C(temp_r30, (s32 *) ((f32 *)((char*)temp_r26 + 0x1D0)), (void *)((char*)temp_r1 + 0x20));
    fn_1_2A129C(temp_r29, (s32 *) temp_r28_2, (void *)((char*)temp_r1 + 0x20));
    return 0x4C0;
}
s32 fn_1_29F394(s32 arg0, s16 arg1) {
    if (arg0 != 0) {
        fn_80006FAC((void *)(u32)(arg0 + 0x250), &fn_1_297E1C, 0xD0, 3);
        if (arg1 > 0) {
            fn_80006E00((void *)arg0);
        }
    }
    return arg0;
}
void * fn_1_29F3F8(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37674;
        fn_80006FAC((void *)((char*)arg0 + 0x20), &fn_1_25FD64, 0x40, 2);
        fn_1_29A940((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64((char*)(arg0), (s32)(*(s32*)((char*)(arg0)  + 0x4)));
        }
    }
    return arg0;
}

}
