// REL unit .text 0x2A06E8..0x2A0D80 (carved from auto/tu_2a06e8):
// ctor/dtor pair (fn_1_2A06E8 init, fn_1_2A071C stamp + slot-2 sweep
// + array frees), null-stub fn_1_2A0800, array remove fn_1_2A080C,
// slot-10 sum fn_1_2A08A8, insert fn_1_2A092C, rebuild fn_1_2A0A28
// (slot-11 accumulation, fn_1_236A84 resizes), frees fn_1_2A0C94/
// fn_1_2A0D00.  EQUIVALENT, not matching (docs/EQUIVALENT.md).
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
#define NULL 0

extern f32 lbl_1_data_37830;
extern f32 lbl_1_rodata_1B9B0;
extern f32 lbl_1_rodata_1B9C8;

typedef void (*SlotFn_fn_1_2A071C_1)(void*, s32);
typedef s32 (*SlotFn_fn_1_2A08A8_1)(void*);
typedef s32 (*SlotFn_fn_1_2A0A28_1)(void*, void*, void*, f32, f32);
typedef void (*SlotFn_fn_1_2A0A28_2)(void*, void*, void*, f32, f32);

extern "C" {
void fn_1_2A06E8(void *arg0, s32 arg1);
void * fn_1_2A071C(void *arg0, s16 arg1);
void fn_1_2A0800(void*arg0);
void fn_1_2A080C(void *arg0, u32 arg1, void*arg2, void*arg3, void*arg4);
void fn_1_2A08A8(void *arg0);
void fn_1_2A092C(void *arg0, void *arg1, s32 arg2, void *arg3);
void fn_1_2A0A28(void *arg0, s32 arg1);
void * fn_1_2A0C94(void *arg0, s16 arg1);
void * fn_1_2A0D00(void *arg0, s16 arg1);
void fn_1_236A84(void* arg0_, s32 n, s32 elem);
void fn_1_236F64(void *self, unsigned index, int flags);
void* fn_1_2371A4();
int fn_1_2371B0();
s32 fn_1_2A0D80(void *);
s32 fn_1_2A0E08(void *);
void fn_80006E00(void* p);

void fn_1_2A06E8(void *arg0, s32 arg1) {
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37830;
    *(u32*)((char*)(arg0)  + 0x14) = 0;
    *(u32*)((char*)(arg0)  + 0x10) = 0;
    *(u32*)((char*)(arg0)  + 0x18) = 0;
    *(u32*)((char*)(arg0)  + 0x20) = 0;
    *(u32*)((char*)(arg0)  + 0x1c) = 0;
    *(u32*)((char*)(arg0)  + 0x24) = 0;
    *(u32*)((char*)(arg0)  + 0x4) = arg1;
    *(u32*)((char*)(arg0)  + 0xc) = 0;
}
void * fn_1_2A071C(void *arg0, s16 arg1) {
    s32 temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37830;
loop_4:
        temp_r3 = *(u32*)((char*)(arg0)  + 0x14);
        if (temp_r3 != 0) {
            temp_r3_2 = *(void **)((char *)(*(void **)((char *)arg0 + 0x18)) + ((temp_r3 - 1) * 4));
            if (temp_r3_2 != NULL) {
                (((SlotFn_fn_1_2A071C_1 *)(*(void **)temp_r3_2))[2])(temp_r3_2, 1);
            }
            goto loop_4;
        }
        if ((((void *)((char*)arg0 + 0x1C)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x24) != 0U)) {
            fn_1_236F64(*(void **)((char *)arg0 + 0x24), *(u32 *)((char *)arg0 + 0x1c) * 4, 4);
        }
        if ((((void *)((char*)arg0 + 0x10)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x18) != 0U)) {
            fn_1_236F64(*(void **)((char *)arg0 + 0x18), *(u32 *)((char *)arg0 + 0x10) * 4, 4);
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0x28, 0xA);
        }
    }
    return arg0;
}
void fn_1_2A0800(void*arg0) {
    *(u32 *)0 = 0;
}
void fn_1_2A080C(void *arg0, u32 arg1, void*arg2, void*arg3, void*arg4) {
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r4;

    var_r6 = *(u32*)((char*)(arg0)  + 0x14) - 1;
    var_r7 = var_r6 * 4;
    var_ctr = var_r6 + 1;
    if (var_r6 >= 0) {
loop_1:
        if ((u32)*(void **)((char *)(*(void **)((char *)arg0 + 0x18)) + var_r7) == arg1) {

        } else {
            var_r7 -= 4;
            var_r6 -= 1;
            var_ctr -= 1;
            if (var_ctr == 0) {
                goto block_4;
            }
            goto loop_1;
        }
    } else {
block_4:
        var_r6 = -1;
    }
    var_r5 = var_r6 * 4;
    *(u32 *)((char *)arg0 + 0x14) -= 1;
loop_7:
    temp_r0 = *(u32*)((char*)(arg0)  + 0x14);
    if (var_r6 < temp_r0) {
        var_r6 += 1;
        temp_r4 = (void *)((char *)(*(void **)((char *)arg0 + 0x18)) + var_r5);
        var_r5 += 4;
        *(u32*)((char*)(temp_r4)  + 0x0) = (s32) *(u32*)((char*)(temp_r4)  + 0x4);
        goto loop_7;
    }
    if (temp_r0 != 0) {
        fn_1_2A08A8(arg0);
    }
}
void fn_1_2A08A8(void *arg0) {
    s32 var_r30;
    s32 var_r31;
    void **temp_r3;

    *(u32*)((char*)(arg0)  + 0xc) = 0;
    var_r30 = *(u32*)((char*)(arg0)  + 0x14) - 1;
    var_r31 = var_r30 * 4;
loop_2:
    if (var_r30 >= 0) {
        temp_r3 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x18))) + (var_r31));
        var_r31 -= 4;
        var_r30 -= 1;
        *(u32*)((char*)(arg0)  + 0xc) = (s32) (*(char**)((char*)(arg0)  + 0xc) + (((SlotFn_fn_1_2A08A8_1 *)(*(void **)temp_r3))[10])((void *)temp_r3));
        goto loop_2;
    }
}
void fn_1_2A092C(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 temp_r6;
    s32 var_ctr;
    s32 var_r30;
    s32 var_r4;
    s32 var_r5;
    u32 temp_r27;
    void *var_r31;

    if ((s32) *(u32*)((char*)(arg0)  + 0x14) >= (s32) *(u32*)((char*)(arg0)  + 0x10)) {
        fn_1_2A0E08((void *)((char*)arg0 + 0x10));
    }
    var_r31 = (void *)((char *)arg1 + 4);
    var_r30 = 1;
    *(void **)((char *)(*(void **)((char *)arg0 + 0x18)) + *(u32 *)((char *)arg0 + 0x14) * 4) = arg1;
    *(u32 *)((char *)arg0 + 0x14) += 1;
    do {
        temp_r6 = *(u32*)((char*)(arg0)  + 0x20);
        temp_r27 = *(u32*)((char*)(var_r31)  + 0xc);
        var_r4 = temp_r6 - 1;
        var_r5 = var_r4 * 4;
        var_ctr = var_r4 + 1;
        if (var_r4 >= 0) {
loop_4:
            if ((u32)*(void **)((char *)(*(void **)((char *)arg0 + 0x24)) + var_r5) == temp_r27) {

            } else {
                var_r5 -= 4;
                var_r4 -= 1;
                var_ctr -= 1;
                if (var_ctr == 0) {
                    goto block_7;
                }
                goto loop_4;
            }
        } else {
block_7:
            var_r4 = -1;
        }
        if (var_r4 < 0) {
            if (temp_r6 >= (s32) *(u32*)((char*)(arg0)  + 0x1c)) {
                fn_1_2A0D80((void *)((char*)arg0 + 0x1C));
            }
            *(u32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + *(u32 *)((char *)arg0 + 0x20) * 4) = temp_r27;
            *(u32 *)((char *)arg0 + 0x20) += 1;
        }
        var_r30 -= 1;
        var_r31 = (void *)((char*)(void *)((char*)var_r31 - 4));
    } while (var_r30 >= 0);
    *(u32 *)((char *)arg0 + 0xc) += (u32)arg2;
}
void fn_1_2A0A28(void *arg0, s32 arg1) {
    struct { void* sp44; s32 sp48; s32 sp4C; } at44; // contiguous in retail, read through its address
    struct { f32 sp2C; s32 sp30; s32 sp34; s32 sp38; s32 sp3C; s32 sp40; } at2C; // contiguous in retail, read through its address
    struct { f32 sp14; s32 sp18; s32 sp1C; s32 sp20; s32 sp24; s32 sp28; } at14; // contiguous in retail, read through its address
    struct { void* sp8; s32 spC; s32 sp10; } at8; // contiguous in retail, read through its address
    s32 sp50[64];
    s32 var_r26;
    f32 *var_r30;
    f32 *var_r31;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r24;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r29;
    s32 var_r29_2;
    void **temp_r3;
    void *temp_r3_2;

    at44.sp44 = sp50;
    at44.sp48 = 0;
    at44.sp4C = 0x80000040;
    temp_r24 = fn_1_2371B0();
    at8.sp8 = fn_1_2371A4();
    at8.spC = 0;
    var_r0 = at44.sp4C & 0x7FFFFFFF;
    at8.sp10 = temp_r24 | 0x80000000;
    temp_r24_2 = *(u32*)((char*)(arg0)  + 0x14);
    if (var_r0 < temp_r24_2) {
        if (temp_r24_2 > var_r0) {
            var_r0 = temp_r24_2;
        }
        fn_1_236A84(&at44.sp44, var_r0 * 2, 4);
    }
    at44.sp48 = temp_r24_2;
    temp_r24_3 = *(u32*)((char*)(arg0)  + 0xc);
    var_r0_2 = at8.sp10 & 0x7FFFFFFF;
    if (var_r0_2 < temp_r24_3) {
        if (temp_r24_3 > var_r0_2) {
            var_r0_2 = temp_r24_3;
        }
        fn_1_236A84(&at8.sp8, var_r0_2 * 2, 1);
    }
    at8.spC = temp_r24_3;
    var_r26 = (s32)(u32)at8.sp8;
    var_r29 = 0;
    var_r25 = 0;
loop_10:
    if (var_r29 < (s32) *(u32*)((char*)(arg0)  + 0x14)) {
        temp_r3 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x18))) + (var_r25));
        *(s32*)((char*)at44.sp44 + var_r25) = var_r26;
        var_r26 += (((SlotFn_fn_1_2A0A28_1 *)(*(void **)temp_r3))[11])((void *)temp_r3, (void *)(u32)arg1, (void *)(u32)var_r26, 1.0f, 1.0f);
        var_r25 += 4;
        var_r29 += 1;
        goto loop_10;
    }
    var_r31 = &at14.sp14;
    var_r30 = &at2C.sp2C;
    var_r29_2 = 0;
    at2C.sp2C = *(f32*)((char*)&(lbl_1_rodata_1B9B0)  + 0x0);
    at2C.sp30 = *(u32*)((char*)&(lbl_1_rodata_1B9B0)  + 0x4);
    at2C.sp34 = *(u32*)((char*)&(lbl_1_rodata_1B9B0)  + 0x8);
    at2C.sp38 = *(u32*)((char*)&(lbl_1_rodata_1B9B0)  + 0xc);
    at2C.sp3C = *(u32*)((char*)&(lbl_1_rodata_1B9B0)  + 0x10);
    at2C.sp40 = *(u32*)((char*)&(lbl_1_rodata_1B9B0)  + 0x14);
    at14.sp14 = *(f32*)((char*)&(lbl_1_rodata_1B9C8)  + 0x0);
    at14.sp18 = *(u32*)((char*)&(lbl_1_rodata_1B9C8)  + 0x4);
    at14.sp1C = *(u32*)((char*)&(lbl_1_rodata_1B9C8)  + 0x8);
    at14.sp20 = *(u32*)((char*)&(lbl_1_rodata_1B9C8)  + 0xc);
    at14.sp24 = *(u32*)((char*)&(lbl_1_rodata_1B9C8)  + 0x10);
    at14.sp28 = *(u32*)((char*)&(lbl_1_rodata_1B9C8)  + 0x14);
loop_16:
    if ((var_r29_2 < 4) && (*var_r30 != 0.0f)) {
        var_r25_2 = 0;
        var_r24 = 0;
loop_14:
        if (var_r25_2 < (s32) *(u32*)((char*)(arg0)  + 0x14)) {
            temp_r3_2 = *(void***)((char*)((*(void**)((char*)(arg0) + 0x18))) + (var_r24));
            var_r24 += 4;
            var_r25_2 += 1;
            (((SlotFn_fn_1_2A0A28_2 *)(*(void **)temp_r3_2))[12])((void *)temp_r3_2, (void *)arg1, *(void **)((char *)at44.sp44 + (var_r24 - 4)), *var_r30, *var_r31);
            goto loop_14;
        }
        var_r31 = (f32 *)((char*)(f32 *)((char*)var_r31 + 4));
        var_r30 = (f32 *)((char*)(f32 *)((char*)var_r30 + 4));
        var_r29_2 += 1;
        goto loop_16;
    }
    if (!(at8.sp10 & 0x80000000)) {
        fn_1_236F64((char *)((s32)at8.sp8), at8.sp10 & 0x7FFFFFFF, 4);
    }
    if (!(at44.sp4C & 0x80000000)) {
        fn_1_236F64((char *)((s32)at44.sp44), at44.sp4C * 4, 4);
    }
}
void * fn_1_2A0C94(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;
    s32 temp_r4;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        if (temp_cr0_eq == 0) {
            temp_r4 = *(u32*)((char*)(arg0)  + 0x8);
            if (!(temp_r4 & 0x80000000)) {
                fn_1_236F64((char *)(*(void **)((char *)arg0 + 0x0)), temp_r4 & 0x7FFFFFFF, 4);
            }
        }
        if (arg1 > 0) {
            fn_80006E00((void*)(arg0));
        }
    }
    return arg0;
}
void * fn_1_2A0D00(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;
    s32 temp_r4;

    temp_cr0_eq = arg0 == NULL;
    if (temp_cr0_eq == 0) {
        if (temp_cr0_eq == 0) {
            temp_r4 = *(u32*)((char*)(arg0)  + 0x8);
            if (!(temp_r4 & 0x80000000)) {
                fn_1_236F64((char *)(*(void **)((char *)arg0 + 0x0)), temp_r4 * 4, 4);
            }
        }
        if (arg1 > 0) {
            fn_80006E00((void*)(arg0));
        }
    }
    return arg0;
}

}
