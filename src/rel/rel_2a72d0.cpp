// REL unit .text 0x2A72D0..0x2A85A8 (carved from auto/tu_2a72d0):
// array dtor fn_1_2A72D0; gatherers fn_1_2A7358/fn_1_2A776C
// over lbl_1_bss_67068; fn_1_2A7A68 accumulate (fabsf axis
// pick); fn_1_2A7F74 matrix normalise; fn_1_2A80E0 bounds;
// composed fn_1_2A82BC (fn_80E0/fn_6E58/fn_7A68/fn_7F74) and
// dtor fn_1_2A846C (fn_80006EF0/fn_800071D4 array teardown).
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

extern s32 lbl_1_bss_67068;
extern f32 lbl_1_bss_6706C;
extern f32 lbl_1_bss_670D8;


extern "C" {
void * fn_1_2A72D0(void *arg0, s16 arg1);
void fn_1_2A7358(void *arg0);
void fn_1_2A776C(void *arg0);
void fn_1_2A7A68(f32 *arg0);
void fn_1_2A7F74(void*arg0, f32 *arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_2A80E0(f32 *arg0, void *arg1);
void fn_1_2A82BC(void *arg0, void *arg1, s32 arg2, f32 *arg3, f32 farg0);
void * fn_1_2A846C(void *arg0, s16 arg1);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
s32 fn_1_28AF00(f32 *, void *, u32);
void fn_1_2A6E58(void *arg0, void *arg1, void *arg2);
void fn_1_2A72A4(void* p);
s32 fn_1_2A72B0();
void fn_80006E00(void* p);
void fn_80006EF0(void* base, void* ctor, void* dtor, s32 zero);
void* fn_800071D4(void* base, void* ctor, void* dtor, s32 size, s32 count);

void * fn_1_2A72D0(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        fn_1_236D24(*(void**)((char*)(arg0)  + 0x14));
        *(u32*)((char*)(arg0)  + 0x0) = 0;
        if ((s32) *(u32*)((char*)(arg0)  + 0x0) != 0) {
            *(void **)((char *)arg0 + 0x14) = fn_1_236CD0(0, 0xD);
        } else {
            *(u32*)((char*)(arg0)  + 0x14) = 0;
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0x20, 0xD);
        }
    }
    return arg0;
}
void fn_1_2A7358(void *arg0) {
    f64 sp18;
    f64 sp10;
    f64 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f14;
    f32 temp_f15;
    f32 temp_f16;
    f32 temp_f17;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r12;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r31;
    s32 var_r8;

    var_r31 = 0;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) = 0.0f;
    var_r8 = 0;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x18) = 0.0f;
loop_2:
    temp_r11 = *(u32 *)((char *)arg0 + 0x0);
    if (var_r31 < temp_r11) {
        temp_r5 = var_r31 + 1;
        temp_r12 = *(u32*)((char*)(arg0)  + 0x14);
        temp_r0 = temp_r5 / temp_r11;
        temp_r6 = *(s32 *)((char *)(u32)temp_r12 + var_r8);
        var_r8 += 4;
        var_r31 += 1;
        temp_r7 = *(u32*)((char*)(*(void**)((char*)(arg0) + 0x18)) + 0x8);
        sp18 = (f64) *(f32*)((char*)&(lbl_1_bss_67068)  + 0x38);
        temp_r11_2 = (*(u32*)((char*)&(lbl_1_bss_67068)  + 0xc) * 4) + temp_r7;
        temp_r7_2 = (*(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4) + temp_r7;
        temp_r5_2 = temp_r6 * 0xC;
        temp_r0_2 = *(s32 *)((char *)(u32)temp_r12 + ((temp_r5 - (temp_r0 * temp_r11)) * 4)) * 0xC;
        temp_f24 = *(f32 *)((char *)(u32)temp_r11_2 + temp_r5_2);
        temp_f21 = *(f32 *)((char *)(u32)temp_r7_2 + temp_r5_2);
        temp_f0 = temp_f24 * temp_f24;
        temp_f23 = *(f32 *)((char *)(u32)temp_r11_2 + temp_r0_2);
        temp_f20 = *(f32 *)((char *)(u32)temp_r7_2 + temp_r0_2);
        temp_f18 = temp_f21 * temp_f21;
        temp_f6 = temp_f20 * temp_f20;
        temp_f16 = temp_f23 * temp_f23;
        temp_f4 = 2.0f * temp_f23 * temp_f24;
        sp10 = (f64) (2.0f * temp_f6);
        temp_f9 = (3.0f * temp_f0) + (temp_f16 + temp_f4);
        temp_f3 = temp_f0 * temp_f24;
        sp8 = (f64) (3.0f * temp_f6 * temp_f21);
        temp_f15 = temp_f6 * temp_f20;
        temp_f17 = temp_f18 * temp_f21;
        temp_f14 = temp_f23 + temp_f24;
        temp_f4_2 = temp_f0 + ((3.0f * temp_f16) + temp_f4);
        temp_f19 = temp_f20 - temp_f21;
        temp_f0_2 = (temp_f23 * temp_f14) + temp_f0;
        temp_f1 = (temp_f23 * temp_f0_2) + temp_f3;
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x18) = (f32) ((temp_f19 * temp_f14) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x18));
        temp_f2 = (temp_f20 * (temp_f20 + temp_f21)) + temp_f18;
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) = (f32) ((temp_f19 * temp_f0_2) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) = (f32) ((temp_f19 * temp_f1) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x24));
        temp_f22 = temp_f23 - temp_f24;
        temp_f3_2 = (temp_f20 * temp_f2) + temp_f17;
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) = (f32) ((temp_f19 * ((temp_f20 * temp_f4_2) + (temp_f21 * temp_f9))) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x28));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) = (f32) ((temp_f22 * temp_f2) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x20));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) = (f32) ((temp_f22 * temp_f3_2) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) = (f32) ((temp_f22 * ((temp_f20 * temp_f3_2) + (temp_f17 * temp_f21))) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) = (f32) ((temp_f19 * ((temp_f23 * temp_f1) + (temp_f3 * temp_f24))) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x30));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) = (f32) ((temp_f19 * ((temp_f20 * ((4.0f * (temp_f16 * temp_f23)) + (temp_f24 * temp_f4_2))) + (temp_f21 * ((4.0f * temp_f3) + (temp_f23 * temp_f9))))) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x34));
        *(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) = (f32) ((temp_f22 * ((temp_f23 * (temp_f17 + ((2.0f * temp_f20 * temp_f18) + ((4.0f * temp_f15) + (f32) sp8)))) + (temp_f24 * ((4.0f * temp_f17) + ((3.0f * temp_f20 * temp_f18) + (((f32) sp10 * temp_f21) + temp_f15)))))) + (f32) sp18);
        goto loop_2;
    }
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) / 6.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) / 12.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) / 20.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) / -6.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) / -12.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) / -60.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) / -20.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) / 24.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) / 60.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x18) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x18) * 0.5f);
}
void fn_1_2A776C(void *arg0) {
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f18;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f9;
    s32 temp_r0;
    s32 temp_r5;
    void *temp_r6;

    fn_1_2A7358(&lbl_1_bss_67068);
    temp_r6 = (void *)((char*)arg0 + 4);
    temp_f25 = 1.0f / *(f32 *)((char *)temp_r6 + (*(u32 *)((char *)&lbl_1_bss_67068 + 0x14) * 4));
    temp_r0 = *(f32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4;
    temp_f26 = *(f32*)((char*)(arg0)  + 0x10);
    temp_f3 = temp_f25 * temp_f25;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x44) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x20));
    temp_f9 = temp_f26 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x18);
    temp_r5 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0xc) * 4;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x40) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c));
    temp_f27 = -temp_f3;
    temp_f24 = temp_f3 * temp_f25;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x4c) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x24));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x50) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x48) = (f32) (temp_f27 * (temp_f9 + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) * *(f32 *)((char *)temp_r6 + temp_r5)) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) * *(f32 *)((char *)temp_r6 + temp_r0)))));
    temp_f22 = *(f32 *)((char *)temp_r6 + temp_r5);
    temp_f23 = *(f32 *)((char *)temp_r6 + temp_r0);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x58) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x30));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x5c) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x54) = (f32) (temp_f24 * ((temp_f26 * ((2.0f * ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) * temp_f22) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) * temp_f23))) + temp_f9)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) * (temp_f23 * temp_f23)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) * (temp_f22 * temp_f22)) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) * (2.0f * temp_f22 * temp_f23))))));
    temp_f11 = *(f32 *)((char *)temp_r6 + temp_r5);
    temp_f12 = *(f32 *)((char *)temp_r6 + temp_r0);
    temp_f18 = temp_f11 * temp_f11;
    temp_f31 = temp_f12 * temp_f12;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x60) = (f32) (-(temp_f24 * temp_f25) * ((temp_f26 * temp_f26 * ((3.0f * ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c) * temp_f11) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x20) * temp_f12))) + temp_f9)) + ((3.0f * temp_f26 * ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c) * temp_f31) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) * temp_f18) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) * (2.0f * temp_f11 * temp_f12))))) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) * (temp_f12 * temp_f31)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) * (3.0f * temp_f11 * temp_f31)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) * (temp_f11 * temp_f18)) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) * (temp_f12 * (3.0f * temp_f18)))))))));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x64) = (f32) (temp_f25 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x34));
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x68) = (f32) (temp_f27 * ((temp_f26 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x2c)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) * *(f32 *)((char *)temp_r6 + temp_r5)) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x3c) * *(f32 *)((char *)temp_r6 + temp_r0)))));
    temp_f3_2 = *(f32 *)((char *)temp_r6 + temp_r5);
    temp_f5 = *(f32 *)((char *)temp_r6 + temp_r0);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x6c) = (f32) (temp_f24 * ((temp_f26 * ((temp_f26 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x1c)) + (2.0f * ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x24) * temp_f3_2) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x28) * temp_f5))))) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x38) * (temp_f5 * temp_f5)) + ((*(f32*)((char*)&(lbl_1_bss_67068)  + 0x30) * (temp_f3_2 * temp_f3_2)) + (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x34) * (2.0f * temp_f3_2 * temp_f5))))));
}
void fn_1_2A7A68(f32 *arg0) {
    f64 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0_2;
    f32 temp_f19;
    f32 temp_f22;
    f32 var_f27;
    f32 var_f28;
    f64 temp_f0;
    f64 temp_f20;
    f64 temp_f23;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r22;
    s32 temp_r25;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 var_r27;
    s32 var_r29;
    void *temp_r10;
    void *temp_r11_2;
    void *temp_r24;
    void *temp_r25_2;
    void *temp_r26;
    void *temp_r30;
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r5;
    void *temp_r6_2;
    void *temp_r7_2;
    void *temp_r8;
    void *temp_r8_3;
    void *temp_r9_2;

    var_r29 = 0;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x8C))  + 0x8) = 0.0f;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x8C))  + 0x4) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x8c) = 0.0f;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x80))  + 0x8) = 0.0f;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x80))  + 0x4) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x80) = 0.0f;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x74))  + 0x8) = 0.0f;
    *(f32*)((char*)(((char *)&lbl_1_bss_67068 + 0x74))  + 0x4) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x74) = 0.0f;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70) = 0.0f;
loop_17:
    if (var_r29 < (s32) *(void**)((char*)(arg0)  + 0x4)) {
        temp_r30 = (void *)((char *)(*(void **)((char *)arg0 + 0xC)) + (var_r29 << 5));
        if ((u8) *(u8*)((char*)(temp_r30)  + 0x1c) == 0) {
            temp_f0 = fabsf(*(f32 *)((char *)temp_r30 + 0xC));
            temp_f23 = fabsf(*(f32 *)((char *)temp_r30 + 0x4));
            temp_f20 = fabsf(*(f32 *)((char *)temp_r30 + 0x8));
            sp10 = temp_f0;
            temp_f22 = (f32) temp_f23;
            temp_f19 = (f32) temp_f20;
            temp_f0_2 = (f32) temp_f0;
            spC = temp_f0_2;
            sp8 = temp_f0_2;
            if ((temp_f22 > temp_f19) && (temp_f22 > sp8)) {
                *(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) = 0;
            } else {
                if (temp_f19 > sp8) {
                    var_r27 = 1;
                } else {
                    var_r27 = 2;
                }
                *(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) = var_r27;
            }
            *(s32 *)((char *)&lbl_1_bss_67068 + 0xC) = (s32) ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) + 1) % 3);
            *(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) = (s32) ((*(s32 *)((char *)&lbl_1_bss_67068 + 0xC) + 1) % 3);
            fn_1_2A776C(temp_r30);
            if ((s32) *(s32 *)((char *)&lbl_1_bss_67068 + 0xC) == 0) {
                var_f28 = *(f32*)((char*)&(lbl_1_bss_67068)  + 0x40);
            } else {
                if ((s32) *(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) == 0) {
                    var_f27 = *(f32*)((char*)&(lbl_1_bss_67068)  + 0x44);
                } else {
                    var_f27 = *(f32*)((char*)&(lbl_1_bss_67068)  + 0x48);
                }
                var_f28 = var_f27;
            }
            temp_r8 = (char *)&lbl_1_bss_67068 + 0x74;
            temp_r4 = (char *)&lbl_1_bss_67068 + 0x74;
            temp_r5 = (char *)&lbl_1_bss_67068 + 0x74;
            temp_r9 = *(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4;
            *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70) = (f32) ((*(u32*)((char*)(temp_r30)  + 0x4) * var_f28) + *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70));
            temp_r7 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4;
            temp_r26 = (char *)&lbl_1_bss_67068 + 0x80;
            *(f32 *)((char *)temp_r8 + temp_r9) = (*(f32 *)((char *)temp_r30 + ((*(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x4c)) + *(f32 *)((char *)temp_r8 + temp_r9);
            temp_r6 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4;
            temp_r25 = *(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4;
            temp_r10 = (char *)&lbl_1_bss_67068 + 0x80;
            *(f32 *)((char *)temp_r4 + temp_r7) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x50)) + *(f32 *)((char *)temp_r4 + temp_r7);
            temp_r11 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4;
            temp_r8_2 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4;
            temp_r7_2 = (char *)&lbl_1_bss_67068 + 0x80;
            temp_r4_2 = (char *)&lbl_1_bss_67068 + 0x8C;
            temp_r3 = (char *)&lbl_1_bss_67068 + 0x8C;
            *(f32 *)((char *)temp_r5 + temp_r6) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x54)) + *(f32 *)((char *)temp_r5 + temp_r6);
            temp_r5_2 = *(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4;
            temp_r24 = (char *)&lbl_1_bss_67068 + 0x8C;
            *(f32 *)((char *)temp_r26 + temp_r25) = (*(f32 *)((char *)temp_r30 + ((*(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x58)) + *(f32 *)((char *)temp_r26 + temp_r25);
            temp_r22 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4;
            temp_r12 = *(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4;
            *(f32 *)((char *)temp_r10 + temp_r11) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x5c)) + *(f32 *)((char *)temp_r10 + temp_r11);
            *(f32 *)((char *)temp_r7_2 + temp_r8_2) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x60)) + *(f32 *)((char *)temp_r7_2 + temp_r8_2);
            *(f32 *)((char *)temp_r4_2 + temp_r5_2) = (*(f32 *)((char *)temp_r30 + ((*(s32 *)((char *)&lbl_1_bss_67068 + 0xC) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x64)) + *(f32 *)((char *)temp_r4_2 + temp_r5_2);
            *(f32 *)((char *)temp_r3 + temp_r22) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x10) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x68)) + *(f32 *)((char *)temp_r3 + temp_r22);
            *(f32 *)((char *)temp_r24 + temp_r12) = (*(f32 *)((char *)temp_r30 + ((*(u32*)((char*)&(lbl_1_bss_67068)  + 0x14) * 4) + 4)) * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x6c)) + *(f32 *)((char *)temp_r24 + temp_r12);
        }
        var_r29 += 1;
        goto loop_17;
    }
    temp_r9_2 = (char *)&lbl_1_bss_67068 + 0x80;
    temp_r8_3 = (char *)&lbl_1_bss_67068 + 0x80;
    temp_r25_2 = (char *)&lbl_1_bss_67068 + 0x74;
    temp_r11_2 = (char *)&lbl_1_bss_67068 + 0x74;
    temp_r6_2 = (char *)&lbl_1_bss_67068 + 0x8C;
    temp_r4_3 = (char *)&lbl_1_bss_67068 + 0x8C;
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x74) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x74) * 0.5f);
    *(f32*)((char*)(temp_r25_2)  + 0x4) = (f32) (*(u32*)((char*)(temp_r25_2)  + 0x4) * 0.5f);
    *(f32*)((char*)(temp_r11_2)  + 0x8) = (f32) (*(f32*)((char*)(temp_r11_2)  + 0x8) * 0.5f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x80) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x80) / 3.0f);
    *(f32*)((char*)(temp_r9_2)  + 0x4) = (f32) (*(u32*)((char*)(temp_r9_2)  + 0x4) / 3.0f);
    *(f32*)((char*)(temp_r8_3)  + 0x8) = (f32) (*(f32*)((char*)(temp_r8_3)  + 0x8) / 3.0f);
    *(f32*)((char*)&(lbl_1_bss_67068)  + 0x8c) = (f32) (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x8c) * 0.5f);
    *(f32*)((char*)(temp_r6_2)  + 0x4) = (f32) (*(u32*)((char*)(temp_r6_2)  + 0x4) * 0.5f);
    *(f32*)((char*)(temp_r4_3)  + 0x8) = (f32) (*(f32*)((char*)(temp_r4_3)  + 0x8) * 0.5f);
}
void fn_1_2A7F74(void*arg0, f32 *arg1, void *arg2, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    void *temp_r3;
    void *temp_r6;
    void *temp_r8;

    temp_f4 = -farg1;
    temp_r6 = (char *)&lbl_1_bss_67068 + 0x74;
    temp_r8 = (char *)&lbl_1_bss_67068 + 0x80;
    temp_r3 = (char *)&lbl_1_bss_67068 + 0x8C;
    *(f32*)((char*)(arg1)  + 0x0) = *(f32*)((char*)&(lbl_1_bss_67068)  + 0x74) / *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70);
    *(f32*)((char*)(arg1)  + 0x4) = (f32) (*(f32*)((char*)(temp_r6)  + 0x4) / *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70));
    *(f32*)((char*)(arg1)  + 0x8) = (f32) (*(f32*)((char*)(temp_r6)  + 0x8) / *(f32*)((char*)&(lbl_1_bss_67068)  + 0x70));
    *(f32 *)((char *)arg2 + 0x0) = (f32)(farg1 * (*(f32 *)((char *)temp_r8 + 0x4) + *(f32 *)((char *)temp_r8 + 0x8)));
    *(f32 *)((char *)arg2 + 0x14) = (f32)(farg1 * (*(f32 *)((char *)temp_r8 + 0x8) + *(f32 *)((char *)(char *)&lbl_1_bss_67068 + 0x80)));
    *(f32*)((char*)(arg2)  + 0x28) = (f32) (farg1 * (*(f32*)((char*)&(lbl_1_bss_67068)  + 0x80) + *(f32*)((char*)(temp_r8)  + 0x4)));
    temp_f0 = temp_f4 * *(f32*)((char*)&(lbl_1_bss_67068)  + 0x8c);
    *(f32*)((char*)(arg2)  + 0x4) = temp_f0;
    *(f32*)((char*)(arg2)  + 0x10) = temp_f0;
    temp_f0_2 = temp_f4 * *(f32*)((char*)(temp_r3)  + 0x4);
    *(f32*)((char*)(arg2)  + 0x18) = temp_f0_2;
    *(f32*)((char*)(arg2)  + 0x24) = temp_f0_2;
    temp_f0_3 = temp_f4 * *(f32*)((char*)(temp_r3)  + 0x8);
    *(f32*)((char*)(arg2)  + 0x20) = temp_f0_3;
    *(f32*)((char*)(arg2)  + 0x8) = temp_f0_3;
    temp_f0_4 = *(f32*)((char*)(arg1)  + 0x4);
    temp_f2 = *(f32*)((char*)(arg1)  + 0x8);
    *(f32*)((char*)(arg2)  + 0x0) = (f32) -((farg0 * ((temp_f0_4 * temp_f0_4) + (temp_f2 * temp_f2))) - *(f32*)((char*)(arg2)  + 0x0));
    temp_f0_5 = *(f32*)((char*)(arg1)  + 0x8);
    temp_f2_2 = *(f32*)((char*)(arg1)  + 0x0);
    *(f32*)((char*)(arg2)  + 0x14) = (f32) -((farg0 * ((temp_f0_5 * temp_f0_5) + (temp_f2_2 * temp_f2_2))) - *(f32*)((char*)(arg2)  + 0x14));
    temp_f0_6 = *(f32*)((char*)(arg1)  + 0x0);
    temp_f2_3 = *(f32*)((char*)(arg1)  + 0x4);
    *(f32*)((char*)(arg2)  + 0x28) = (f32) -((farg0 * ((temp_f0_6 * temp_f0_6) + (temp_f2_3 * temp_f2_3))) - *(f32*)((char*)(arg2)  + 0x28));
    temp_f0_7 = (farg0 * *(f32*)((char*)(arg1)  + 0x0) * *(f32*)((char*)(arg1)  + 0x4)) + *(f32*)((char*)(arg2)  + 0x4);
    *(f32*)((char*)(arg2)  + 0x4) = temp_f0_7;
    *(f32*)((char*)(arg2)  + 0x10) = temp_f0_7;
    temp_f0_8 = (farg0 * *(f32*)((char*)(arg1)  + 0x4) * *(f32*)((char*)(arg1)  + 0x8)) + *(f32*)((char*)(arg2)  + 0x18);
    *(f32*)((char*)(arg2)  + 0x18) = temp_f0_8;
    *(f32*)((char*)(arg2)  + 0x24) = temp_f0_8;
    temp_f0_9 = (farg0 * *(f32*)((char*)(arg1)  + 0x8) * *(f32*)((char*)(arg1)  + 0x0)) + *(f32*)((char*)(arg2)  + 0x20);
    *(f32*)((char*)(arg2)  + 0x20) = temp_f0_9;
    *(f32*)((char*)(arg2)  + 0x8) = temp_f0_9;
}
void fn_1_2A80E0(f32 *arg0, void *arg1) {
    f32 _spbuf32[21];
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    u32 temp_r31;
    u32 var_r30;

    var_f24 = lbl_1_bss_6706C;
    var_f31 = 0.0f;
    var_f23 = -var_f24;
    var_f30 = 0.0f;
    var_r30 = 0U;
    var_f29 = 0.0f;
    temp_r31 = *(u32*)((char*)(*(void**)((char*)(arg1) + 0x1e0)) + 0x14);
    var_f28 = var_f24;
    var_f27 = var_f24;
    var_f26 = var_f23;
    var_f25 = var_f23;
loop_14:
    if (var_r30 < temp_r31) {
        fn_1_28AF00(&*( f32 *)((char*)_spbuf32 + 16), arg1, var_r30);
        if (*( f32 *)((char*)_spbuf32 + 16) < var_f24) {
            var_f24 = *( f32 *)((char*)_spbuf32 + 16);
        }
        if (*(f32 *)((char *)_spbuf32 + 20) < var_f28) {
            var_f28 = *(f32 *)((char *)_spbuf32 + 20);
        }
        if (*(f32 *)((char *)_spbuf32 + 24) < var_f27) {
            var_f27 = *(f32 *)((char *)_spbuf32 + 24);
        }
        if (*( f32 *)((char*)_spbuf32 + 16) > var_f23) {
            var_f23 = *( f32 *)((char*)_spbuf32 + 16);
        }
        if (*(f32 *)((char *)_spbuf32 + 20) > var_f26) {
            var_f26 = *(f32 *)((char *)_spbuf32 + 20);
        }
        if (*(f32 *)((char *)_spbuf32 + 24) > var_f25) {
            var_f25 = *(f32 *)((char *)_spbuf32 + 24);
        }
        var_r30 += 1;
        goto loop_14;
    }
    if (temp_r31 != 0U) {
        temp_f3 = var_f23 + var_f24;
        temp_f2 = var_f26 + var_f28;
        temp_f1 = var_f25 + var_f27;
        var_f29 = 0.5f * temp_f3;
        *( f32 *)((char*)_spbuf32 + 0) = temp_f3;
        var_f30 = 0.5f * temp_f2;
        var_f31 = 0.5f * temp_f1;
        *( f32 *)((char*)_spbuf32 + 4) = temp_f2;
        *( f32 *)((char*)_spbuf32 + 8) = temp_f1;
    }
    *(f32*)((char*)(arg0)  + 0x0) = -var_f29;
    *(f32*)((char*)(arg0)  + 0x4) = (f32) -var_f30;
    *(f32*)((char*)(arg0)  + 0x8) = (f32) -var_f31;
}
void fn_1_2A82BC(void *arg0, void *arg1, s32 arg2, f32 *arg3, f32 farg0) {
    f32 _spbuf32[28];
    *( s32 *)((char*)_spbuf32 + 44) = 0;
    *( s32 *)((char*)_spbuf32 + 40) = 0;
    fn_1_2A80E0(&*( f32 *)((char*)_spbuf32 + 16), arg0);
    *( f32 *)((char*)_spbuf32 + 0) = *( f32 *)((char*)_spbuf32 + 16);
    *( f32 *)((char*)_spbuf32 + 4) = *(f32 *)((char *)_spbuf32 + 20);
    *( f32 *)((char*)_spbuf32 + 8) = *(f32 *)((char *)_spbuf32 + 24);
    *( f32 *)((char*)_spbuf32 + 12) = *(f32 *)((char *)_spbuf32 + 28);
    fn_1_2A6E58(arg0, &*( f32 *)((char*)_spbuf32 + 32), &*( f32 *)((char*)_spbuf32 + 0));
    fn_1_2A7A68(&*( f32 *)((char*)_spbuf32 + 32));
    *arg3 = lbl_1_bss_670D8;
    fn_1_2A7F74(&*( f32 *)((char*)_spbuf32 + 32), (f32 *)arg1, (void *)(u32)arg2, farg0, farg0 / *arg3);
    *(f32*)((char*)(arg1)  + 0x0) = (f32) (*(f32*)((char*)(arg1)  + 0x0) - *( f32 *)((char*)_spbuf32 + 16));
    *(f32 *)((char *)arg1 + 0x4) = (f32)(*(f32 *)((char *)arg1 + 0x4) - *(f32 *)((char *)_spbuf32 + 20));
    *(f32*)((char*)(arg1)  + 0x8) = (f32) (*(f32*)((char*)(arg1)  + 0x8) - *(f32 *)((char *)_spbuf32 + 24));
    fn_1_236D24(*(void **)((char *)_spbuf32 + 40));
    *( f32 *)((char*)_spbuf32 + 32) = 0.0f;
    *( s32 *)((char*)_spbuf32 + 40) = 0;
    fn_80006EF0(*(void **)((char *)_spbuf32 + 44), (void *)fn_1_2A72D0, (void *)fn_1_2A72B0, 0);
    *( f32 *)((char*)_spbuf32 + 36) = 0;
    *( s32 *)((char*)_spbuf32 + 44) = 0;
}
void * fn_1_2A846C(void *arg0, s16 arg1) {
    void *var_r29;

    if (arg0 != NULL) {
        fn_1_236D24(*(void**)((char*)(arg0)  + 0x8));
        *(u32*)((char*)(arg0)  + 0x0) = 0;
        if ((s32) *(u32*)((char*)(arg0)  + 0x0) != 0) {
            *(void **)((char *)arg0 + 0x8) = fn_1_236CD0(0, 0xD);
        } else {
            *(u32*)((char*)(arg0)  + 0x8) = 0;
        }
        fn_80006EF0(*(void **)((char *)arg0 + 0xC), (void *)fn_1_2A72D0, (void *)fn_1_2A72B0, 0);
        *(u32*)((char*)(arg0)  + 0x4) = 0;
        if ((s32) *(u32*)((char*)(arg0)  + 0x4) != 0) {
            var_r29 = fn_1_236CD0(0x10, 0xD);
            if (var_r29 != 0) {
                var_r29 = fn_800071D4(var_r29, (void *)fn_1_2A72A4, (void *)fn_1_2A72D0, 0x20, 0);
            }
            *(void **)((char *)arg0 + 0xC) = var_r29;
        } else {
            *(u32*)((char*)(arg0)  + 0xc) = 0;
        }
        if (arg1 > 0) {
            fn_80006E00((void*)(arg0));
        }
    }
    return arg0;
}

}
