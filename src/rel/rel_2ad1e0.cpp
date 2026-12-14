// REL unit .text 0x2AD1E0..0x2AEAE4 (carved from auto/tu_2ad1e0):
// ctor fn_1_2AD1E0 (fn_80007024 pairs, fn_1_2AD804 decode);
// segment math fn_1_2AD434 (fabsf/floor/ceil wraps);
// decoder fn_1_2AD804 (fixed-point byte shifts, fn_80007024,
// recursive fn_1_2AD804, fn_1_2380DC unknown command).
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

extern f32 lbl_1_bss_67154;
extern f32 lbl_1_rodata_1C280;
extern f32 lbl_1_rodata_1C284;


extern "C" {
u8 fn_1_2AD1E0(s32 *arg0, s32 arg1, void *arg2, void *arg3, void *arg4, void *arg5);
double floor(double x);
double ceil(double x);
void fn_1_2AD434(s32 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11);
void fn_1_2AD804(void *arg0, s32 *arg1, void *arg2, f32 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void* fn_1_23624C();
void fn_1_2380DC(void* arg0_, const char* fmt, ...);
s32 fn_1_2381A0(s32);
void fn_1_2493F0(void);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);

u8 fn_1_2AD1E0(s32 *arg0, s32 arg1, void *arg2, void *arg3, void *arg4, void *arg5) {
    f32 _spbuf32[31];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    void *temp_r7;

    *(u32*)((char*)(arg0)  + 0x58) = arg1;
    *(void**)((char*)(arg0)  + 0x10) = arg2;
    *(void**)((char*)(arg0)  + 0x54) = arg5;
    fn_80007024(&*( f32 *)((char*)_spbuf32 + 32), &fn_1_2493F0, 0, 0x10, 2);
    temp_f7 = *(f32*)((char*)(arg3)  + 0x8);
    temp_f0 = *(f32*)((char*)(arg2)  + 0x18);
    temp_f3 = *(f32*)((char*)(arg4)  + 0x8);
    temp_f6 = *(f32*)((char*)(arg3)  + 0x4);
    temp_f1 = *(f32*)((char*)(arg2)  + 0x14);
    temp_f2 = *(f32*)((char*)(arg4)  + 0x4);
    temp_f5 = *(f32*)((char*)(arg3)  + 0x0);
    temp_f0_2 = *(f32*)((char*)(arg2)  + 0x10);
    temp_f1_2 = *(f32*)((char*)(arg4)  + 0x0);
    *( s32 *)((char*)_spbuf32 + 0) = 0;
    *( f32 *)((char*)_spbuf32 + 4) = 0;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f5 - temp_f0_2;
    *( f32 *)((char*)_spbuf32 + 48) = temp_f1_2 - temp_f0_2;
    *( f32 *)((char*)_spbuf32 + 8) = 0;
    *( f32 *)((char*)_spbuf32 + 36) = temp_f6 - temp_f1;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f7 - temp_f0;
    *( f32 *)((char*)_spbuf32 + 52) = temp_f2 - temp_f1;
    *( f32 *)((char*)_spbuf32 + 56) = temp_f3 - temp_f0;
    *(f32*)((char*)(arg0)  + 0x30) = (f32) *(f32*)((char*)(arg3)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x34) = (f32) *(f32*)((char*)(arg3)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x38) = (f32) *(f32*)((char*)(arg3)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x3c) = (f32) *(f32*)((char*)(arg3)  + 0xc);
    *(f32*)((char*)(arg0)  + 0x40) = (f32) *(f32*)((char*)(arg4)  + 0x0);
    *(f32*)((char*)(arg0)  + 0x44) = (f32) *(f32*)((char*)(arg4)  + 0x4);
    *(f32*)((char*)(arg0)  + 0x48) = (f32) *(f32*)((char*)(arg4)  + 0x8);
    *(f32*)((char*)(arg0)  + 0x4c) = (f32) *(f32*)((char*)(arg4)  + 0xc);
    *(f32*)((char*)(arg0)  + 0x14) = (f32) (1.0f / *(f32*)((char*)(*(void**)((char*)(arg0) + 0x10)) + 0x1c));
    if ((temp_f1_2 - temp_f5) < 0.0f) {
        *(u32*)((char*)(arg0)  + 0x24) = 0;
        *(u32*)((char*)(arg0)  + 0x18) = 1;
    } else {
        *(u32*)((char*)(arg0)  + 0x18) = 0;
        *(u32*)((char*)(arg0)  + 0x24) = 1;
    }
    if ((temp_f2 - temp_f6) < 0.0f) {
        *(u32*)((char*)(arg0)  + 0x28) = 0;
        *(u32*)((char*)(arg0)  + 0x1c) = 1;
    } else {
        *(u32*)((char*)(arg0)  + 0x1c) = 0;
        *(u32*)((char*)(arg0)  + 0x28) = 1;
    }
    if ((temp_f3 - temp_f7) < 0.0f) {
        *(u32*)((char*)(arg0)  + 0x2c) = 0;
        *(u32*)((char*)(arg0)  + 0x20) = 1;
    } else {
        *(u32*)((char*)(arg0)  + 0x20) = 0;
        *(u32*)((char*)(arg0)  + 0x2c) = 1;
    }
    *(u8*)((char*)(arg0)  + 0x50) = 0U;
    temp_r7 = *(void **)((char*)(arg0)  + 0x54);
    *(f32*)((char*)(temp_r7)  + 0x4) = (f32) lbl_1_bss_67154;
    *( f32 *)((char*)_spbuf32 + 16) = 0;
    *( f32 *)((char*)_spbuf32 + 12) = 0;
    *( f32 *)((char*)_spbuf32 + 20) = 0;
    fn_1_2AD804(arg0, (s32 *)_spbuf32, (void *)((char *)arg2 + 0x20), &*(f32 *)((char *)_spbuf32 + 32), 0.0f, 0.0f, 0.0f, 0.0f);
    return *(u8*)((char*)(arg0)  + 0x50);
}
void fn_1_2AD434(s32 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11) {

    f32 arg_sp10;
    f32 arg_sp14;
    f32 arg_sp18;
    f32 arg_sp20;
    f32 arg_sp24;
    f32 arg_sp28;
    f32 arg_sp30;
    f32 arg_sp34;
    f32 arg_sp38;
    f32 arg_sp40;
    f32 arg_sp44;
    f32 arg_sp48;
    f32 arg_sp50;
    f32 arg_sp54;
    f32 arg_sp58;
    f32 arg_sp60;
    f32 arg_sp64;
    f32 arg_sp68;
    f32 arg_sp70;
    f32 arg_sp74;
    f32 arg_sp78;
    f32 arg_sp80;
    f32 arg_sp84;
    f32 arg_sp88;
    f32 arg_sp90;
    f32 arg_sp94;
    f32 arg_sp98;
    f32 arg_spA0;
    f32 arg_spA4;
    f32 arg_spA8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f21_4;
    f32 temp_f21_5;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f22_4;
    f32 temp_f22_5;
    f32 temp_f22_6;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f25_2;
    f32 temp_f25_3;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 temp_r9;
    void *temp_r10;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r8;

    temp_r7 = *(void **)((char*)(arg0)  + 0x58);
    temp_f5 = *(f32*)((char*)(arg0)  + 0x34);
    temp_r9 = *(u32*)((char*)(temp_r7)  + 0x18);
    temp_r10 = (void *)((char *)(*(void **)((char *)temp_r7 + 0x24)) + arg1 * 6);
    temp_r8 = (void *)((char *)(u32)temp_r9 + *(u32 *)((char *)temp_r10 + 0x4) * 0x10);
    temp_r7_2 = (void *)((char *)(u32)temp_r9 + *(u32 *)((char *)temp_r10 + 0x2) * 0x10);
    temp_r6 = (void *)((char *)(u32)temp_r9 + *(u32 *)((char *)temp_r10 + 0x0) * 0x10);
    temp_f2 = *(f32*)((char*)(temp_r7_2)  + 0x8);
    temp_f3 = *(f32*)((char*)(temp_r6)  + 0x8);
    temp_f4 = *(f32*)((char*)(temp_r7_2)  + 0x0);
    temp_f9 = temp_f3 - temp_f2;
    temp_f10 = *(f32*)((char*)(temp_r8)  + 0x8) - temp_f2;
    temp_f1 = *(f32*)((char*)(temp_r6)  + 0x0);
    temp_f22 = *(f32*)((char*)(temp_r8)  + 0x0) - temp_f4;
    temp_f2_2 = *(f32*)((char*)(temp_r6)  + 0x4);
    temp_f7 = *(f32*)((char*)(temp_r7_2)  + 0x4);
    temp_f8 = temp_f1 - temp_f4;
    temp_f21 = temp_f2_2 - temp_f7;
    temp_f13 = *(f32*)((char*)(temp_r8)  + 0x4) - temp_f7;
    temp_f0 = *(f32*)((char*)(arg0)  + 0x44);
    temp_f7_2 = *(f32*)((char*)(arg0)  + 0x30);
    temp_f10_2 = (temp_f10 * temp_f8) - (temp_f22 * temp_f9);
    temp_f8_2 = *(f32*)((char*)(arg0)  + 0x40);
    temp_f9_2 = (temp_f13 * temp_f9) - (temp_f10 * temp_f21);
    temp_f11 = (temp_f22 * temp_f21) - (temp_f13 * temp_f8);
    temp_f13_2 = *(f32*)((char*)(arg0)  + 0x38);
    temp_f6 = *(f32*)((char*)(arg0)  + 0x48);
    temp_f21_2 = (temp_f3 * temp_f11) + ((temp_f1 * temp_f9_2) + (temp_f2_2 * temp_f10_2));
    temp_f22_2 = ((temp_f11 * temp_f13_2) + ((temp_f9_2 * temp_f7_2) + (temp_f10_2 * temp_f5))) - temp_f21_2;
    temp_f21_3 = ((temp_f11 * temp_f6) + ((temp_f9_2 * temp_f8_2) + (temp_f10_2 * temp_f0))) - temp_f21_2;
    0.0f;
    if ((temp_f22_2 * temp_f21_3) != 0.0f) {
        temp_f27 = temp_f22_2 / (temp_f22_2 - temp_f21_3);
        temp_r6_2 = (void *)((char *)(u32)temp_r9 + *(u32 *)((char *)temp_r10 + 0x2) * 0x10);
        temp_f31 = *(f32*)((char*)(temp_r6_2)  + 0x8);
        temp_f21_4 = 1.0f - temp_f27;
        temp_f28 = *(f32*)((char*)(temp_r6_2)  + 0x0);
        temp_f30 = *(f32*)((char*)(temp_r6_2)  + 0x4);
        temp_f4_2 = temp_f28 - temp_f1;
        temp_f23 = temp_f21_4 * temp_f5;
        temp_f25 = temp_f21_4 * temp_f7_2;
        arg_sp90 = temp_f4_2;
        temp_f22_3 = temp_f31 - temp_f3;
        temp_r5 = (void *)((char *)(u32)temp_r9 + *(u32 *)((char *)temp_r10 + 0x4) * 0x10);
        temp_f7_3 = temp_f23 + (temp_f27 * temp_f0);
        arg_spA4 = temp_f23;
        temp_f23_2 = temp_f21_4 * temp_f13_2;
        arg_spA0 = temp_f25;
        temp_f5_2 = temp_f30 - temp_f2_2;
        arg_sp98 = temp_f22_3;
        temp_f6_2 = temp_f25 + (temp_f27 * temp_f8_2);
        arg_sp94 = temp_f5_2;
        temp_f13_3 = temp_f7_3 - temp_f2_2;
        arg_spA8 = temp_f23_2;
        temp_f24 = (temp_f22_3 * temp_f9_2) - (temp_f4_2 * temp_f11);
        arg_sp74 = temp_f13_3;
        arg_sp84 = temp_f24;
        temp_f8_3 = temp_f23_2 + (temp_f27 * temp_f6);
        temp_f22_4 = (temp_f5_2 * temp_f11) - (temp_f22_3 * temp_f10_2);
        temp_f5_3 = temp_f6_2 - temp_f1;
        arg_sp80 = temp_f22_4;
        temp_f25_2 = (temp_f4_2 * temp_f10_2) - (temp_f5_2 * temp_f9_2);
        temp_f4_3 = temp_f8_3 - temp_f3;
        arg_sp70 = temp_f5_3;
        temp_f26 = 0.0001f * ((temp_f11 * temp_f11) + ((temp_f9_2 * temp_f9_2) + (temp_f10_2 * temp_f10_2)));
        arg_sp88 = temp_f25_2;
        arg_sp78 = temp_f4_3;
        if (!(((temp_f4_3 * temp_f25_2) + ((temp_f5_3 * temp_f22_4) + (temp_f13_3 * temp_f24))) > temp_f26)) {
            temp_f0_2 = *(f32*)((char*)(temp_r5)  + 0x8);
            temp_f29 = *(f32*)((char*)(temp_r5)  + 0x4);
            temp_f21_5 = temp_f0_2 - temp_f3;
            temp_f3_2 = *(f32*)((char*)(temp_r5)  + 0x0);
            temp_f23_3 = temp_f29 - temp_f2_2;
            arg_sp40 = temp_f5_3;
            temp_f22_5 = temp_f3_2 - temp_f1;
            arg_sp64 = temp_f23_3;
            temp_f25_3 = (temp_f11 * temp_f22_5) - (temp_f9_2 * temp_f21_5);
            arg_sp60 = temp_f22_5;
            temp_f22_6 = (temp_f10_2 * temp_f21_5) - (temp_f11 * temp_f23_3);
            temp_f2_3 = (temp_f9_2 * temp_f23_3) - (temp_f10_2 * temp_f22_5);
            arg_sp68 = temp_f21_5;
            arg_sp50 = temp_f22_6;
            arg_sp54 = temp_f25_3;
            arg_sp58 = temp_f2_3;
            arg_sp44 = temp_f13_3;
            arg_sp48 = temp_f4_3;
            if (!(((temp_f4_3 * temp_f2_3) + ((temp_f5_3 * temp_f22_6) + (temp_f13_3 * temp_f25_3))) > temp_f26)) {
                temp_f4_4 = temp_f0_2 - temp_f31;
                temp_f1_2 = temp_f3_2 - temp_f28;
                temp_f5_4 = temp_f29 - temp_f30;
                arg_sp38 = temp_f4_4;
                temp_f3_3 = temp_f7_3 - temp_f30;
                arg_sp30 = temp_f1_2;
                temp_f0_3 = (temp_f11 * temp_f1_2) - (temp_f9_2 * temp_f4_4);
                arg_sp34 = temp_f5_4;
                temp_f13_4 = (temp_f10_2 * temp_f4_4) - (temp_f11 * temp_f5_4);
                temp_f4_5 = temp_f6_2 - temp_f28;
                arg_sp24 = temp_f0_3;
                temp_f5_5 = (temp_f9_2 * temp_f5_4) - (temp_f10_2 * temp_f1_2);
                arg_sp20 = temp_f13_4;
                temp_f2_4 = temp_f8_3 - temp_f31;
                arg_sp10 = temp_f4_5;
                arg_sp28 = temp_f5_5;
                arg_sp14 = temp_f3_3;
                arg_sp18 = temp_f2_4;
                if (!(((temp_f2_4 * temp_f5_5) + ((temp_f4_5 * temp_f13_4) + (temp_f3_3 * temp_f0_3))) < -temp_f26) && ((*(u8*)((char*)(arg0)  + 0x50) = 1U, (((u8) *(u8*)((char*)(arg0)  + 0x50) == 0) != 0)) || (temp_f27 < *(f32 *)((char *)(*(void **)((char *)arg0 + 0x54)) + 0x4)))) {
                    temp_r5_2 = *(void **)((char*)(arg0)  + 0x54);
                    *(f32*)((char*)(temp_r5_2)  + 0x20) = temp_f9_2;
                    *(f32*)((char*)(temp_r5_2)  + 0x24) = temp_f10_2;
                    *(f32*)((char*)(temp_r5_2)  + 0x28) = temp_f11;
                    *(f32*)((char*)(temp_r5_2)  + 0x2c) = farg11;
                    *(u32*)((char*)(*(void**)((char*)(arg0) + 0x54)) + 0x0) = arg1;
                    temp_r4 = *(void **)((char*)(arg0)  + 0x54);
                    *(f32*)((char*)(temp_r4)  + 0x10) = temp_f6_2;
                    *(f32*)((char*)(temp_r4)  + 0x14) = temp_f7_3;
                    *(f32*)((char*)(temp_r4)  + 0x18) = temp_f8_3;
                    *(f32*)((char*)(temp_r4)  + 0x1c) = farg11;
                    *(f32*)((char*)(*(void**)((char*)(arg0) + 0x54)) + 0x4) = temp_f27;
                }
            }
        }
    }
}
void fn_1_2AD804(void *arg0, s32 *arg1, void *arg2, f32 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 _spbuf32[54];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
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
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f6_5;
    f32 temp_f6_6;
    f32 temp_f6_7;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f29;
    f32 var_f30;
    f64 var_f3;
    s32 *var_r25;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r3;
    s32 temp_r3_10;
    s32 temp_r3_11;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r3_9;
    s32 temp_r4_4;
    s32 temp_r4_7;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r6_3;
    s32 temp_r6_5;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r9;
    s32 var_r28;
    s32 var_r29;
    u32 temp_r24;
    u32 var_r3;
    u8 temp_r4;
    u8 temp_r4_5;
    u8 temp_r4_6;
    u8 temp_r5_6;
    u8 var_r30;
    u8 var_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r6_2;
    void *temp_r6_4;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r8_4;
    void *var_r26;
    void *var_r26_2;

    var_r3 = (u32)arg0;
    temp_r24 = var_r3;
    var_r25 = arg1;
    var_r26 = arg2;
loop_1:
    temp_r4 = *(u8*)((char*)(var_r26)  + 0x0);
    var_r29 = 0x3E7;
    switch (temp_r4) {
    case 0x13:
        temp_r8 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3 = *(u32*)((char*)(var_r25)  + 0x4) + *(u32*)((char*)(var_r25)  + 0x8);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r3 = temp_r3 ^ 0x80000000;
        temp_f6 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        *( f32 *)((char*)_spbuf32 + 148) = var_r3;
        var_f1 = *(f32*)((char*)(arg3)  + 0x4) + *(f32*)((char*)(arg3)  + 0x8);
        *( s32 *)((char*)_spbuf32 + 144) = 0x43300000;
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 2) << temp_r8) + (f32)temp_r3) * temp_f6;
        var_f3 = *( f64* )&*( s32 *)((char*)_spbuf32 + 144);
        var_f0 = *(f32*)((char*)(arg3)  + 0x14) + *(f32*)((char*)(arg3)  + 0x18);
        var_f29 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x2) * 2) << temp_r8) + (f32)temp_r3) * temp_f6;
block_16:
        if ((var_f0 < var_f29) && (var_f1 < var_f29)) {
            var_r26 = (void *)((char *)var_r26_2 + var_r28);
            goto loop_1;
        }
        var_r26 = (void *)((char *)var_r26_2 + var_r30);
        if (!(var_f1 > var_f30) || !(var_f0 > var_f30)) {
            temp_f28 = var_f1 - var_f30;
            temp_f27 = var_f1 - var_f29;
            temp_f26 = var_f0 - var_f30;
            temp_f25 = var_f0 - var_f29;
            fn_80007024(&*( f32 *)((char*)_spbuf32 + 64), &fn_1_2493F0, 0, 0x10, 2);
            *( f32 *)((char*)_spbuf32 + 64) = *(f32*)((char*)(arg3)  + 0x0);
            *( f32 *)((char*)_spbuf32 + 68) = *(f32*)((char*)(arg3)  + 0x4);
            *( f32 *)((char*)_spbuf32 + 72) = *(f32*)((char*)(arg3)  + 0x8);
            *( f32 *)((char*)_spbuf32 + 76) = *(f32*)((char*)(arg3)  + 0xc);
            *( f32 *)((char*)_spbuf32 + 80) = *(f32*)((char*)(arg3)  + 0x10);
            *( f32 *)((char*)_spbuf32 + 84) = *(f32*)((char*)(arg3)  + 0x14);
            *( f32 *)((char*)_spbuf32 + 88) = *(f32*)((char*)(arg3)  + 0x18);
            *( f32 *)((char*)_spbuf32 + 92) = *(f32*)((char*)(arg3)  + 0x1c);
            if (temp_f28 < temp_f26) {
                if ((temp_f28 * temp_f26) < 0.0f) {
                    temp_f7 = temp_f28 / (temp_f28 - temp_f26);
                    temp_f3 = 1.0f - temp_f7;
                    temp_f8 = temp_f3 * *(f32*)((char*)(arg3)  + 0x4);
                    temp_f2 = temp_f3 * *(f32*)((char*)(arg3)  + 0x8);
                    temp_f0 = temp_f3 * *(f32*)((char*)(arg3)  + 0x0);
                    *( f32 *)((char*)_spbuf32 + 52) = temp_f8;
                    *( f32 *)((char*)_spbuf32 + 56) = temp_f2;
                    *( f32 *)((char*)_spbuf32 + 48) = temp_f0;
                    *( f32 *)((char*)_spbuf32 + 84) = temp_f8 + (temp_f7 * *(f32*)((char*)(arg3)  + 0x14));
                    *( f32 *)((char*)_spbuf32 + 80) = temp_f0 + (temp_f7 * *(f32*)((char*)(arg3)  + 0x10));
                    *( f32 *)((char*)_spbuf32 + 88) = temp_f2 + (temp_f7 * *(f32*)((char*)(arg3)  + 0x18));
                }
                fn_1_2AD804((void *)(u32)temp_r24, var_r25, (void *)((char *)var_r26 - var_r30 + var_r28), &*(f32 *)((char *)_spbuf32 + 64), 0.0f, 0.0f, 0.0f, 0.0f);
                var_r3 = (u32) &lbl_1_rodata_1C284;
                if ((temp_f27 * temp_f25) < *(f32 *)&lbl_1_rodata_1C284) {
                    var_r3 = (u32) &lbl_1_rodata_1C280;
                    temp_f7_2 = temp_f27 / (temp_f27 - temp_f25);
                    temp_f9 = *(f32 *)&lbl_1_rodata_1C280 - temp_f7_2;
                    temp_f1 = temp_f9 * *(f32*)((char*)(arg3)  + 0x0);
                    temp_f8_2 = temp_f9 * *(f32*)((char*)(arg3)  + 0x4);
                    temp_f3_2 = temp_f9 * *(f32*)((char*)(arg3)  + 0x8);
                    *( f32 *)((char*)_spbuf32 + 32) = temp_f1;
                    *( f32 *)((char*)_spbuf32 + 36) = temp_f8_2;
                    *(f32*)((char*)(arg3)  + 0x0) = temp_f1 + (temp_f7_2 * *(f32 *)((char *)arg3 + 0x10));
                    *(f32*)((char*)(arg3)  + 0x4) = (f32) (temp_f8_2 + (temp_f7_2 * *(f32 *)((char *)arg3 + 0x14)));
                    *(f32*)((char*)(arg3)  + 0x8) = (f32) (temp_f3_2 + (temp_f7_2 * *(f32 *)((char *)arg3 + 0x18)));
                    *( f32 *)((char*)_spbuf32 + 40) = temp_f3_2;
                    *(f32*)((char*)(arg3)  + 0xc) = 0.0f;
                }
                if ((u8) *(u8*)((char*)(temp_r24)  + 0x50) != 0) {
                    temp_r4_2 = *(void **)((char*)(temp_r24)  + 0x10);
                    var_r3 = *(u32*)((char*)(temp_r24)  + 0x54);
                    *(f32*)((char*)(arg3)  + 0x10) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x10) - *(f32 *)((char *)temp_r4_2 + 0x10));
                    *(f32*)((char*)(arg3)  + 0x14) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x14) - *(f32 *)((char *)temp_r4_2 + 0x14));
                    *(f32*)((char*)(arg3)  + 0x18) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x18) - *(f32 *)((char *)temp_r4_2 + 0x18));
                    *(f32*)((char*)(arg3)  + 0x1c) = 0.0f;
                    if (var_r29 < 3) {
                        var_r3 = var_r29 * 4;
                        if (*(f32 *)((char *)arg3 + var_r3 + 0x10) < var_f29) {
                            return;
                        }
                    }
                }
                goto loop_1;
            }
            if ((temp_f27 * temp_f25) < 0.0f) {
                temp_f7_3 = temp_f27 / (temp_f27 - temp_f25);
                temp_f3_3 = 1.0f - temp_f7_3;
                temp_f8_3 = temp_f3_3 * *(f32*)((char*)(arg3)  + 0x4);
                temp_f2_2 = temp_f3_3 * *(f32*)((char*)(arg3)  + 0x8);
                temp_f0_2 = temp_f3_3 * *(f32*)((char*)(arg3)  + 0x0);
                *( f32 *)((char*)_spbuf32 + 20) = temp_f8_3;
                *( f32 *)((char*)_spbuf32 + 24) = temp_f2_2;
                *( f32 *)((char*)_spbuf32 + 16) = temp_f0_2;
                *( f32 *)((char*)_spbuf32 + 84) = temp_f8_3 + (temp_f7_3 * *(f32*)((char*)(arg3)  + 0x14));
                *( f32 *)((char*)_spbuf32 + 80) = temp_f0_2 + (temp_f7_3 * *(f32*)((char*)(arg3)  + 0x10));
                *( f32 *)((char*)_spbuf32 + 88) = temp_f2_2 + (temp_f7_3 * *(f32*)((char*)(arg3)  + 0x18));
            }
            fn_1_2AD804((void *)(u32)temp_r24, var_r25, var_r26, &*(f32 *)((char *)_spbuf32 + 64), 0.0f, 0.0f, 0.0f, 0.0f);
            var_r3 = (u32) &lbl_1_rodata_1C284;
            if ((temp_f28 * temp_f26) < *(f32 *)&lbl_1_rodata_1C284) {
                var_r3 = (u32) &lbl_1_rodata_1C280;
                temp_f7_4 = temp_f28 / (temp_f28 - temp_f26);
                temp_f9_2 = *(f32 *)&lbl_1_rodata_1C280 - temp_f7_4;
                temp_f1_2 = temp_f9_2 * *(f32*)((char*)(arg3)  + 0x0);
                temp_f8_4 = temp_f9_2 * *(f32*)((char*)(arg3)  + 0x4);
                temp_f3_4 = temp_f9_2 * *(f32*)((char*)(arg3)  + 0x8);
                *( f32 *)((char*)_spbuf32 + 0) = temp_f1_2;
                *( f32 *)((char*)_spbuf32 + 4) = temp_f8_4;
                *(f32*)((char*)(arg3)  + 0x0) = temp_f1_2 + (temp_f7_4 * *(f32 *)((char *)arg3 + 0x10));
                *(f32*)((char*)(arg3)  + 0x4) = (f32) (temp_f8_4 + (temp_f7_4 * *(f32 *)((char *)arg3 + 0x14)));
                *(f32*)((char*)(arg3)  + 0x8) = (f32) (temp_f3_4 + (temp_f7_4 * *(f32 *)((char *)arg3 + 0x18)));
                *( f32 *)((char*)_spbuf32 + 8) = temp_f3_4;
                *(f32*)((char*)(arg3)  + 0xc) = 0.0f;
            }
            if (((u8) *(u8*)((char*)(temp_r24)  + 0x50) == 0) || (temp_r4_3 = *(void **)((char*)(temp_r24)  + 0x10), var_r3 = *(u32*)((char*)(temp_r24)  + 0x54), *(f32*)((char*)(arg3)  + 0x10) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x10) - *(f32 *)((char *)temp_r4_3 + 0x10)), *(f32*)((char*)(arg3)  + 0x14) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x14) - *(f32 *)((char *)temp_r4_3 + 0x14)), *(f32*)((char*)(arg3)  + 0x18) = (f32) (*(f32 *)((char *)(u32)var_r3 + 0x18) - *(f32*)((char*)(temp_r4_3)  + 0x18)), *(f32*)((char*)(arg3)  + 0x1c) = 0.0f, ((var_r29 < 3) == 0)) || (var_r3 = var_r29 * 4, ((*(f32 *)((char *)arg3 + var_r3 + 0x10) > var_f30) == 0))) {
                var_r26 = (void *)((char *)var_r26 - var_r30 + var_r28);
                goto loop_1;
            }
            return;
        }
        goto loop_1;
    case 0x14:
        temp_r10 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3_2 = *(u32*)((char*)(var_r25)  + 0x4) - *(u32*)((char*)(var_r25)  + 0x8);
        var_r3 = temp_r3_2 ^ 0x80000000;
        var_r28 = 0;
        var_f1 = *(f32*)((char*)(arg3)  + 0x4) - *(f32*)((char*)(arg3)  + 0x8);
        temp_f6_2 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f0 = *(f32*)((char*)(arg3)  + 0x14) - *(f32*)((char*)(arg3)  + 0x18);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r26_2 = (void *)((char*)var_r26 + 4);
        var_f3 = (f64)(f32)(((s32)*(u8 *)((char *)var_r26 + 0x2) * 2 - 0xFF) << temp_r10);
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 2 - 0xFF) << temp_r10) + (f32)temp_r3_2) * temp_f6_2;
        var_f29 = ((f32) var_f3 + (f32) temp_r3_2) * temp_f6_2;
        goto block_16;
    case 0x15:
        temp_r8_2 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3_3 = *(u32*)((char*)(var_r25)  + 0x0) + *(u32*)((char*)(var_r25)  + 0x8);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r3 = temp_r3_3 ^ 0x80000000;
        temp_f6_3 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        *( f32 *)((char*)_spbuf32 + 124) = var_r3;
        var_f1 = *(f32*)((char*)(arg3)  + 0x0) + *(f32*)((char*)(arg3)  + 0x8);
        *( s32 *)((char*)_spbuf32 + 120) = 0x43300000;
        var_f30 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x1) * 2) << temp_r8_2)) + (f32) temp_r3_3) * temp_f6_3;
        var_f3 = *( f64* )&*( s32 *)((char*)_spbuf32 + 120);
        var_f0 = *(f32*)((char*)(arg3)  + 0x10) + *(f32*)((char*)(arg3)  + 0x18);
        var_f29 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x2) * 2) << temp_r8_2)) + (f32) temp_r3_3) * temp_f6_3;
        goto block_16;
    case 0x16:
        temp_r10_2 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3_4 = *(u32*)((char*)(var_r25)  + 0x0) - *(u32*)((char*)(var_r25)  + 0x8);
        var_r3 = temp_r3_4 ^ 0x80000000;
        var_r28 = 0;
        var_f1 = *(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg3)  + 0x8);
        temp_f6_4 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f0 = *(f32*)((char*)(arg3)  + 0x10) - *(f32*)((char*)(arg3)  + 0x18);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r26_2 = (void *)((char*)var_r26 + 4);
        var_f3 = (f64)(f32)(((s32)*(u8 *)((char *)var_r26 + 0x2) * 2 - 0xFF) << temp_r10_2);
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 2 - 0xFF) << temp_r10_2) + (f32)temp_r3_4) * temp_f6_4;
        var_f29 = ((f32) var_f3 + (f32) temp_r3_4) * temp_f6_4;
        goto block_16;
    case 0x17:
        temp_r8_3 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3_5 = *(u32*)((char*)(var_r25)  + 0x0) + *(u32*)((char*)(var_r25)  + 0x4);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r3 = temp_r3_5 ^ 0x80000000;
        temp_f6_5 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        *( f32 *)((char*)_spbuf32 + 124) = var_r3;
        var_f1 = *(f32*)((char*)(arg3)  + 0x0) + *(f32*)((char*)(arg3)  + 0x4);
        *( s32 *)((char*)_spbuf32 + 120) = 0x43300000;
        var_f30 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x1) * 2) << temp_r8_3)) + (f32) temp_r3_5) * temp_f6_5;
        var_f3 = *( f64* )&*( s32 *)((char*)_spbuf32 + 120);
        var_f0 = *(f32*)((char*)(arg3)  + 0x10) + *(f32*)((char*)(arg3)  + 0x14);
        var_f29 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x2) * 2) << temp_r8_3)) + (f32) temp_r3_5) * temp_f6_5;
        goto block_16;
    case 0x18:
        temp_r10_3 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        temp_r3_6 = *(u32*)((char*)(var_r25)  + 0x0) - *(u32*)((char*)(var_r25)  + 0x4);
        var_r3 = temp_r3_6 ^ 0x80000000;
        var_r28 = 0;
        var_f1 = *(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg3)  + 0x4);
        temp_f6_6 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f0 = *(f32*)((char*)(arg3)  + 0x10) - *(f32*)((char*)(arg3)  + 0x14);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r26_2 = (void *)((char*)var_r26 + 4);
        var_f3 = (f64)(f32)(((s32)*(u8 *)((char *)var_r26 + 0x2) * 2 - 0xFF) << temp_r10_3);
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 2 - 0xFF) << temp_r10_3) + (f32)temp_r3_6) * temp_f6_6;
        var_f29 = ((f32) var_f3 + (f32) temp_r3_6) * temp_f6_6;
        goto block_16;
    case 0x19:
        temp_r9 = 0x10 - *(s32 *)((char *)var_r25 + 0xC);
        var_r28 = 0;
        temp_r3_7 = *(u32*)((char*)(var_r25)  + 0x0) + (*(u32*)((char*)(var_r25)  + 0x4) + *(u32*)((char*)(var_r25)  + 0x8));
        var_r3 = temp_r3_7 ^ 0x80000000;
        var_f1 = *(f32*)((char*)(arg3)  + 0x8) + (*(f32*)((char*)(arg3)  + 0x0) + *(f32*)((char*)(arg3)  + 0x4));
        temp_f6_7 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        *( f32 *)((char*)_spbuf32 + 124) = var_r3;
        var_f0 = *(f32*)((char*)(arg3)  + 0x18) + (*(f32*)((char*)(arg3)  + 0x10) + *(f32*)((char*)(arg3)  + 0x14));
        var_r26_2 = (void *)((char*)var_r26 + 4);
        *( s32 *)((char*)_spbuf32 + 120) = 0x43300000;
        var_f30 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x1) * 3) << temp_r9)) + (f32) temp_r3_7) * temp_f6_7;
        var_f3 = *( f64* )&*( s32 *)((char*)_spbuf32 + 120);
        var_f29 = ((f32) ((((s32)*(u8 *)((char *)var_r26 + 0x2) * 3) << temp_r9)) + (f32) temp_r3_7) * temp_f6_7;
        goto block_16;
    case 0x1A:
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        temp_r10_4 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r3_8 = (*(u32*)((char*)(var_r25)  + 0x0) + *(u32*)((char*)(var_r25)  + 0x4)) - *(u32*)((char*)(var_r25)  + 0x8);
        var_r3 = temp_r3_8 ^ 0x80000000;
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        temp_f5 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f1 = (*(f32*)((char*)(arg3)  + 0x0) + *(f32*)((char*)(arg3)  + 0x4)) - *(f32*)((char*)(arg3)  + 0x8);
        var_f0 = (*(f32*)((char*)(arg3)  + 0x10) + *(f32*)((char*)(arg3)  + 0x14)) - *(f32*)((char*)(arg3)  + 0x18);
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 3 - 0xFF) << temp_r10_4) + (f32)temp_r3_8) * temp_f5;
        var_f3 = (f64)(f32)((((s32)*(u8 *)((char *)var_r26 + 0x2) * 3 - 0xFF) << temp_r10_4));
        var_f29 = ((f32) var_f3 + (f32) temp_r3_8) * temp_f5;
        goto block_16;
    case 0x1B:
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        temp_r10_5 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r3_9 = *(u32*)((char*)(var_r25)  + 0x8) + (*(u32*)((char*)(var_r25)  + 0x0) - *(u32*)((char*)(var_r25)  + 0x4));
        var_r3 = temp_r3_9 ^ 0x80000000;
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        temp_f5_2 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f1 = *(f32*)((char*)(arg3)  + 0x8) + (*(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg3)  + 0x4));
        var_f0 = *(f32*)((char*)(arg3)  + 0x18) + (*(f32*)((char*)(arg3)  + 0x10) - *(f32*)((char*)(arg3)  + 0x14));
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 3 - 0xFF) << temp_r10_5) + (f32)temp_r3_9) * temp_f5_2;
        var_f3 = (f64)(f32)((((s32)*(u8 *)((char *)var_r26 + 0x2) * 3 - 0xFF) << temp_r10_5));
        var_f29 = ((f32) var_f3 + (f32) temp_r3_9) * temp_f5_2;
        goto block_16;
    case 0x1C:
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        temp_r10_6 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r3_10 = (*(u32*)((char*)(var_r25)  + 0x0) - *(u32*)((char*)(var_r25)  + 0x4)) - *(u32*)((char*)(var_r25)  + 0x8);
        var_r3 = temp_r3_10 ^ 0x80000000;
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        temp_f5_3 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f1 = (*(f32*)((char*)(arg3)  + 0x0) - *(f32*)((char*)(arg3)  + 0x4)) - *(f32*)((char*)(arg3)  + 0x8);
        var_f0 = (*(f32*)((char*)(arg3)  + 0x10) - *(f32*)((char*)(arg3)  + 0x14)) - *(f32*)((char*)(arg3)  + 0x18);
        var_f30 = ((f32)(((s32)*(u8 *)((char *)var_r26 + 0x1) * 3 - 0x1FE) << temp_r10_6) + (f32)temp_r3_10) * temp_f5_3;
        var_f3 = (f64)(f32)((((s32)*(u8 *)((char *)var_r26 + 0x2) * 3 - 0x1FE) << temp_r10_6));
        var_f29 = ((f32) var_f3 + (f32) temp_r3_10) * temp_f5_3;
        goto block_16;
    case 0x10:
    case 0x11:
    case 0x12:
        var_r29 = temp_r4 - 0x10;
        temp_r7 = var_r29 * 4;
        temp_r6 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r5 = *((s32 *)((char*)var_r25 + temp_r7));
        var_r3 = 0x43300000;
        var_r30 = *(u8*)((char*)(var_r26)  + 0x3);
        temp_r6_2 = (f32 *)((char*)arg3 + temp_r7);
        var_f3 = (f64) *(f64*)((char*)(temp_r24)  + 0x14);
        var_r28 = 0;
        var_r26_2 = (void *)((char*)var_r26 + 4);
        var_f30 = (f32) var_f3 * (f32) (((s32)*(u8 *)((char *)var_r26 + 0x1) << temp_r6) + temp_r5);
        var_f1 = *(f32*)((char*)(temp_r6_2)  + 0x0);
        var_f0 = *(f32*)((char*)(temp_r6_2)  + 0x10);
        var_f29 = (f32) var_f3 * (f32) (((s32)*(u8 *)((char *)var_r26 + 0x2) << temp_r6) + temp_r5);
        goto block_16;
    case 0x20:
    case 0x21:
    case 0x22:
        var_r29 = temp_r4 - 0x20;
        temp_r6_3 = var_r29 * 4;
        temp_r5_2 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        var_r3 = 0x43300000;
        temp_r6_4 = (f32 *)((char*)arg3 + temp_r6_3);
        var_r28 = 0;
        var_f3 = 4503601774854144.0;
        temp_f29 = (f32) ((*(u8 *)((char *)var_r26 + 0x1) << temp_r5_2) + *((s32 *)((char*)var_r25 + temp_r6_3)));
        var_r30 = *(u8*)((char*)(var_r26)  + 0x2);
        var_r26_2 = (void *)((char*)var_r26 + 3);
        temp_f4 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f1 = *(f32*)((char*)(temp_r6_4)  + 0x0);
        var_f0 = *(f32*)((char*)(temp_r6_4)  + 0x10);
        var_f29 = temp_f29 * temp_f4;
        var_f30 = (temp_f29 + (f32) (1 << temp_r5_2)) * temp_f4;
        goto block_16;
    case 0x23:
    case 0x24:
    case 0x25:
        var_r29 = temp_r4 - 0x23;
        temp_r6_5 = var_r29 * 4;
        temp_r5_3 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r8_4 = (f32 *)((char*)arg3 + temp_r6_5);
        temp_r4_4 = *((s32 *)((char*)var_r25 + temp_r6_5));
        temp_f4_2 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_f3 = 4503601774854144.0;
        var_r3 = *(u32*)((char*)(var_r26)  + 0x5) << 8;
        var_f30 = temp_f4_2 * (f32) ((*(u8 *)((char *)var_r26 + 0x1) << temp_r5_3) + temp_r4_4);
        var_f1 = *(f32*)((char*)(temp_r8_4)  + 0x0);
        var_f29 = temp_f4_2 * (f32) ((*(u8 *)((char *)var_r26 + 0x2) << temp_r5_3) + temp_r4_4);
        var_f0 = *(f32*)((char*)(temp_r8_4)  + 0x10);
        var_r28 = (*(u32*)((char*)(var_r26)  + 0x3) << 8) + *(u32*)((char*)(var_r26)  + 0x4);
        var_r30 = var_r3 + *(u8*)((char*)(var_r26)  + 0x6);
        var_r26_2 = (void *)((char*)var_r26 + 7);
        goto block_16;
    case 0x26:
    case 0x27:
    case 0x28:
        temp_r3_11 = temp_r4 - 0x26;
        temp_r8_5 = temp_r3_11 * 4;
        temp_r5_4 = 0x10 - *(u32*)((char*)(var_r25)  + 0xc);
        temp_r7_2 = var_r25[temp_r3_11];
        temp_r6_6 = (void *)((char *)(u32)temp_r24 + temp_r8_5);
        temp_f3_5 = *(f32*)((char*)(temp_r24)  + 0x14);
        temp_f1_3 = temp_f3_5 * (f32) ((*(u8 *)((char *)var_r26 + 0x1) << temp_r5_4) + temp_r7_2);
        temp_f4_3 = *(f32 *)((char *)arg3 + (*(u32 *)((char *)temp_r6_6 + 0x24) * 0x10) + temp_r8_5);
        var_r3 = (*(u32*)((char*)(temp_r6_6)  + 0x18) * 0x10) + temp_r8_5;
        temp_f2_3 = *((f32 *)((char*)arg3 + var_r3));
        temp_f0_3 = temp_f3_5 * (f32) ((*(u8 *)((char *)var_r26 + 0x2) << temp_r5_4) + temp_r7_2);
        if ((!(temp_f4_3 < temp_f1_3) || !(temp_f2_3 < temp_f1_3)) && (!(temp_f2_3 > temp_f0_3) || !(temp_f4_3 > temp_f0_3))) {
            var_r26 = (void *)((char*)(void *)((char*)var_r26 + 3));
            goto loop_1;
        }
        break;
    case 0x29:
    case 0x2A:
    case 0x2B:
        temp_r8_6 = (temp_r4 - 0x29) * 4;
        temp_r6_7 = (void *)((char *)(u32)temp_r24 + temp_r8_6);
        temp_f2_4 = *(f32*)((char*)(temp_r24)  + 0x14);
        var_r3 = (*(u32*)((char*)(temp_r6_7)  + 0x24) * 0x10) + temp_r8_6;
        temp_f3_6 = temp_f2_4 * (f32) ((*(u8 *)((char *)var_r26 + 0x1) << 0x10) + ((*(u8 *)((char *)var_r26 + 0x2) << 8) + *(u8 *)((char *)var_r26 + 0x3)));
        temp_f4_4 = *((f32 *)((char*)arg3 + var_r3));
        temp_f1_4 = *(f32 *)((char *)arg3 + (*(u32 *)((char *)temp_r6_7 + 0x18) * 0x10) + temp_r8_6);
        temp_f0_4 = temp_f2_4 * (f32) ((*(u8 *)((char *)var_r26 + 0x4) << 0x10) + ((*(u8 *)((char *)var_r26 + 0x5) << 8) + *(u8 *)((char *)var_r26 + 0x6)));
        if ((!(temp_f4_4 < temp_f3_6) || !(temp_f1_4 < temp_f3_6)) && (!(temp_f1_4 > temp_f0_4) || !(temp_f4_4 > temp_f0_4))) {
            var_r26 = (void *)((char*)(void *)((char*)var_r26 + 7));
            goto loop_1;
        }
        break;
    case 0x5:
        var_r26 = (void *)((char *)var_r26 + 2 + *(u8 *)((char *)var_r26 + 0x1));
        goto loop_1;
    case 0x6:
        var_r3 = (u32) *(u8*)((char*)(var_r26)  + 0x2);
        var_r26 = (void *)((char *)var_r26 + 3 + var_r3 + ((*(u8 *)((char *)var_r26 + 0x1)) << 8));
        goto loop_1;
    case 0x7:
        var_r3 = *(u8*)((char*)(var_r26)  + 0x1) << 0x10;
        var_r26 = (void *)((char *)var_r26 + 4 + var_r3 + ((*(u8 *)((char *)var_r26 + 0x2)) << 8) + *(u8 *)((char *)var_r26 + 0x3));
        goto loop_1;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
        temp_r5_5 = *(s32 *)((char *)var_r25 + 0xC);
        *( s32 *)((char*)_spbuf32 + 96) = *(u32*)((char*)(var_r25)  + 0x0) + (*(u32*)((char*)(var_r26)  + 0x1) << (0x10 - temp_r5_5));
        *(s32 *)((char *)_spbuf32 + 100) = *(s32 *)((char *)var_r25 + 0x4) + (*(u8 *)((char *)var_r26 + 0x2) << (0x10 - temp_r5_5));
        temp_r4_5 = *(u8*)((char*)(var_r26)  + 0x3);
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 4));
        var_r3 = *(u32*)((char*)(var_r25)  + 0x8) + (temp_r4_5 << (0x10 - temp_r5_5));
        *(s32 *)((char *)_spbuf32 + 108) = temp_r5_5 + temp_r4;
        *( f32 *)((char*)_spbuf32 + 104) = var_r3;
        *( f32 *)((char*)_spbuf32 + 116) = *(f32*)((char*)(var_r25)  + 0x14);
        temp_r0 = *(u32*)((char*)(var_r25)  + 0x10);
        var_r25 = &*( s32 *)((char*)_spbuf32 + 96);
        *( s32 *)((char*)_spbuf32 + 112) = temp_r0;
        goto loop_1;
    case 0x50:
        var_r4 = *(u8*)((char*)(var_r26)  + 0x1);
block_56:
        fn_1_2AD434((s32 *)(u32)temp_r24, var_r4 + *(s32 *)((char *)var_r25 + 0x10), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        return;
    case 0x51:
        var_r4 = *(u8*)((char*)(var_r26)  + 0x2) + (*(u8*)((char*)(var_r26)  + 0x1) << 8);
        goto block_56;
    case 0x52:
        var_r4 = (*(u8*)((char*)(var_r26)  + 0x2) << 8) + *(u8*)((char*)(var_r26)  + 0x3) + (*(u8*)((char*)(var_r26)  + 0x1) << 0x10);
        goto block_56;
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
        var_r4 = temp_r4 - 0x30;
        goto block_56;
    case 0x9:
        var_r3 = (u32) &*( s32 *)((char*)_spbuf32 + 96);
        temp_r4_6 = *(u8*)((char*)(var_r26)  + 0x1);
        if ((u32)var_r25 != var_r3) {
            *( s32 *)((char*)_spbuf32 + 96) = *(u32*)((char*)(var_r25)  + 0x0);
            *( void* *)((char*)_spbuf32 + 100) = *(void**)((char*)(var_r25)  + 0x4);
            *( f32 *)((char*)_spbuf32 + 104) = *(f32*)((char*)(var_r25)  + 0x8);
            *( void* *)((char*)_spbuf32 + 108) = *(void**)((char*)(var_r25)  + 0xc);
            *( s32 *)((char*)_spbuf32 + 112) = *(u32*)((char*)(var_r25)  + 0x10);
            temp_r0_2 = *(u32*)((char*)(var_r25)  + 0x14);
            var_r25 = (s32 *) var_r3;
            *( f32 *)((char*)_spbuf32 + 116) = temp_r0_2;
        }
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 2));
        *( s32 *)((char*)_spbuf32 + 112) += temp_r4_6;
        goto loop_1;
    case 0xA:
        var_r3 = (u32) &*( s32 *)((char*)_spbuf32 + 96);
        temp_r4_7 = (*(u32*)((char*)(var_r26)  + 0x1) << 8) + *(u32*)((char*)(var_r26)  + 0x2);
        if ((u32)var_r25 != var_r3) {
            *( s32 *)((char*)_spbuf32 + 96) = *(u32*)((char*)(var_r25)  + 0x0);
            *( void* *)((char*)_spbuf32 + 100) = *(void**)((char*)(var_r25)  + 0x4);
            *( f32 *)((char*)_spbuf32 + 104) = *(f32*)((char*)(var_r25)  + 0x8);
            *( void* *)((char*)_spbuf32 + 108) = *(void**)((char*)(var_r25)  + 0xc);
            *( s32 *)((char*)_spbuf32 + 112) = *(u32*)((char*)(var_r25)  + 0x10);
            temp_r0_3 = *(u32*)((char*)(var_r25)  + 0x14);
            var_r25 = (s32 *) var_r3;
            *( f32 *)((char*)_spbuf32 + 116) = temp_r0_3;
        }
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 3));
        *( s32 *)((char*)_spbuf32 + 112) += temp_r4_7;
        goto loop_1;
    case 0xB:
        var_r3 = (u32) &*( s32 *)((char*)_spbuf32 + 96);
        if ((u32)var_r25 != var_r3) {
            *( s32 *)((char*)_spbuf32 + 96) = *(u32*)((char*)(var_r25)  + 0x0);
            *( void* *)((char*)_spbuf32 + 100) = *(void**)((char*)(var_r25)  + 0x4);
            *( f32 *)((char*)_spbuf32 + 104) = *(f32*)((char*)(var_r25)  + 0x8);
            *( void* *)((char*)_spbuf32 + 108) = *(void**)((char*)(var_r25)  + 0xc);
            *( s32 *)((char*)_spbuf32 + 112) = *(u32*)((char*)(var_r25)  + 0x10);
            temp_r0_4 = *(u32*)((char*)(var_r25)  + 0x14);
            var_r25 = (s32 *) var_r3;
            *( f32 *)((char*)_spbuf32 + 116) = temp_r0_4;
        }
        *( s32 *)((char*)_spbuf32 + 112) = (*(u8*)((char*)(var_r26)  + 0x1) << 0x18) + ((*(u8*)((char*)(var_r26)  + 0x2) << 0x10) + (*(u8*)((char*)(var_r26)  + 0x3) << 8) + *(u8 *)((char *)var_r26 + 0x4));
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 5));
        goto loop_1;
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
        temp_r5_6 = *(u8*)((char*)(var_r26)  + 0x1);
        if (var_r25 != &*( s32 *)((char*)_spbuf32 + 96)) {
            *( s32 *)((char*)_spbuf32 + 96) = *(u32*)((char*)(var_r25)  + 0x0);
            *( void* *)((char*)_spbuf32 + 100) = *(void**)((char*)(var_r25)  + 0x4);
            *( f32 *)((char*)_spbuf32 + 104) = *(f32*)((char*)(var_r25)  + 0x8);
            *( void* *)((char*)_spbuf32 + 108) = *(void**)((char*)(var_r25)  + 0xc);
            *( s32 *)((char*)_spbuf32 + 112) = *(u32*)((char*)(var_r25)  + 0x10);
            temp_r0_5 = *(u32*)((char*)(var_r25)  + 0x14);
            var_r25 = &*( s32 *)((char*)_spbuf32 + 96);
            *( f32 *)((char*)_spbuf32 + 116) = temp_r0_5;
        }
        var_r3 = (u32) &*( s32 *)((char*)_spbuf32 + 96);
        var_r26 = (void *)((char*)(void *)((char*)var_r26 + 2));
        *(s32 *)((char *)(u32)var_r3 + ((temp_r4 - 0x60) * 4) + 0x14) = (s32)temp_r5_6;
        goto loop_1;
    default:
        fn_1_2380DC((void *)((char *)fn_1_23624C() + 8), "unknown command %i\n", temp_r4);
        fn_1_2381A0((s32)(u32)((char *)fn_1_23624C() + 8));
        *(u32 *)0 = 0;
        break;
    }
}

}
