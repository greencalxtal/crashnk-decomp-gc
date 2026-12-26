// REL unit .text 0x2A6E58..0x2A72A4 (carved from auto/tu_2a6e58):
// fn_1_2A6E58 inertia-tensor build: copies/sums the float rows
// from arg0+0x1E0 into arg1 (+0x8 array via fn_1_236CD0),
// fn_800071D4(array, fn_72A4, fn_72D0, 0x20, count) blocks at
// +0xC, per-block cross/dot normalisation (frsqrte), vertex
// index checks via fn_1_2380DC.  EQUIVALENT, not matching
// (docs/EQUIVALENT.md).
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


extern "C" {
void fn_1_2A6E58(void *arg0, void *arg1, void *arg2, void*arg3, void*arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7);
void* fn_1_23624C();
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void *p);
void fn_1_2380DC(void* arg0_, const char* fmt, ...);
void fn_1_2A72A4(void* p);
s32 fn_1_2A72B0();
s32 fn_1_2A72D0();
void fn_80006EF0(void* base, void* ctor, void* dtor, s32 zero);
void* fn_800071D4(void* base, void* ctor, void* dtor, s32 size, s32 count);

void fn_1_2A6E58(void *arg0, void *arg1, void *arg2, void*arg3, void*arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    struct { u16 spC; u16 spE; u16 sp10; } atC; // contiguous in retail, read through its address
    f32 sp8;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 var_f4;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r0;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r3_3;
    s32 temp_r4_2;
    s32 var_r0;
    s32 var_r25;
    s32 var_r29;
    s32 var_r30;
    s32 var_r3;
    s32 var_r6;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r8;
    u16 temp_r0_2;
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r4;
    void *temp_r4_3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;
    void *var_r28;

    temp_r4 = *(void **)((char*)(arg0)  + 0x1e0);
    temp_r25 = *(u32*)((char*)(temp_r4)  + 0x14);
    fn_1_236D24(*(void**)((char*)(arg1)  + 0x8));
    *(u32*)((char*)(arg1)  + 0x0) = temp_r25;
    if ((s32) *(void**)((char*)(arg1)  + 0x0) != 0) {
        *(void**)((char*)(arg1)  + 0x8) = fn_1_236CD0(temp_r25 * 0xC, 0xD);
    } else {
        *(void**)((char*)(arg1)  + 0x8) = NULL;
    }
    var_r3 = 0;
    var_r7 = 0;
    var_r8 = 0;
loop_5:
    if (var_r8 < (s32) *(void**)((char*)(arg1)  + 0x0)) {
        temp_r4_2 = var_r7 + 4;
        temp_r0 = var_r7 + 8;
        var_r8 += 1;
        temp_r6 = (void *)((char *)(*(void **)((char *)(*(void **)((char *)arg0 + 0x1E0)) + 0x18)) + var_r3);
        var_r3 += 0x10;
        *(f32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + var_r7) = *(f32 *)((char *)temp_r6 + 0x0) + *(f32 *)((char *)arg2 + 0x0);
        var_r7 += 0xC;
        *(f32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r4_2) = *(f32 *)((char *)temp_r6 + 0x4) + *(f32 *)((char *)arg2 + 0x4);
        *(f32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r0) = *(f32 *)((char *)temp_r6 + 0x8) + *(f32 *)((char *)arg2 + 0x8);
        goto loop_5;
    }
    temp_r25_2 = *(u32*)((char*)(*(void**)((char*)(arg0) + 0x1e0)) + 0x20);
    fn_80006EF0(*(void**)((char*)(arg1)  + 0xc), &fn_1_2A72D0, &fn_1_2A72B0, 0);
    *(u32*)((char*)(arg1)  + 0x4) = temp_r25_2;
    if ((s32) *(void**)((char*)(arg1)  + 0x4) != 0) {
        var_r28 = fn_1_236CD0((temp_r25_2 << 5) + 0x10, 0xD);
        if (var_r28 != NULL) {
            var_r28 = fn_800071D4(var_r28, (void *)fn_1_2A72A4, (void *)fn_1_2A72D0, 0x20, temp_r25_2);
        }
        *(void**)((char*)(arg1)  + 0xc) = var_r28;
    } else {
        *(void**)((char*)(arg1)  + 0xc) = NULL;
    }
    var_r29 = 0;
    var_r30 = 0;
    var_r25 = 0;
loop_41:
    if (var_r29 >= (s32) *(void**)((char*)(arg1)  + 0x4)) {
        return;
    }
    temp_r28 = *(char**)((char*)(arg1)  + 0xc) + var_r30;
    *(void**)((char*)(temp_r28)  + 0x18) = arg1;
    fn_1_236D24(*(void**)((char*)(temp_r28)  + 0x14));
    *(u32*)((char*)(temp_r28)  + 0x0) = 3;
    if ((s32) *(void**)((char*)(temp_r28)  + 0x0) != 0) {
        *(void **)((char *)temp_r28 + 0x14) = fn_1_236CD0(0xC, 0xD);
    } else {
        *(u32*)((char*)(temp_r28)  + 0x14) = NULL;
    }
    var_r7_2 = 0;
    var_r6 = 0;
loop_19:
    if (var_r7_2 >= (s32) *(void**)((char*)(temp_r28)  + 0x0)) {
        temp_r6_2 = *(void **)((char*)(temp_r28)  + 0x14);
        temp_r5 = *(void **)((char*)(arg1)  + 0x8);
        temp_r4_3 = (void *)((char *)temp_r5 + *(u32 *)((char *)temp_r6_2 + 0x4) * 0xC);
        temp_f3 = *(f32*)((char*)(temp_r4_3)  + 0x0);
        temp_f5 = *(f32*)((char*)(temp_r4_3)  + 0x8);
        temp_f4 = *(f32*)((char*)(temp_r4_3)  + 0x4);
        temp_r3 = (void *)((char *)temp_r5 + *(u32 *)((char *)temp_r6_2 + 0x0) * 0xC);
        temp_f6 = temp_f3 - *(f32*)((char*)(temp_r3)  + 0x0);
        temp_r3_2 = (void *)((char *)temp_r5 + *(u32 *)((char *)temp_r6_2 + 0x8) * 0xC);
        temp_f8 = temp_f5 - *(f32*)((char*)(temp_r3)  + 0x8);
        temp_f7 = temp_f4 - *(f32*)((char*)(temp_r3)  + 0x4);
        temp_f5_2 = *(f32*)((char*)(temp_r3_2)  + 0x8) - temp_f5;
        temp_f3_2 = *(f32*)((char*)(temp_r3_2)  + 0x0) - temp_f3;
        temp_f4_2 = *(f32*)((char*)(temp_r3_2)  + 0x4) - temp_f4;
        temp_f8_2 = (temp_f8 * temp_f3_2) - (temp_f5_2 * temp_f6);
        temp_f6_2 = (temp_f6 * temp_f4_2) - (temp_f3_2 * temp_f7);
        temp_f5_3 = (temp_f7 * temp_f5_2) - (temp_f4_2 * temp_f8);
        var_f4 = (temp_f6_2 * temp_f6_2) + ((temp_f5_3 * temp_f5_3) + (temp_f8_2 * temp_f8_2));
        if (var_f4 > 0.0f) {
            temp_f1 = __frsqrte(var_f4);
            temp_f1_2 = 0.5 * temp_f1 * -(((f64) var_f4 * (temp_f1 * temp_f1)) - 3.0);
            temp_f1_3 = 0.5 * temp_f1_2 * -(((f64) var_f4 * (temp_f1_2 * temp_f1_2)) - 3.0);
            var_f4 = (f32) ((f64) var_f4 * (0.5 * temp_f1_3 * -(((f64) var_f4 * (temp_f1_3 * temp_f1_3)) - 3.0)));
        } else if (var_f4 < 0.0f) {
            var_f4 = __float_nan;
        } else {
            sp8 = var_f4;
            temp_r3_3 = *( s32* )&sp8 & 0x7F800000;
            switch (temp_r3_3) {                    /* irregular */
            case 0x7F800000:
                if (*( s32* )&sp8 & 0x7FFFFF) {
                    var_r0 = 1;
                } else {
                    var_r0 = 2;
                }
                break;
            case 0x0:
                if (*( s32* )&sp8 & 0x7FFFFF) {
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
        if (var_f4 != 0.0f) {
            *(f32*)((char*)(temp_r28)  + 0x4) = (f32) (temp_f5_3 / var_f4);
            *(f32*)((char*)(temp_r28)  + 0x8) = (f32) (temp_f8_2 / var_f4);
            *(f32*)((char*)(temp_r28)  + 0xc) = (f32) (temp_f6_2 / var_f4);
            temp_r3_4 = (void *)((char *)(*(void **)((char *)arg1 + 0x8)) + *(u32 *)((char *)(*(void **)((char *)temp_r28 + 0x14)) + 0x0) * 0xC);
            *(f32 *)((char *)temp_r28 + 0x10) = (f32)-((*(f32 *)((char *)temp_r28 + 0xC) * *(f32 *)((char *)temp_r3_4 + 0x8)) - ((-*(f32 *)((char *)temp_r28 + 0x4) * *(f32 *)((char *)temp_r3_4 + 0x0)) - (*(f32 *)((char *)temp_r28 + 0x8) * *(f32 *)((char *)temp_r3_4 + 0x4))));
            *(u8*)((char*)(temp_r28)  + 0x1c) = 0;
        } else {
            *(u8*)((char*)(temp_r28)  + 0x1c) = 1;
        }
        var_r30 += 0x20;
        var_r29 += 1;
        var_r25 += 6;
        goto loop_41;
    }
    temp_r3_5 = (void *)((char *)(*(void **)((char *)(*(void **)((char *)arg0 + 0x1E0)) + 0x24)) + var_r25);
    atC.spC = *(u16*)((char*)(temp_r3_5)  + 0x0);
    atC.spE = *(u16*)((char*)(temp_r3_5)  + 0x2);
    atC.sp10 = *(u16*)((char*)(temp_r3_5)  + 0x4);
    temp_r0_2 = *(&atC.spC + ((var_r7_2 * 2) & 0x1FE));
    if ((s32) temp_r0_2 == -1) {
        fn_1_2380DC((void *)((char *)fn_1_23624C() + 8), "Invalid vertext index in Intertia Tensor computation");
        return;
    }
    var_r7_2 += 1;
    *(s32 *)((char *)(*(void **)((char *)temp_r28 + 0x14)) + var_r6) = (s32)temp_r0_2;
    var_r6 += 4;
    goto loop_19;
}

}
