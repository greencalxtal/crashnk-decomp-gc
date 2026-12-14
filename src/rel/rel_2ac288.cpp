// REL unit .text 0x2AC288..0x2AD1E0 (carved from auto/tu_2ac288):
// fn_1_2AC288 wrapper (fn_1_2AC304 + fn_1_2AC88C decode);
// fn_1_2AC304 tensor build (fabsf products, frsqrte,
// axis stores at +0x10..0x3C); fn_1_2AC88C bytecode decoder
// (opcodes 0x13-0x6F, fn_1_2380DC/fn_1_2381A0 on unknown).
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
static inline f32 fabsf(f32 x) { return __fabsf(x); }


extern "C" {
u8 fn_1_2AC288(void *arg0, s32 arg1, void*arg2, void *arg3, void *arg4);
void fn_1_2AC304(void *arg0, void *arg1, s32 *arg2, f32 *arg3, void *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C);
void fn_1_2AC88C(void *arg0, s32 *arg1, void *arg2);
void* fn_1_23624C();
void fn_1_2380DC(void* arg0_, const char* fmt, ...);
s32 fn_1_2381A0(s32);

u8 fn_1_2AC288(void *arg0, s32 arg1, void*arg2, void *arg3, void *arg4) {
    f32 _spbuf32[34];
    *(u32*)((char*)(arg0)  + 0x44) = arg1;
    fn_1_2AC304(arg0, arg3, (s32 *)arg2, (f32 *)arg4, (void *)_spbuf32, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *( f32 *)((char*)_spbuf32 + 68) = 0;
    *(u8*)((char*)(arg0)  + 0x40) = 0U;
    fn_1_2AC88C(arg0, (s32 *)_spbuf32, (void *)(u32)(arg1 + 0x20));
    return *(u8*)((char*)(arg0)  + 0x40);
}
void fn_1_2AC304(void *arg0, void *arg1, s32 *arg2, f32 *arg3, void *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C) {
    f32 _spbuf32[44];
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f19_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20_2;
    f32 temp_f25;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f4;
    f64 temp_f18;
    f64 temp_f19;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    f64 temp_f20;
    s32 temp_r4_6;
    s32 var_r0;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r8;

    temp_f6 = *(f32*)((char*)(arg2)  + 0x4);
    temp_f2 = *(f32*)((char*)(arg2)  + 0x0);
    temp_f8 = *(f32*)((char*)(arg2)  + 0x10);
    temp_f0 = *(f32*)((char*)(arg2)  + 0xc);
    temp_f10 = *(f32*)((char*)(arg2)  + 0x1c);
    temp_f25 = *(f32*)((char*)(arg2)  + 0x18);
    temp_f3 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f4 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f5 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f7 = *(f32*)((char*)(arg2)  + 0x8);
    temp_f9 = *(f32*)((char*)(arg2)  + 0x14);
    temp_f11 = *(f32*)((char*)(arg2)  + 0x20);
    temp_f19 = fabsf(temp_f4 * (f32) temp_f8);
    temp_f1 = *arg3;
    temp_f20 = fabsf(temp_f5 * (f32) temp_f25);
    temp_f18 = fabsf(temp_f5 * (f32) temp_f10);
    temp_f30 = (f32) fabsf(temp_f3 * (f32) temp_f2);
    temp_f29 = (f32) fabsf(temp_f4 * (f32) temp_f0);
    temp_f31 = (f32) fabsf(temp_f3 * (f32) temp_f6);
    *( f32 *)((char*)_spbuf32 + 48) = temp_f2;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f6;
    *( f32 *)((char*)_spbuf32 + 56) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 96) = temp_f2;
    *( f32 *)((char*)_spbuf32 + 100) = temp_f6;
    *( f32 *)((char*)_spbuf32 + 104) = temp_f7;
    *( f32 *)((char*)_spbuf32 + 108) = arg_sp4C;
    temp_f7_2 = temp_f1 + ((f32) temp_f20 + (temp_f30 + temp_f29));
    temp_f13 = temp_f1 + ((f32) temp_f18 + (temp_f31 + (f32) temp_f19));
    *( f32 *)((char*)_spbuf32 + 32) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f8;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f9;
    *( f32 *)((char*)_spbuf32 + 80) = temp_f0;
    *( f32 *)((char*)_spbuf32 + 84) = temp_f8;
    *( f32 *)((char*)_spbuf32 + 88) = temp_f9;
    *( f32 *)((char*)_spbuf32 + 92) = arg_sp3C;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f25;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f10;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f11;
    *( f32 *)((char*)_spbuf32 + 64) = temp_f25;
    *( f32 *)((char*)_spbuf32 + 68) = temp_f10;
    *( f32 *)((char*)_spbuf32 + 72) = temp_f11;
    *( f32 *)((char*)_spbuf32 + 76) = arg_sp2C;
    temp_f19_2 = *(f32*)((char*)(arg2)  + 0x24);
    temp_r8 = *(void **)((char*)(arg0)  + 0x44);
    temp_f20_2 = *(f32*)((char*)(arg2)  + 0x2c);
    temp_f12 = *(f32*)((char*)(arg2)  + 0x28);
    temp_f1_2 = temp_f1 + ((f32) fabsf(temp_f5 * (f32) temp_f11) + ((f32) fabsf(temp_f3 * (f32) temp_f7) + (f32) fabsf(temp_f4 * (f32) temp_f9)));
    *(f32*)((char*)(arg0)  + 0x20) = (s32) (((((0.0f - temp_f7_2) + temp_f19_2) - *(f32 *)((char *)temp_r8 + 0x10)) * *(f32*)((char*)(temp_r8)  + 0x1c)) - 0.5f);
    temp_r4 = *(void **)((char*)(arg0)  + 0x44);
    *(f32 *)((char *)arg0 + 0x10) = (s32) ((((temp_f7_2 + temp_f19_2) - *(f32 *)((char *)temp_r4 + 0x10)) * *(f32*)((char*)(temp_r4)  + 0x1c)) - 0.5f);
    temp_r4_2 = *(void **)((char*)(arg0)  + 0x44);
    *(f32*)((char*)(arg0)  + 0x24) = (s32) (((((0.0f - temp_f13) + temp_f12) - *(f32 *)((char *)temp_r4_2 + 0x14)) * *(f32*)((char*)(temp_r4_2)  + 0x1c)) - 0.5f);
    temp_r4_3 = *(void **)((char*)(arg0)  + 0x44);
    *(f32*)((char*)(arg0)  + 0x14) = (s32) ((((temp_f13 + temp_f12) - *(f32 *)((char *)temp_r4_3 + 0x14)) * *(f32*)((char*)(temp_r4_3)  + 0x1c)) - 0.5f);
    temp_r4_4 = *(void **)((char*)(arg0)  + 0x44);
    *(f32*)((char*)(arg0)  + 0x28) = (s32) (((((0.0f - temp_f1_2) + temp_f20_2) - *(f32 *)((char *)temp_r4_4 + 0x18)) * *(f32*)((char*)(temp_r4_4)  + 0x1c)) - 0.5f);
    temp_r4_5 = *(void **)((char*)(arg0)  + 0x44);
    *(f32 *)((char *)arg0 + 0x18) = (s32) ((((temp_f1_2 + temp_f20_2) - *(f32 *)((char *)temp_r4_5 + 0x18)) * *(f32*)((char*)(temp_r4_5)  + 0x1c)) - 0.5f);
    *(u32 *)((char *)arg0 + 0x30) = (s32)((*(s32 *)((char *)arg0 + 0x20) + *(s32 *)((char *)arg0 + 0x10)) >> 1);
    var_f4 = (temp_f5 * temp_f5) + ((temp_f3 * temp_f3) + (temp_f4 * temp_f4));
    *(u32 *)((char *)arg0 + 0x34) = (s32)((*(s32 *)((char *)arg0 + 0x24) + *(s32 *)((char *)arg0 + 0x14)) >> 1);
    *(u32 *)((char *)arg0 + 0x38) = (s32)((*(s32 *)((char *)arg0 + 0x28) + *(s32 *)((char *)arg0 + 0x18)) >> 1);
    if (var_f4 > 0.0f) {
        temp_f1_3 = __frsqrte(var_f4);
        temp_f1_4 = 0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0);
        temp_f1_5 = 0.5 * temp_f1_4 * -(((f64) var_f4 * (temp_f1_4 * temp_f1_4)) - 3.0);
        var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_5 * -(((f64) var_f4 * (temp_f1_5 * temp_f1_5)) - 3.0)));
    } else if (var_f4 < 0.0f) {
        var_f4 = __float_nan;
    } else {
        *( f32 *)((char*)_spbuf32 + 0) = var_f4;
        temp_r4_6 = *( s32* )&*( f32 *)((char*)_spbuf32 + 0) & 0x7F800000;
        switch (temp_r4_6) {                        /* irregular */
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
    *(u32*)((char*)(arg0)  + 0x3c) = (s32) (((*arg3 + var_f4) * *(f32*)((char*)(*(void**)((char*)(arg0) + 0x44)) + 0x1c)) - 0.5f);
    *(s32 *)((char *)arg4 + 0x10) = (*(s32 *)((char *)arg0 + 0x20) >> 0x10);
    *(s32 *)((char *)arg4 + 0x0) = ((*(s32 *)((char *)arg0 + 0x10) >> 0x10) + 1);
    *(s32 *)((char *)arg4 + 0x14) = (*(s32 *)((char *)arg0 + 0x24) >> 0x10);
    *(s32 *)((char *)arg4 + 0x4) = ((*(s32 *)((char *)arg0 + 0x14) >> 0x10) + 1);
    *(s32 *)((char *)arg4 + 0x18) = (*(s32 *)((char *)arg0 + 0x28) >> 0x10);
    *(s32 *)((char *)arg4 + 0x8) = ((*(s32 *)((char *)arg0 + 0x18) >> 0x10) + 1);
    *(s32 *)((char *)arg4 + 0x20) = ((s32) *(u32*)((char*)(arg0)  + 0x30) >> 0x10);
    *(s32 *)((char *)arg4 + 0x24) = ((s32) *(u32*)((char*)(arg0)  + 0x34) >> 0x10);
    *(s32 *)((char *)arg4 + 0x28) = ((s32) *(u32*)((char*)(arg0)  + 0x38) >> 0x10);
    *(s32 *)((char *)arg4 + 0x2c) = (((s32) *(u32*)((char*)(arg0)  + 0x3c) >> 0x10) + 1);
    *(u32*)((char*)(arg4)  + 0x30) = 0;
    *(u32*)((char*)(arg4)  + 0x34) = 0;
    *(u32*)((char*)(arg4)  + 0x38) = 0;
    *(u32*)((char*)(arg4)  + 0x3c) = 0;
    *(u32*)((char*)(arg4)  + 0x40) = 0;
    *(u32*)((char*)(arg4)  + 0x44) = 0;
}
void fn_1_2AC88C(void *arg0, s32 *arg1, void *arg2) {
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r4_3;
    s32 *temp_r5_3;
    s32 *var_r28;
    s32 temp_cr0_lt;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_7;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r6_7;
    s32 temp_r6_8;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 temp_r7_8;
    s32 temp_r7_9;
    s32 var_r0;
    s32 var_r3;
    s32 var_r4;
    s32 var_r5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_9;
    u8 temp_r3;
    u8 temp_r3_4;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_6;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_4;
    void *temp_r29;
    void *temp_r8;
    void *var_r29;

    var_r28 = arg1;
    var_r29 = arg2;
loop_1:
    temp_r3 = *(u8*)((char*)(var_r29)  + 0x0);
    if (*(u8 *)((char *)arg0 + 0x40) == 0) {
        switch (temp_r3) {
        case 0x13:
            temp_r7 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r3 = temp_r7 + ((temp_r7 >> 1) + 1);
            var_r0 = *(u32*)((char*)(var_r28)  + 0x24) + *(u32*)((char*)(var_r28)  + 0x28);
block_14:
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 4));
            if ((s32) (var_r0 + var_r3) > var_r5) {
                temp_r5 = *(u8*)((char*)(var_r29)  - 0x1);
                var_r29 = (void *)((char *)var_r29 + temp_r5);
                if (var_r0 < (s32) (var_r4 + var_r3)) {
                    fn_1_2AC88C(arg0, var_r28, (void *)((char *)var_r29 - temp_r5));
                }
            }
            goto loop_1;
        case 0x14:
            temp_r7_2 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x24) + (0xFF - *(u32*)((char*)(var_r28)  + 0x28));
            var_r3 = temp_r7_2 + ((temp_r7_2 >> 1) + 1);
            goto block_14;
        case 0x15:
            temp_r7_3 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r3 = temp_r7_3 + ((temp_r7_3 >> 1) + 1);
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + *(u32*)((char*)(var_r28)  + 0x28);
            goto block_14;
        case 0x16:
            temp_r7_4 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + (0xFF - *(u32*)((char*)(var_r28)  + 0x28));
            var_r3 = temp_r7_4 + ((temp_r7_4 >> 1) + 1);
            goto block_14;
        case 0x17:
            temp_r7_5 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r3 = temp_r7_5 + ((temp_r7_5 >> 1) + 1);
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + *(u32*)((char*)(var_r28)  + 0x24);
            goto block_14;
        case 0x18:
            temp_r7_6 = *(u32*)((char*)(var_r28)  + 0x2c);
            var_r4 = *(u32*)((char*)(var_r29)  + 0x1) * 2;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 2;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + (0xFF - *(u32*)((char*)(var_r28)  + 0x24));
            var_r3 = temp_r7_6 + ((temp_r7_6 >> 1) + 1);
            goto block_14;
        case 0x19:
            var_r4 = *(u8*)((char*)(var_r29)  + 0x1) * 3;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 3;
            var_r3 = *(u32*)((char*)(var_r28)  + 0x2c) * 4;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + (*(u32*)((char*)(var_r28)  + 0x24) + *(u32*)((char*)(var_r28)  + 0x28));
            goto block_14;
        case 0x1A:
            var_r4 = *(u8*)((char*)(var_r29)  + 0x1) * 3;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 3;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + (*(u32*)((char*)(var_r28)  + 0x24) + (0xFF - *(u32*)((char*)(var_r28)  + 0x28)));
            var_r3 = *(u32*)((char*)(var_r28)  + 0x2c) * 4;
            goto block_14;
        case 0x1B:
            var_r4 = *(u8*)((char*)(var_r29)  + 0x1) * 3;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 3;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + ((0xFF - *(u32*)((char*)(var_r28)  + 0x24)) + *(u32*)((char*)(var_r28)  + 0x28));
            var_r3 = *(u32*)((char*)(var_r28)  + 0x2c) * 4;
            goto block_14;
        case 0x1C:
            var_r4 = *(u8*)((char*)(var_r29)  + 0x1) * 3;
            var_r5 = *(u32*)((char*)(var_r29)  + 0x2) * 3;
            var_r3 = *(u32*)((char*)(var_r28)  + 0x2c) * 4;
            var_r0 = *(u32*)((char*)(var_r28)  + 0x20) + ((0xFF - *(u32*)((char*)(var_r28)  + 0x24)) + (0xFF - *(u32*)((char*)(var_r28)  + 0x28)));
            goto block_14;
        case 0x10:
        case 0x11:
        case 0x12:
            temp_r5_2 = *(u8*)((char*)(var_r29)  + 0x2);
            temp_r3_2 = &var_r28[temp_r3];
            temp_r4 = *(u8*)((char*)(var_r29)  + 0x1);
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 4));
            if ((s32) *(u32*)((char*)(temp_r3_2)  - 0x40) > (s32) temp_r5_2) {
                temp_r0 = *(u8*)((char*)(var_r29)  - 0x1);
                var_r29 = (void *)((char *)var_r29 + temp_r0);
                if ((s32) *(u32*)((char*)(temp_r3_2)  - 0x30) < (s32) temp_r4) {
                    fn_1_2AC88C(arg0, var_r28, (void *)((char *)var_r29 - temp_r0));
                }
            }
            goto loop_1;
        case 0x20:
        case 0x21:
        case 0x22:
            temp_r4_2 = *(u8*)((char*)(var_r29)  + 0x1);
            temp_r3_3 = &var_r28[temp_r3];
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 3));
            if ((s32) *(u32*)((char*)(temp_r3_3)  - 0x80) > (s32) temp_r4_2) {
                temp_r0_2 = *(u8*)((char*)(var_r29)  - 0x1);
                var_r29 = (void *)((char *)var_r29 + temp_r0_2);
                if ((s32) *(u32*)((char*)(temp_r3_3)  - 0x70) <= (s32) temp_r4_2) {
                    fn_1_2AC88C(arg0, var_r28, (void *)((char *)var_r29 - temp_r0_2));
                }
            }
            goto loop_1;
        case 0x23:
        case 0x24:
        case 0x25:
            temp_r5_3 = &var_r28[temp_r3];
            temp_r6 = (*(u32*)((char*)(var_r29)  + 0x3) << 8) + *(u32*)((char*)(var_r29)  + 0x4);
            temp_r29 = (void *)((char*)var_r29 + 7);
            if ((s32) *(u32*)((char*)(temp_r5_3)  - 0x8c) <= (s32) *(u8*)((char*)(var_r29)  + 0x2)) {
                var_r29 = (void *)((char *)(u32)temp_r29 + temp_r6);
            } else {
                temp_cr0_lt = (s32) *(u32*)((char*)(temp_r5_3)  - 0x7c) < (s32) *(u32*)((char*)(var_r29)  + 0x1);
                temp_r0_3 = (*(u32*)((char*)(temp_r29)  - 0x2) << 8) + *(u32*)((char*)(temp_r29)  - 0x1);
                var_r29 = (void *)((char *)(u32)temp_r29 + temp_r0_3);
                if (temp_cr0_lt != 0) {
                    fn_1_2AC88C(arg0, var_r28, (void *)((char *)var_r29 - temp_r0_3 + temp_r6));
                }
            }
            goto loop_1;
        case 0x26:
        case 0x27:
        case 0x28:
            temp_r4_3 = &var_r28[temp_r3];
            if (((s32) *(u32*)((char*)(temp_r4_3)  - 0x98) >= (s32) *(u8*)((char*)(var_r29)  + 0x1)) && ((s32) *(u32*)((char*)(temp_r4_3)  - 0x88) < (s32) *(u8*)((char*)(var_r29)  + 0x2))) {
                var_r29 = (void *)((char*)(void *)((char*)var_r29 + 3));
                goto loop_1;
            }
            break;
        case 0x29:
        case 0x2A:
        case 0x2B:
            temp_r8 = (void *)((char*)arg0 + (temp_r3 * 4));
            if (((s32) *(u32*)((char*)(temp_r8)  - 0x94) >= (s32) ((*(u8*)((char*)(var_r29)  + 0x1) << 0x10) + ((*(u8*)((char*)(var_r29)  + 0x2) << 8) + *(u8*)((char*)(var_r29)  + 0x3)))) && ((s32) *(u32*)((char*)(temp_r8)  - 0x84) <= (s32) ((*(u32*)((char*)(var_r29)  + 0x4) << 0x10) + ((*(u8*)((char*)(var_r29)  + 0x5) << 8) + *(u8*)((char*)(var_r29)  + 0x6))))) {
                var_r29 = (void *)((char*)(void *)((char*)var_r29 + 7));
                goto loop_1;
            }
            break;
        case 0x5:
            var_r29 = (void *)((char *)var_r29 + 2 + *(u8 *)((char *)var_r29 + 0x1));
            goto loop_1;
        case 0x6:
            var_r29 = (void *)((char *)var_r29 + 3 + *(u8 *)((char *)var_r29 + 0x2) + ((*(u8 *)((char *)var_r29 + 0x1)) << 8));
            goto loop_1;
        case 0x7:
            var_r29 = (void *)((char *)var_r29 + 4 + *(u8 *)((char *)var_r29 + 0x3) + ((*(u8 *)((char *)var_r29 + 0x2)) << 8) + ((*(u8 *)((char *)var_r29 + 0x1)) << 0x10));
            goto loop_1;
        case 0x0:
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
            temp_r3_4 = *(u8*)((char*)(var_r29)  + 0x2);
            temp_r5_4 = *(u8*)((char*)(var_r29)  + 0x3);
            temp_r4_4 = (*(u32*)((char*)(var_r29)  + 0x1) + *(u32*)((char*)(var_r28)  + 0x30)) << temp_r3;
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 4));
            sp38 = temp_r4_4;
            temp_r3_5 = (temp_r3_4 + *(u32*)((char*)(var_r28)  + 0x34)) << temp_r3;
            sp3C = temp_r3_5;
            temp_r0_4 = (temp_r5_4 + *(u32*)((char*)(var_r28)  + 0x38)) << temp_r3;
            sp40 = temp_r0_4;
            temp_r5_5 = *(u32*)((char*)(var_r28)  + 0x40) + temp_r3;
            sp48 = temp_r5_5;
            temp_r5_6 = 0x10 - temp_r5_5;
            temp_r6_2 = (s32) *(u32*)((char*)(arg0)  + 0x20) >> temp_r5_6;
            sp18 = temp_r6_2;
            sp18 = temp_r6_2 - temp_r4_4;
            temp_r6_3 = (s32) *(u32*)((char*)(arg0)  + 0x24) >> temp_r5_6;
            sp1C = temp_r6_3;
            sp1C = temp_r6_3 - temp_r3_5;
            temp_r6_4 = (s32) *(u32*)((char*)(arg0)  + 0x28) >> temp_r5_6;
            sp20 = temp_r6_4;
            sp20 = temp_r6_4 - temp_r0_4;
            temp_r6_5 = (s32) *(u32*)((char*)(arg0)  + 0x10) >> temp_r5_6;
            sp8 = temp_r6_5;
            temp_r7_7 = temp_r6_5 + 1;
            sp8 = temp_r7_7;
            sp8 = temp_r7_7 - temp_r4_4;
            temp_r6_6 = (s32) *(u32*)((char*)(arg0)  + 0x14) >> temp_r5_6;
            spC = temp_r6_6;
            temp_r7_8 = temp_r6_6 + 1;
            spC = temp_r7_8;
            spC = temp_r7_8 - temp_r3_5;
            temp_r6_7 = (s32) *(u32*)((char*)(arg0)  + 0x18) >> temp_r5_6;
            sp10 = temp_r6_7;
            temp_r7_9 = temp_r6_7 + 1;
            sp10 = temp_r7_9;
            sp10 = temp_r7_9 - temp_r0_4;
            temp_r6_8 = (s32) *(u32*)((char*)(arg0)  + 0x30) >> temp_r5_6;
            sp28 = temp_r6_8;
            sp28 = temp_r6_8 - temp_r4_4;
            temp_r4_5 = (s32) *(u32*)((char*)(arg0)  + 0x34) >> temp_r5_6;
            sp2C = temp_r4_5;
            sp2C = temp_r4_5 - temp_r3_5;
            temp_r3_6 = (s32) *(u32*)((char*)(arg0)  + 0x38) >> temp_r5_6;
            sp30 = temp_r3_6;
            sp30 = temp_r3_6 - temp_r0_4;
            sp34 = ((s32) *(u32*)((char*)(arg0)  + 0x3c) >> temp_r5_6) + 1;
            sp4C = *(u32*)((char*)(var_r28)  + 0x44);
            temp_r0_5 = *(u32*)((char*)(var_r28)  + 0x3c);
            var_r28 = &sp8;
            sp44 = temp_r0_5;
            goto loop_1;
        case 0x9:
            temp_r4_6 = *(u8*)((char*)(var_r29)  + 0x1);
            if (var_r28 != &sp8) {
                sp8 = *(u32*)((char*)(var_r28)  + 0x0);
                spC = *(u32*)((char*)(var_r28)  + 0x4);
                sp10 = *(u32*)((char*)(var_r28)  + 0x8);
                sp14 = *(u32*)((char*)(var_r28)  + 0xc);
                sp18 = *(u32*)((char*)(var_r28)  + 0x10);
                sp1C = *(u32*)((char*)(var_r28)  + 0x14);
                sp20 = *(u32*)((char*)(var_r28)  + 0x18);
                sp24 = *(u32*)((char*)(var_r28)  + 0x1c);
                sp28 = *(u32*)((char*)(var_r28)  + 0x20);
                sp2C = *(u32*)((char*)(var_r28)  + 0x24);
                sp30 = *(u32*)((char*)(var_r28)  + 0x28);
                sp34 = *(u32*)((char*)(var_r28)  + 0x2c);
                sp38 = *(u32*)((char*)(var_r28)  + 0x30);
                sp3C = *(u32*)((char*)(var_r28)  + 0x34);
                sp40 = *(u32*)((char*)(var_r28)  + 0x38);
                sp44 = *(u32*)((char*)(var_r28)  + 0x3c);
                sp48 = *(u32*)((char*)(var_r28)  + 0x40);
                temp_r0_6 = *(u32*)((char*)(var_r28)  + 0x44);
                var_r28 = &sp8;
                sp4C = temp_r0_6;
            }
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 2));
            sp44 += temp_r4_6;
            goto loop_1;
        case 0xA:
            temp_r4_7 = (*(u8*)((char*)(var_r29)  + 0x1) << 8) + *(u8*)((char*)(var_r29)  + 0x2);
            if (var_r28 != &sp8) {
                sp8 = *(u32*)((char*)(var_r28)  + 0x0);
                spC = *(u32*)((char*)(var_r28)  + 0x4);
                sp10 = *(u32*)((char*)(var_r28)  + 0x8);
                sp14 = *(u32*)((char*)(var_r28)  + 0xc);
                sp18 = *(u32*)((char*)(var_r28)  + 0x10);
                sp1C = *(u32*)((char*)(var_r28)  + 0x14);
                sp20 = *(u32*)((char*)(var_r28)  + 0x18);
                sp24 = *(u32*)((char*)(var_r28)  + 0x1c);
                sp28 = *(u32*)((char*)(var_r28)  + 0x20);
                sp2C = *(u32*)((char*)(var_r28)  + 0x24);
                sp30 = *(u32*)((char*)(var_r28)  + 0x28);
                sp34 = *(u32*)((char*)(var_r28)  + 0x2c);
                sp38 = *(u32*)((char*)(var_r28)  + 0x30);
                sp3C = *(u32*)((char*)(var_r28)  + 0x34);
                sp40 = *(u32*)((char*)(var_r28)  + 0x38);
                sp44 = *(u32*)((char*)(var_r28)  + 0x3c);
                sp48 = *(u32*)((char*)(var_r28)  + 0x40);
                temp_r0_7 = *(u32*)((char*)(var_r28)  + 0x44);
                var_r28 = &sp8;
                sp4C = temp_r0_7;
            }
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 3));
            sp44 += temp_r4_7;
            goto loop_1;
        case 0xB:
            if (var_r28 != &sp8) {
                sp8 = *(u32*)((char*)(var_r28)  + 0x0);
                spC = *(u32*)((char*)(var_r28)  + 0x4);
                sp10 = *(u32*)((char*)(var_r28)  + 0x8);
                sp14 = *(u32*)((char*)(var_r28)  + 0xc);
                sp18 = *(u32*)((char*)(var_r28)  + 0x10);
                sp1C = *(u32*)((char*)(var_r28)  + 0x14);
                sp20 = *(u32*)((char*)(var_r28)  + 0x18);
                sp24 = *(u32*)((char*)(var_r28)  + 0x1c);
                sp28 = *(u32*)((char*)(var_r28)  + 0x20);
                sp2C = *(u32*)((char*)(var_r28)  + 0x24);
                sp30 = *(u32*)((char*)(var_r28)  + 0x28);
                sp34 = *(u32*)((char*)(var_r28)  + 0x2c);
                sp38 = *(u32*)((char*)(var_r28)  + 0x30);
                sp3C = *(u32*)((char*)(var_r28)  + 0x34);
                sp40 = *(u32*)((char*)(var_r28)  + 0x38);
                sp44 = *(u32*)((char*)(var_r28)  + 0x3c);
                sp48 = *(u32*)((char*)(var_r28)  + 0x40);
                temp_r0_8 = *(u32*)((char*)(var_r28)  + 0x44);
                var_r28 = &sp8;
                sp4C = temp_r0_8;
            }
            sp44 = (*(u8*)((char*)(var_r29)  + 0x1) << 0x18) + ((*(u8*)((char*)(var_r29)  + 0x2) << 0x10) + (*(u8*)((char*)(var_r29)  + 0x3) << 8) + *(u32 *)((char *)var_r29 + 0x4));
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 5));
            goto loop_1;
        case 0x30:
        case 0x31:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3A:
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x3E:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
            *(u32 *)((char *)arg0 + 0x40) = 1;
            return;
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
            temp_r0_9 = *(u8*)((char*)(var_r29)  + 0x1);
            if (var_r28 != &sp8) {
                sp8 = *(u32*)((char*)(var_r28)  + 0x0);
                spC = *(u32*)((char*)(var_r28)  + 0x4);
                sp10 = *(u32*)((char*)(var_r28)  + 0x8);
                sp14 = *(u32*)((char*)(var_r28)  + 0xc);
                sp18 = *(u32*)((char*)(var_r28)  + 0x10);
                sp1C = *(u32*)((char*)(var_r28)  + 0x14);
                sp20 = *(u32*)((char*)(var_r28)  + 0x18);
                sp24 = *(u32*)((char*)(var_r28)  + 0x1c);
                sp28 = *(u32*)((char*)(var_r28)  + 0x20);
                sp2C = *(u32*)((char*)(var_r28)  + 0x24);
                sp30 = *(u32*)((char*)(var_r28)  + 0x28);
                sp34 = *(u32*)((char*)(var_r28)  + 0x2c);
                sp38 = *(u32*)((char*)(var_r28)  + 0x30);
                sp3C = *(u32*)((char*)(var_r28)  + 0x34);
                sp40 = *(u32*)((char*)(var_r28)  + 0x38);
                sp44 = *(u32*)((char*)(var_r28)  + 0x3c);
                sp48 = *(u32*)((char*)(var_r28)  + 0x40);
                temp_r3_7 = *(u32*)((char*)(var_r28)  + 0x44);
                var_r28 = &sp8;
                sp4C = temp_r3_7;
            }
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 2));
            *(s32 *)((char *)&sp8 + (temp_r3 - 0x60) * 4 + 0x44) = (s32)temp_r0_9;
            goto loop_1;
        default:
            fn_1_2380DC((void *)((char *)fn_1_23624C() + 8), "unknown command %i\n", temp_r3);
            fn_1_2381A0((s32)(u32)((char *)fn_1_23624C() + 8));
            *(u32 *)0 = 0;
            break;
        }
    }
}

}
