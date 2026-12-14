// REL unit .text 0x294610..0x294E5C (carved from auto/tu_294610):
// fn_1_294610 snapshots every +0x34 array item via fn_1_292918;
// fn_1_294668 records arg1 into the +0x40 history slot selected by
// +0x68 and integrates the items by the fabs difference (items with
// clear +0x18 bits via fn_1_292208); fn_1_294798 interpolates
// between history slots in +0x88 steps (slot 0x60/0x94/0xA0/0x4C/0x58
// element updates, slot-3 fills on the +0x80 object, floor/ceil
// carry into the interpolated pair) and toggles +0x68.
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


typedef void (*SlotFn_fn_1_294798_1)(void*, void*);
typedef void (*SlotFn_fn_1_294798_2)(void*, void*, s32);
typedef void (*SlotFn_fn_1_294798_3)(void*, void*, void*);
typedef void (*SlotFn_fn_1_294798_4)(void*, void*);
typedef f32 (*SlotFn_fn_1_294798_5)(void*, void*);
typedef void (*SlotFn_fn_1_294798_6)(void*, void*, s32);
typedef void (*SlotFn_fn_1_294798_7)(void*, void*, void*);
typedef void (*SlotFn_fn_1_294798_8)(void*, void*);
typedef void * (*SlotFn_fn_1_294798_9)(void*, void*);
typedef void (*SlotFn_fn_1_294798_10)(void*, void*);
typedef void (*SlotFn_fn_1_294798_11)(void*, void*, void*);
typedef void (*SlotFn_fn_1_294798_12)(void*, void*);
typedef void (*SlotFn_fn_1_294798_13)(void*, void*, void*, void*, void*, void*, s32, f32);
typedef void (*SlotFn_fn_1_294798_14)(void*, void*, void*, void*, void*, void*, s32, f32);
typedef void (*SlotFn_fn_1_294798_15)(void*, void*, void*, void*, void*, void*, s32, f32);

extern float lbl_1_rodata_1B198;
static inline f32 fabsf(f32 x) { return __fabsf(x); }

extern "C" {
void fn_1_294610(void *arg0);
void fn_1_294668(void *arg0, void *arg1);
void fn_1_294798(void *arg0, void *arg1);
s32 fn_1_288B24(void *arg0);
double floor(double x);
double ceil(double x);
s32 fn_1_28A67C(s32, s32, s32);
void fn_1_292208(void *arg0, f32 farg0);
void fn_1_292918(void *arg0);
void fn_1_293394(void *arg0);

void fn_1_294610(void *arg0) {
    char *p = *(char **)((char *)arg0 + 0x34);
    char *end = p + *(u32 *)((char *)arg0 + 0x30) * 4;
    for (; p != end; p += 4) {
        fn_1_293394(*(void **)p);
    }
}
void fn_1_294668(void *arg0, void *arg1) {
    char *elem = *(char **)((char *)arg0 + 0x40) + *(u32 *)((char *)arg0 + 0x68) * 8;
    s32 word0 = *(s32 *)arg1;
    f32 float1 = *(f32 *)((char *)arg1 + 0x4);
    s32 elemWord0 = *(s32 *)(elem + 0x0);
    f32 elemFloat1 = *(f32 *)(elem + 0x4);
    *(s32 *)((char *)arg0 + 0x5c) = word0;
    *(f32 *)((char *)arg0 + 0x60) = float1;
    *(s32 *)(elem + 0x0) = *(s32 *)((char *)arg0 + 0x5c);
    *(f32 *)(elem + 0x4) = *(f32 *)((char *)arg0 + 0x60);
    f32 temp_f30 = fabsf((f32)(elemWord0 - word0)) + (float1 - elemFloat1);
    char *p = *(char **)((char *)arg0 + 0x34);
    char *end = p + *(u32 *)((char *)arg0 + 0x30) * 4;
    for (; p != end; p += 4) {
        void *item = *(void **)p;
        fn_1_292918(item);
        u8 flag = *(u8 *)((char *)item + 0x18);
        if ((((s32)((flag << 0x1A) & 0xC0000000) >> 0x1F) | ((s32)((flag << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            fn_1_292208(item, temp_f30);
        }
        *(f32 *)((char *)item + 0x14) = lbl_1_rodata_1B198;
        *(f32 *)((char *)item + 0x1a0) = temp_f30;
    }
}
void fn_1_294798(void *arg0, void *arg1) {
    s32 sp54;
    s32 sp50;
    f32 sp40;
    s32 sp3C;
    f32 sp38;
    s32 sp34;
    f32 sp30;
    s32 sp2C;
    f32 sp28;
    s32 sp24;
    f32 sp20;
    s32 sp1C;
    f32 sp18;
    s32 sp14;
    f32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f2;
    f64 temp_f0;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r6;
    s32 var_r25_2;
    u32 temp_r31;
    u8 temp_r27;
    u8 var_r27;
    u8 var_r5;
    u8 var_r5_2;
    void **temp_r3;
    void **temp_r3_3;
    void **temp_r3_4;
    void **temp_r3_5;
    void **var_r25;
    void **var_r4;
    void *temp_r12;
    u32 temp_r25_2;
    void *temp_r3_2;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r7;
    void *var_r7;
    void *var_r7_2;
    void *var_r7_3;

    fn_1_288B24(arg0);
    if ((u8) *(u8*)((char*)(arg0)  + 0xa5) != 0) {
        temp_r5 = *(u32*)((char*)(arg1)  + 0x0);
        sp34 = temp_r5;
        sp38 = *(f32*)((char*)(arg1)  + 0x4);
        fn_1_294668(arg0, &sp34);
        return;
    }
    for (char *p = *(char **)((char *)arg0 + 0x34); p != *(char **)((char *)arg0 + 0x34) + *(u32 *)((char *)arg0 + 0x30) * 4; p += 4) {
        fn_1_292918(*(void **)p);
    }
    temp_r7 = *(char**)((char*)(arg0)  + 0x40) + (*(u32*)((char*)(arg0)  + 0x68) * 8);
    sp8 = 0;
    temp_f31 = (f32) (*(f32*)((char*)(arg1)  + 0x0) - *(f32*)((char*)(temp_r7)  + 0x0)) + (*(f32*)((char*)(arg1)  + 0x4) - *(f32*)((char*)(temp_r7)  + 0x4));
    if ((*(void **)((char *)arg0 + 0x80) != NULL) && ((s32) *(u32*)((char*)(arg0)  + 0x30) > 0)) {
        temp_f1 = *(f32*)((char*)(arg0)  + 0x88);
        if ((temp_f1 > 0.0f) && (temp_f31 > temp_f1)) {
            var_r27 = 0;(((SlotFn_fn_1_294798_1*)(*(void**)((char*)(arg0) + 0)))[24])(arg0, *(char**)((char*)(arg0)  + 0x4c) + (*(u32*)((char*)(arg0)  + 0x68) * 0x10));
            temp_f3 = *(f32*)((char*)(arg0)  + 0x88);
            sp50 = 0x43300000;
            temp_r3_2 = *(char **)((char *)(arg0) + 0x40) + *(u32 *)((char *)(arg0) + 0x68) * 8;
            var_r25_2 = 0;
            temp_r26 = (s32) (temp_f31 / temp_f3);
            sp40 = *(f32*)((char*)(temp_r3_2)  + 0x4);
            sp54 = temp_r26 ^ 0x80000000;
            sp3C = *(u32*)((char*)(temp_r3_2)  + 0x0);
            temp_f30 = -(((f32) temp_r26 * temp_f3) - temp_f31);
loop_23:
            if (var_r25_2 < temp_r26) {
                var_r5 = 0;
                sp8 = 0;
                temp_r4 = *(char **)((char *)(arg0) + 0x40) + *(u32 *)((char *)(arg0) + 0x68) * 8;
                if ((sp3C != *(s32 *)((char *)(temp_r4) + 0x0)) || (sp40 != *(f32 *)((char *)(temp_r4) + 0x4))) {
                    var_r5 = 1;
                }
                if (var_r5 != 0) {
                    sp2C = sp3C;
                    sp30 = sp40;(((SlotFn_fn_1_294798_2*)(*(void**)((char*)(arg0) + 0)))[19])(arg0, &sp2C, sp3C);
                }
                temp_r28 = var_r27 * 0x10;(((SlotFn_fn_1_294798_3*)(*(void**)((char*)(arg0) + 0)))[22])(arg0, *(char**)((char*)(arg0)  + 0xa0) + temp_r28, &sp8);(((SlotFn_fn_1_294798_4*)(*(void**)((char*)(arg0) + 0)))[24])(arg0, *(char**)((char*)(arg0)  + 0x94) + temp_r28);
                temp_r5_2 = *(u32*)((char*)(arg0)  + 0x94);
                var_r7 = arg0;
                temp_r27 = var_r27 == 0;
                if (arg0 != NULL) {
                    var_r7 = (void *)((char*)arg0 + 0x14);
                }
                sp24 = sp3C;
                sp28 = sp40;
                temp_r3_3 = *(void ***)((char*)(arg0)  + 0x80);
                (((SlotFn_fn_1_294798_13*)(*temp_r3_3))[3])(temp_r3_3, &sp24, (void *)(temp_r5_2 + temp_r28), *(char**)((char*)(arg0)  + 0xa0) + temp_r28, var_r7, (void *)(temp_r5_2 + (((u32) __cntlzw((var_r27)) >> 1U) & 0xFF0)), sp8, *(f32*)((char*)(arg0)  + 0x88));
                temp_r0 = (temp_r27 * 0x10) & 0xFF0;
                var_r27 = temp_r27;(((SlotFn_fn_1_294798_5*)(*(void**)((char*)(arg0) + 0)))[25])(arg0, *(char**)((char*)(arg0)  + 0x94) + temp_r0);
                temp_f1_2 = sp40 + *(f32*)((char*)(arg0)  + 0x88);
                temp_f0 = fabsf(temp_f1_2);
                sp40 = temp_f1_2;
                0.0f;
                if ((f32) temp_f0 == 1.0f) {
                    if (temp_f1_2 > 0.0f) {
                        var_f2 = (f32)floor((double)temp_f1_2);
                    } else {
                        var_f2 = (f32)ceil((double)temp_f1_2);
                    }
                    sp40 -= var_f2;
                    sp3C += (s32) var_f2;
                }
                var_r25_2 += 1;
                goto loop_23;
            }
            if (temp_f30 > 0.000001f) {
                var_r5_2 = 0;
                sp8 = 0;
                temp_r4_2 = *(char **)((char *)(arg0) + 0x40) + *(u32 *)((char *)(arg0) + 0x68) * 8;
                if ((sp3C != *(s32 *)((char *)(temp_r4_2) + 0x0)) || (sp40 != *(f32 *)((char *)(temp_r4_2) + 0x4))) {
                    var_r5_2 = 1;
                }
                if (var_r5_2 != 0) {
                    sp1C = sp3C;
                    sp20 = sp40;(((SlotFn_fn_1_294798_6*)(*(void**)((char*)(arg0) + 0)))[19])(arg0, &sp1C, sp3C);
                }
                temp_r25 = var_r27 * 0x10;(((SlotFn_fn_1_294798_7*)(*(void**)((char*)(arg0) + 0)))[22])(arg0, *(char**)((char*)(arg0)  + 0xa0) + temp_r25, &sp8);(((SlotFn_fn_1_294798_8*)(*(void**)((char*)(arg0) + 0)))[24])(arg0, *(char**)((char*)(arg0)  + 0x94) + temp_r25);
                var_r7_2 = arg0;
                if (arg0 != NULL) {
                    var_r7_2 = (void *)((char*)arg0 + 0x14);
                }
                sp14 = sp3C;
                sp18 = sp40;
                temp_r3_4 = *(void ***)((char*)(arg0)  + 0x80);
                (((SlotFn_fn_1_294798_14*)(*temp_r3_4))[3])(temp_r3_4, &sp14, *(char**)((char*)(arg0)  + 0x94) + temp_r25, *(char**)((char*)(arg0)  + 0xa0) + temp_r25, var_r7_2, (void *)(*(char **)((char *)(arg0) + 0x4c) + (((u32) __cntlzw((*(s32*)((char *)(arg0) + 0x68))) >> 1U) & 0xFF0)), sp8, temp_f30);(((SlotFn_fn_1_294798_9*)(*(void**)((char*)(arg0) + 0)))[25])(arg0, (void *)(*(char **)((char *)(arg0) + 0x4c) + (((u32) __cntlzw((*(s32*)((char *)(arg0) + 0x68))) >> 1U) & 0xFF0)));
            } else {
                temp_r5_3 = *(u32*)((char*)(arg0)  + 0x4c);
                temp_r25_2 = temp_r5_3 + (((u32) __cntlzw(*(u32 *)((char *)(arg0) + 0x68)) >> 1U) & 0xFF0);
                fn_1_28A67C((s32)((void *)((char*)temp_r25_2 + 4)), (s32)(*(char**)((char*)(arg0)  + 0x94) + ((var_r27 * 0x10) + 4)), temp_r5_3);
                *(u32*)((char*)(temp_r25_2)  + 0x0) = (s32) *(u32*)((char*)(temp_r25_2)  + 0xc);
            }
        } else {(((SlotFn_fn_1_294798_10*)(*(void**)((char*)(arg0) + 0)))[24])(arg0, *(char**)((char*)(arg0)  + 0x4c) + (*(u32*)((char*)(arg0)  + 0x68) * 0x10));(((SlotFn_fn_1_294798_11*)(*(void**)((char*)(arg0) + 0)))[22])(arg0, *(char**)((char*)(arg0)  + 0x58) + (*(u32*)((char*)(arg0)  + 0x68) * 0x10), &sp8);
            temp_r6 = *(u32*)((char*)(arg0)  + 0x68);
            temp_r10 = *(u32*)((char*)(arg0)  + 0x4c);
            var_r7_3 = arg0;
            if (arg0 != NULL) {
                var_r7_3 = (void *)((char*)arg0 + 0x14);
            }
            temp_r12 = *(char**)((char*)(arg0)  + 0x40) + (temp_r6 * 8);
            temp_r11 = temp_r6 * 0x10;
            spC = *(u32*)((char*)(temp_r12)  + 0x0);
            sp10 = *(f32*)((char*)(temp_r12)  + 0x4);
            temp_r3_5 = *(void ***)((char*)(arg0)  + 0x80);
            (((SlotFn_fn_1_294798_15*)(*temp_r3_5))[3])(temp_r3_5, &spC, (void *)(temp_r10 + temp_r11), *(char**)((char*)(arg0)  + 0x58) + temp_r11, var_r7_3, (void *)(temp_r10 + (((u32) __cntlzw((temp_r6)) >> 1U) & 0xFF0)), sp8, (f32)(*(f32 *)((char *)(arg1) + 0x0) - *(f32 *)((char *)(temp_r12) + 0x0)) + (*(f32 *)((char *)(arg1) + 0x4) - *(f32 *)((char *)(temp_r12) + 0x4)));(((SlotFn_fn_1_294798_12*)(*(void**)((char*)(arg0) + 0)))[25])(arg0, (void *)(*(char **)((char *)(arg0) + 0x4c) + (((u32) __cntlzw((*(s32*)((char *)(arg0) + 0x68))) >> 1U) & 0xFF0)));
        }
        *(u32*)((char*)(arg0)  + 0x5c) = *(u32 *)((char *)(arg1) + 0x0);
        *(f32*)((char*)(arg0)  + 0x60) = (f32) *(f32*)((char*)(arg1)  + 0x4);
        temp_r3_6 = *(char **)((char *)(arg0) + 0x40) + (((u32) __cntlzw(*(u32 *)((char *)(arg0) + 0x68)) >> 2U) & 0x7F8);
        *(u32*)((char*)(temp_r3_6)  + 0x0) = (s32) *(u32*)((char*)(arg0)  + 0x5c);
        *(f32*)((char*)(temp_r3_6)  + 0x4) = (f32) *(f32*)((char*)(arg0)  + 0x60);
        *(u32*)((char*)(arg0)  + 0x68) = (s32) (u8) (*(s32*)((char*)(arg0)  + 0x68) == 0);
    } else {
        *(u32*)((char*)(arg0)  + 0x5c) = *(u32 *)((char *)(arg1) + 0x0);
        *(f32*)((char*)(arg0)  + 0x60) = (f32) *(f32*)((char*)(arg1)  + 0x4);
        temp_r3_7 = *(char **)((char *)(arg0) + 0x40) + *(u32 *)((char *)(arg0) + 0x68) * 8;
        *(u32*)((char*)(temp_r3_7)  + 0x0) = (s32) *(u32*)((char*)(arg0)  + 0x5c);
        *(f32*)((char*)(temp_r3_7)  + 0x4) = (f32) *(f32*)((char*)(arg0)  + 0x60);
    }
    for (char *p = *(char **)((char *)arg0 + 0x34); p != *(char **)((char *)arg0 + 0x34) + *(u32 *)((char *)arg0 + 0x30) * 4; p += 4) {
        void *item = *(void **)p;
        *(f32 *)((char *)item + 0x14) = lbl_1_rodata_1B198;
        *(f32 *)((char *)item + 0x1a0) = temp_f31;
    }
}

}
