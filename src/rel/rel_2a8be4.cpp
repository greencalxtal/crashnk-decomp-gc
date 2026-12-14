// REL unit .text 0x2A8BE4..0x2A9E20 (carved from auto/tu_2a8be4):
// gate fn_1_2A8BE4; fn_1_2A8C28 slot-8/11/15/7/16/10 walk
// (fabsf/floor/ceil wrap at +0x5C); fn_1_2A9160 dedupe via
// fn_1_23A1C8 appends and fn_1_27B228/fn_1_2632EC merges;
// fn_1_2A9964 pairwise slot-11 bisection (fn_1_270D60).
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

extern f32 lbl_1_rodata_1C088;
extern f32 lbl_1_rodata_1C098;

typedef f32 (*SlotFn_fn_1_2A8C28_1)(void*, void*, f32, f32);
typedef void (*SlotFn_fn_1_2A8C28_2)(void*, void*, void*, f32);
typedef s32 (*SlotFn_fn_1_2A8C28_3)(void*, s32);
typedef void (*SlotFn_fn_1_2A8C28_4)(void*, void*);
typedef void (*SlotFn_fn_1_2A8C28_5)(void*, void*, void*);
typedef void (*SlotFn_fn_1_2A8C28_6)(void*);
typedef void (*SlotFn_fn_1_2A8C28_7)(void*, void*);
typedef void (*SlotFn_fn_1_2A9160_1)(void*, s32, void*);
typedef u8 (*SlotFn_fn_1_2A9964_1)(void*);
typedef f32 (*SlotFn_fn_1_2A9964_2)(void*);
typedef void (*SlotFn_fn_1_2A9964_3)(void*, f32);
typedef s32 (*SlotFn_fn_1_2A9964_4)(void*, f32);
typedef f32 (*SlotFn_fn_1_2A9964_5)(void*);
typedef void (*SlotFn_fn_1_2A9964_6)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_7)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_8)(void*, f32);
typedef void (*SlotFn_fn_1_2A9964_9)(void*, f32);
typedef s32 (*SlotFn_fn_1_2A9964_10)(void*, f32);

extern "C" {
void fn_1_2A8BE4(void*arg0, void *arg1);
void fn_1_2A8C28(void *arg0, void *arg1, void *arg2);
void fn_1_2A9160(void *arg0);
void fn_1_2A9964(void *arg0, void *arg1);
void fn_1_236D24(void *p);
void fn_1_23A1C8(void* vec_, s32* pos, u32 n, s32* value);
void fn_1_253D54(void* arg0_, void* begin_, void* end_);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_27089C(void* arg0_, void* arg1_);
void fn_1_270D60(void* arg0, void* pair);
s32 fn_1_270E34(void *);
s32 fn_1_270EF8(void *);
s32 fn_1_271294(void *);
void fn_1_2732D8(void* list, s32 count, void* data);
void fn_1_274AA0(void *list, void *end, s32 one, void *rec);
s32 fn_1_278570(s32 *, s32 *);
s32 fn_1_27B228(void *, s32 *, s32 *, s32 *, s32 *);
s32 fn_1_27B24C(void *, void **, void **, u8 *, s32 *);
void * fn_1_27B300(void *);
void* fn_1_27B30C(void* self);
void * fn_1_27B318(void *);
s32 fn_1_288BC0(void **, s32 *);
void fn_1_29408C(void *arg0, u8 arg1);
s32 fn_1_2A9E20(s32 *, s32);
s32 fn_1_2AA8F0();
s32 fn_1_2AB314(void *arg0, void *arg1, s32 *arg2);
void fn_1_38238(void* self, int zero);
void fn_1_38298(void *self, int zero);

unsigned long strlen(const char *str);
double floor(double x);
double ceil(double x);
void fn_1_382F8(void* self);

void fn_1_2A8BE4(void*arg0, void *arg1) {
    if ((s32) *(u32*)((char*)(arg1)  + 0x1c) == 1) {
        fn_1_2AA8F0();
        fn_1_29408C(arg1, 1);
    }
}
void fn_1_2A8C28(void *arg0, void *arg1, void *arg2) {
    f32 sp44;
    s32 sp40;
    f32 sp3C;
    s32 sp38;
    f32 sp34;
    s32 sp30;
    f32 sp2C;
    s32 sp28;
    f32 sp24;
    s32 sp20;
    f32 sp1C;
    s32 sp18;
    f32 sp14;
    s32 sp10;
    f32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f29;
    f32 var_f29_2;
    f32 var_f29_3;
    f32 var_f2;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r6;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    void ***temp_r31;
    void ***temp_r31_2;
    u8 var_r0;
    void ***temp_r3_11;
    void ***temp_r3_2;
    void ***temp_r3_4;
    void ***temp_r3_6;
    void ***temp_r4_3;
    void ***var_r27;
    void ***var_r27_2;
    void ***var_r27_3;
    void ***var_r27_4;
    void ***var_r27_5;
    void **temp_r3_3;
    void **temp_r3_5;
    void **temp_r3_7;
    void **temp_r3_9;
    void *temp_r28;
    void ***temp_r31_3;
    void ***temp_r31_4;
    void *temp_r3_10;
    void *temp_r3_8;
    void *temp_r4_2;

    if ((void *) *(u32*)((char*)(arg1)  + 0x70) == NULL) {
        temp_r6 = *(u32*)((char*)(arg2)  + 0x0);
        sp40 = temp_r6;
        sp44 = *(f32*)((char*)(arg2)  + 0x4);
        fn_1_2AB314(arg0, arg1, &sp40);
        return;
    }
    temp_r4 = *(u32*)((char*)(arg1)  + 0x58);
    temp_r3 = *(u32*)((char*)(arg2)  + 0x0);
    if (temp_r4 > temp_r3) {
        var_r0 = 1;
    } else if (temp_r4 == temp_r3) {
        0.0f;
        var_r0 = *(u8*)((char*)(arg1)  + 0x5c) == *(u8*)((char*)(arg2)  + 0x4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        *(u32*)((char*)(arg0)  + 0x0) = temp_r4;
        *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x5c);
        return;
    }
    if ((u8) *(void**)((char*)(arg1)  + 0x14) != 0) {
        temp_f1 = *(f32*)((char*)(arg2)  + 0x4);
        temp_f2 = (f32) (temp_r3 - temp_r4);
        temp_f31 = temp_f2 + (temp_f1 - *(f32*)((char*)(arg1)  + 0x5c));
        temp_r4_2 = *(void **)((char*)(*(void**)((char*)(arg1) + 0x70)) + 0x14);
        *(f32*)((char*)(temp_r4_2)  + 0x18) = (f32) (0.5f * (((SlotFn_fn_1_2A8C28_1*)(*(void **)arg1))[8])(arg1, &lbl_1_rodata_1C098, temp_f1, temp_f2));(((SlotFn_fn_1_2A8C28_2*)(*(void**)((char*)(arg1) + 0)))[11])(arg1, temp_r4_2, &lbl_1_rodata_1C088, temp_f31);
        *(u8*)((char*)(arg1)  + 0x60) = 1;
        temp_r3_2 = *(void ****)((char*)(arg1)  + 0x38);
        var_r27 = temp_r3_2;
        temp_r31 = (void ***)((char *)temp_r3_2 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_17:
        if (var_r27 != temp_r31) {
            var_r28 = *(u32*)((char*)(arg1)  + 0x58);
            var_f29 = *(f32*)((char*)(arg1)  + 0x5c) + temp_f31;
            0.0f;
            if ((f32) fabsf(var_f29) == 1.0f) {
                if (var_f29 > 0.0f) {
                    var_f1 = (f32) floor(var_f29);
                } else {
                    var_f1 = (f32) ceil(var_f29);
                }
                var_f29 -= var_f1;
                var_r28 += (s32) var_f1;
            }
            sp34 = var_f29;
            sp38 = var_r28;
            sp3C = sp34;
            temp_r3_3 = *var_r27;
            sp30 = var_r28;
            (((SlotFn_fn_1_2A8C28_4*)(*(void**)((char*)(*temp_r3_3) + 0)))[15])(temp_r3_3, &sp38);
            var_r27 = (void ***)((char*)(void ***)((char*)var_r27 + 4));
            goto loop_17;
        }
        *(u8*)((char*)(arg1)  + 0x60) = 0;
        temp_r3_4 = *(void ****)((char*)(arg1)  + 0x44);
        var_r27_2 = temp_r3_4;
        temp_r31_2 = (void ***)((char *)temp_r3_4 + (*(u32 *)((char *)arg1 + 0x40) * 4));
loop_25:
        if (var_r27_2 != temp_r31_2) {
            var_r28_2 = *(u32*)((char*)(arg1)  + 0x58);
            var_f29_2 = *(f32*)((char*)(arg1)  + 0x5c) + temp_f31;
            0.0f;
            if ((f32) fabsf(var_f29_2) == 1.0f) {
                if (var_f29_2 > 0.0f) {
                    var_f1_2 = (f32) floor(var_f29_2);
                } else {
                    var_f1_2 = (f32) ceil(var_f29_2);
                }
                var_f29_2 -= var_f1_2;
                var_r28_2 += (s32) var_f1_2;
            }
            sp24 = var_f29_2;
            sp28 = var_r28_2;
            sp2C = sp24;
            temp_r3_5 = *var_r27_2;
            sp20 = var_r28_2;
            (((SlotFn_fn_1_2A8C28_5*)(*(void**)((char*)(*temp_r3_5) + 0)))[7])(temp_r3_5, arg1, &sp28);
            var_r27_2 = (void ***)((char*)(void ***)((char*)var_r27_2 + 4));
            goto loop_25;
        }
        temp_r3_6 = *(void ****)((char*)(arg1)  + 0x38);
        var_r27_3 = temp_r3_6;
        temp_r31_3 = (void ***)((char *)temp_r3_6 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_28:
        if (var_r27_3 != temp_r31_3) {
            temp_r3_7 = *var_r27_3;
            (((SlotFn_fn_1_2A8C28_6*)(*(void**)((char*)(*temp_r3_7) + 0)))[16])(temp_r3_7);
            var_r27_3 = (void ***)((char*)(void ***)((char*)var_r27_3 + 4));
            goto loop_28;
        }
        temp_r3_8 = *(void **)((char*)(arg1)  + 0x70);
        if (temp_r3_8 != NULL) {
            fn_1_270E34(*(void**)((char*)(temp_r3_8)  + 0x14));
        }
        if ((((SlotFn_fn_1_2A8C28_3*)(*(void**)((char*)(arg1) + 0)))[10])(arg1, 0) != 0) {
            fn_1_2A9160(arg1);
        }
        temp_r4_3 = *(void ****)((char*)(arg1)  + 0x38);
        var_r27_4 = temp_r4_3;
        temp_r31_4 = (void ***)((char *)temp_r4_3 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_40:
        if (var_r27_4 != temp_r31_4) {
            var_r28_3 = *(u32*)((char*)(arg1)  + 0x58);
            var_f29_3 = *(f32*)((char*)(arg1)  + 0x5c) + temp_f31;
            0.0f;
            if ((f32) fabsf(var_f29_3) == 1.0f) {
                if (var_f29_3 > 0.0f) {
                    var_f1_3 = (f32) floor(var_f29_3);
                } else {
                    var_f1_3 = (f32) ceil(var_f29_3);
                }
                var_f29_3 -= var_f1_3;
                var_r28_3 += (s32) var_f1_3;
            }
            sp14 = var_f29_3;
            sp18 = var_r28_3;
            sp1C = sp14;
            temp_r3_9 = *var_r27_4;
            sp10 = var_r28_3;
            (((SlotFn_fn_1_2A8C28_7*)(*(void**)((char*)(*temp_r3_9) + 0)))[19])(temp_r3_9, &sp18);
            var_r27_4 = (void ***)((char*)(void ***)((char*)var_r27_4 + 4));
            goto loop_40;
        }
        temp_r3_10 = *(void **)((char*)(arg1)  + 0x70);
        if (temp_r3_10 != NULL) {
            if ((u32) *(u32*)((char*)(arg1)  + 0x78) != 0U) {
                fn_1_270EF8(*(void**)((char*)(temp_r3_10)  + 0x14));
            }
            if ((u32) *(u32*)((char*)(arg1)  + 0x74) != 0U) {
                fn_1_271294(*(void**)((char*)(*(void**)((char*)(arg1) + 0x70)) + 0x14));
            }
        }
        *(f32*)((char*)(arg1)  + 0x5c) = (f32) (*(f32*)((char*)(arg1)  + 0x5c) + temp_f31);
        temp_f1_2 = *(f32*)((char*)(arg1)  + 0x5c);
        0.0f;
        if ((f32) fabsf(temp_f1_2) == 1.0f) {
            if (temp_f1_2 > 0.0f) {
                var_f2 = (f32)floor(temp_f1_2);
            } else {
                var_f2 = (f32)ceil(temp_f1_2);
            }
            *(f32*)((char*)(arg1)  + 0x5c) = (f32) (*(f32*)((char*)(arg1)  + 0x5c) - var_f2);
            *(u32*)((char*)(arg1)  + 0x58) = (s32) (*(char**)((char*)(arg1)  + 0x58) + (s32) var_f2);
        }
    } else {
        temp_r3_11 = *(void ****)((char*)(arg1)  + 0x38);
        var_r27_5 = temp_r3_11;
        temp_r28 = (void ***)((char *)temp_r3_11 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_53:
        if (var_r27_5 != temp_r28) {
            sp8 = *(u32*)((char*)(arg2)  + 0x0);
            spC = *(f32*)((char*)(arg2)  + 0x4);
            fn_1_288BC0((void **)(*var_r27_5), &sp8);
            var_r27_5 = (void ***)((char*)(void ***)((char*)var_r27_5 + 4));
            goto loop_53;
        }
        *(u32*)((char*)(arg1)  + 0x58) = (s32) *(void**)((char*)(arg2)  + 0x0);
        *(f32*)((char*)(arg1)  + 0x5c) = (f32) *(f32*)((char*)(arg2)  + 0x4);
    }
    *(f32 *)((char *)(*(void **)((char *)(*(void **)((char *)arg1 + 0x70)) + 0x14)) + 0x18) = 0.0f;
    *(s32 *)((char *)arg0 + 0x0) = *(s32 *)((char *)arg1 + 0x58);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x5c);
}
void fn_1_2A9160(void *arg0) {
    f32 _cspbuf32[36];
    s32 sp54;
    s32 sp50;
    s32 sp44;
    u32 sp40;
    s32 sp3C;
    s32 sp38;
    u32 sp34;
    s32 sp30;
    s32 sp2C;
    u32 sp24;
    s32 sp20;
    u8 sp8;
    s32 *temp_r30;
    s32 *temp_r3;
    s32 temp_r3_5;
    s32 var_r27;
    u32 *temp_r4_6;
    u32 *temp_r7_2;
    u32 *temp_r7_3;
    u32 *var_r5_2;
    u32 *var_r5_3;
    u32 *var_r5_4;
    u32 *var_r6;
    u32 *var_r6_2;
    u32 temp_r0_3;
    u32 temp_r28_2;
    u32 temp_r29;
    void *temp_r6;
    u32 temp_r7;
    u32 temp_r8;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r29_3;
    u32 var_r29_4;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 var_r0;
    void **temp_r28;
    void **temp_r3_6;
    void **temp_r4;
    void **temp_r4_2;
    void **temp_r4_4;
    void **temp_r4_5;
    void **var_r29_2;
    void **var_r3;
    void **var_r3_2;
    void **var_r3_3;
    void **var_r3_4;
    void *temp_r29_2;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_7;
    void *temp_r4_3;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r8_2;
    void *temp_r9;
    void *var_r10;
    void *var_r28;
    void *var_r28_2;
    void *var_r28_3;
    void *var_r29;
    void *var_r3_5;
    void *var_r5;

    temp_r3 = (s32 *)fn_1_27B30C(*(s32 **)((char *)arg0 + 0x70));
    temp_r30 = temp_r3;
    sp50 = 0;
    sp54 = 0;
    *( f32 *)((char*)_cspbuf32 + 76) = NULL;
    var_r28 = *(void **)((char*)(temp_r3)  + 0x8);
    temp_r29 = (u32)var_r28 + (*(u32 *)((char *)temp_r3 + 0x4) * 8);
loop_16:
    if ((u32)var_r28 != temp_r29) {
        temp_r5 = *(void **)((char*)(*(void**)((char*)(var_r28) + 0x0)) + 0x18);
        *(void **)((char *)_cspbuf32 + 12) = temp_r5;
        temp_r0 = *(u8*)((char*)(temp_r5)  + 0x18);
        if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            var_r3 = (void **)*(void **)((char *)_cspbuf32 + 76);
            temp_r4 = &var_r3[sp54];
loop_4:
            if ((var_r3 != temp_r4) && ((void *) *var_r3 != temp_r5)) {
                var_r3 = (void **)((char*)(void **)((char*)var_r3 + 4));
                goto loop_4;
            }
            if (var_r3 == temp_r4) {
                fn_1_23A1C8(&sp50, (s32 *)temp_r4, 1, (s32 *)((char *)_cspbuf32 + 12));
            }
        }
        temp_r5_2 = *(void **)((char*)(*(void**)((char*)(var_r28) + 0x4)) + 0x18);
        *(void **)((char *)_cspbuf32 + 16) = temp_r5_2;
        temp_r0_2 = *(u8*)((char*)(temp_r5_2)  + 0x18);
        if ((((s32) ((temp_r0_2 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_2 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            var_r3_2 = (void **)*(void **)((char *)_cspbuf32 + 76);
            temp_r4_2 = &var_r3_2[sp54];
loop_11:
            if ((var_r3_2 != temp_r4_2) && ((void *) *var_r3_2 != temp_r5_2)) {
                var_r3_2 = (void **)((char*)(void **)((char*)var_r3_2 + 4));
                goto loop_11;
            }
            if (var_r3_2 == temp_r4_2) {
                fn_1_23A1C8(&sp50, (s32 *)temp_r4_2, 1, (s32 *)((char *)_cspbuf32 + 16));
            }
        }
        var_r28 = (void *)((char*)(void *)((char*)var_r28 + 8));
        goto loop_16;
    }
    fn_1_278570(&sp44, &sp50);
    var_r27 = 0;
    sp38 = 0;
    sp3C = 0;
    sp40 = 0U;
    sp2C = 0;
    sp30 = 0;
    sp34 = 0U;
loop_69:
    temp_r0_3 = *(u32*)((char*)(temp_r30)  + 0x4);
    if (temp_r0_3 != 0) {
        temp_r3_2 = *(void **)((char*)(temp_r30)  + 0x8);
        var_r27 += 1;
        var_r29 = temp_r3_2;
loop_20:
        if (var_r29 != (void *)((char *)temp_r3_2 + temp_r0_3 * 8)) {
            fn_1_2A9964(arg0, var_r29);
            var_r29 = (void *)((char*)(void *)((char*)var_r29 + 8));
            goto loop_20;
        }
        sp20 = 0;
        sp24 = 0;
        *( f32 *)((char*)_cspbuf32 + 28) = NULL;
        fn_1_2A9E20(&sp38, 0);
        fn_1_2732D8(&sp2C, 0, (void *)0);
        fn_1_27B228(*(void**)((char*)(arg0)  + 0x70), &sp50, &sp20, &sp38, &sp2C);
        var_r10 = *(void **)((char *)_cspbuf32 + 28);
        temp_r4_3 = *(void **)((char*)(*(void**)((char*)(arg0) + 0x70)) + 0x14);
loop_36:
        temp_r9 = (void *)((char *)(*(void **)((char *)_cspbuf32 + 28)) + sp24 * 8);
        if (var_r10 != temp_r9) {
            var_r5 = *(void **)((char*)(temp_r4_3)  + 0xb8);
            temp_r6 = (void *)((char *)var_r5 + (*(u32 *)((char *)temp_r4_3 + 0xB4) * 8));
loop_24:
            if (var_r5 != temp_r6) {
                temp_r8 = *(u32*)((char*)(var_r5)  + 0x0);
                temp_r7 = *(u32*)((char*)(var_r10)  + 0x0);
                if ((temp_r8 == temp_r7) && ((u32) *(u32*)((char*)(var_r5)  + 0x4) == (u32) *(u32*)((char*)(var_r10)  + 0x4))) {
                    var_r0 = 1;
                } else if (((u32) *(u32*)((char*)(var_r5)  + 0x4) == temp_r7) && (temp_r8 == (u32) *(u32*)((char*)(var_r10)  + 0x4))) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 == 0) {
                    var_r5 = (void *)((char*)(void *)((char*)var_r5 + 8));
                    goto loop_24;
                }
            }
            if (var_r5 != temp_r6) {
                *(u32*)((char*)(var_r10)  + 0x0) = (u32) *(u32*)((char*)(temp_r9)  - 0x8);
                *(u32*)((char*)(var_r10)  + 0x4) = (u32) *(u32*)((char*)(temp_r9)  - 0x4);
                sp24 -= 1;
            } else {
                var_r10 = (void *)((char*)(void *)((char*)var_r10 + 8));
            }
            goto loop_36;
        }
        if (sp24 != 0) {
            if (temp_r30 != &sp20) {
                sp8 = *( f32 *)((char*)_cspbuf32 + 0);
                fn_1_253D54(temp_r30, (void *)((char *)(*(void **)((char *)_cspbuf32 + 28)) + sp24 * 8), &sp8);
            }
            sp54 = 0;
            var_r28_2 = *(void **)((char*)(temp_r30)  + 0x8);
            temp_r29_2 = (void *)((char *)var_r28_2 + (*(u32 *)((char *)temp_r30 + 0x4) * 8));
loop_56:
            if (var_r28_2 != temp_r29_2) {
                temp_r5_3 = *(void **)((char*)(*(void**)((char*)(var_r28_2) + 0x0)) + 0x18);
                *(void **)((char *)_cspbuf32 + 4) = temp_r5_3;
                temp_r0_4 = *(u8*)((char*)(temp_r5_3)  + 0x18);
                if ((((s32) ((temp_r0_4 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_4 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
                    var_r3_3 = (void **)*(void **)((char *)_cspbuf32 + 76);
                    temp_r4_4 = &var_r3_3[sp54];
loop_44:
                    if ((var_r3_3 != temp_r4_4) && ((void *) *var_r3_3 != temp_r5_3)) {
                        var_r3_3 = (void **)((char*)(void **)((char*)var_r3_3 + 4));
                        goto loop_44;
                    }
                    if (var_r3_3 == temp_r4_4) {
                        fn_1_23A1C8(&sp50, (s32 *)temp_r4_4, 1, (s32 *)((char *)_cspbuf32 + 4));
                    }
                }
                temp_r5_4 = *(void **)((char*)(*(void**)((char*)(var_r28_2) + 0x4)) + 0x18);
                *(void **)((char *)_cspbuf32 + 8) = temp_r5_4;
                temp_r0_5 = *(u8*)((char*)(temp_r5_4)  + 0x18);
                if ((((s32) ((temp_r0_5 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_5 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
                    var_r3_4 = (void **)*(void **)((char *)_cspbuf32 + 76);
                    temp_r4_5 = &var_r3_4[sp54];
loop_51:
                    if ((var_r3_4 != temp_r4_5) && ((void *) *var_r3_4 != temp_r5_4)) {
                        var_r3_4 = (void **)((char*)(void **)((char*)var_r3_4 + 4));
                        goto loop_51;
                    }
                    if (var_r3_4 == temp_r4_5) {
                        fn_1_23A1C8(&sp50, (s32 *)temp_r4_5, 1, (s32 *)((char *)_cspbuf32 + 8));
                    }
                }
                var_r28_2 = (void *)((char*)(void *)((char*)var_r28_2 + 8));
                goto loop_56;
            }
            var_r29_2 = (void **)*(void **)((char *)_cspbuf32 + 76);
            temp_r28 = &var_r29_2[sp54];
loop_65:
            if (var_r29_2 != temp_r28) {
                var_r5_2 = *(u32 **)((char *)_cspbuf32 + 64);
                temp_r4_6 = &var_r5_2[*(s32 *)((char *)_cspbuf32 + 60)];
loop_60:
                if ((var_r5_2 != temp_r4_6) && ((void *)(u32)*var_r5_2 != (void *)*var_r29_2)) {
                    var_r5_2 = (u32 *)((char*)(u32 *)((char*)var_r5_2 + 4));
                    goto loop_60;
                }
                if (var_r5_2 == temp_r4_6) {
                    fn_1_23A1C8(&sp44, (s32 *)temp_r4_6, 1, (s32 *)&var_r29_2);
                }
                var_r29_2 = (void **)((char*)(void **)((char*)var_r29_2 + 4));
                goto loop_65;
            }
        } else {
            fn_1_2732D8(temp_r30, 0, (void *)0);
        }
        fn_1_38298(&sp20, 0);
        goto loop_69;
    }
    if (var_r27 > 1) {
        fn_1_2A9E20(&sp38, 0);
        fn_1_27B228(*(void**)((char*)(arg0)  + 0x70), &sp44, temp_r30, &sp38, &sp2C);
    }
    temp_r3_3 = fn_1_27B300(*(void **)((char*)(arg0)  + 0x70));
    var_r28_3 = *(void **)((char*)(temp_r3_3)  + 0x8);
loop_86:
    temp_r3_4 = *(char**)((char*)(temp_r3_3)  + 0x8) + (*(u32*)((char*)(temp_r3_3)  + 0x4) << 7);
    if (var_r28_3 != temp_r3_4) {
        var_r6 = *(u32 **)((char *)_cspbuf32 + 64);
        var_r5_3 = var_r6;
        temp_r7_2 = &var_r6[*(s32 *)((char *)_cspbuf32 + 60)];
loop_75:
        if ((var_r5_3 != temp_r7_2) && ((u32) *var_r5_3 != (u32) *(void**)((char*)(*(void**)((char*)(var_r28_3) + 0x8)) + 0x18))) {
            var_r5_3 = (u32 *)((char*)(u32 *)((char*)var_r5_3 + 4));
            goto loop_75;
        }
        var_r0_2 = (u32) ((temp_r7_2 - var_r5_3) | (var_r5_3 - temp_r7_2)) >> 0x1FU;
        if (var_r0_2 == 0) {
loop_80:
            if ((var_r6 != temp_r7_2) && ((u32) *var_r6 != (u32) *(void**)((char*)(*(void**)((char*)(var_r28_3) + 0xc)) + 0x18))) {
                var_r6 = (u32 *)((char*)(u32 *)((char*)var_r6 + 4));
                goto loop_80;
            }
            var_r0_2 = var_r6 != temp_r7_2;
        }
        if ((u8) var_r0_2 != 0) {
            *(u32*)((char*)(var_r28_3)  + 0x4) = (s32) *(u32*)((char*)(temp_r3_4)  - 0x7c);
            *(u32*)((char*)(var_r28_3)  + 0x8) = *(u32 *)((char *)temp_r3_4 - 0x78);
            *(u32*)((char*)(var_r28_3)  + 0xc) = *(u32 *)((char *)temp_r3_4 - 0x74);
            *(f32*)((char*)(var_r28_3)  + 0x10) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x70);
            *(f32*)((char*)(var_r28_3)  + 0x14) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x6c);
            *(f32*)((char*)(var_r28_3)  + 0x18) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x68);
            *(f32*)((char*)(var_r28_3)  + 0x1c) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x64);
            *(f32*)((char*)(var_r28_3)  + 0x20) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x60);
            *(f32*)((char*)(var_r28_3)  + 0x24) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x5c);
            *(f32*)((char*)(var_r28_3)  + 0x28) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x58);
            *(f32*)((char*)(var_r28_3)  + 0x2c) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x54);
            *(f32*)((char*)(var_r28_3)  + 0x30) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x50);
            *(f32*)((char*)(var_r28_3)  + 0x34) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x4c);
            *(f32*)((char*)(var_r28_3)  + 0x38) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x48);
            *(f32*)((char*)(var_r28_3)  + 0x3c) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x44);
            *(f32*)((char*)(var_r28_3)  + 0x40) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x40);
            *(f32*)((char*)(var_r28_3)  + 0x44) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x3c);
            *(f32*)((char*)(var_r28_3)  + 0x48) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x38);
            *(f32*)((char*)(var_r28_3)  + 0x4c) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x34);
            *(u8*)((char*)(var_r28_3)  + 0x50) = (u8) *(u8*)((char*)(temp_r3_4)  - 0x30);
            *(f32*)((char*)(var_r28_3)  + 0x54) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x2c);
            *(f32*)((char*)(var_r28_3)  + 0x58) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x28);
            *(f32*)((char*)(var_r28_3)  + 0x5c) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x24);
            *(f32*)((char*)(var_r28_3)  + 0x60) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x20);
            *(f32*)((char*)(var_r28_3)  + 0x64) = (f32) *(f32*)((char*)(temp_r3_4)  - 0x1c);
            *(u32*)((char*)(var_r28_3)  + 0x68) = (s32) *(u32*)((char*)(temp_r3_4)  - 0x18);
            *(u32*)((char*)(var_r28_3)  + 0x6c) = (s32) *(u32*)((char*)(temp_r3_4)  - 0x14);
            *(u32*)((char*)(var_r28_3)  + 0x70) = (s32) *(u32*)((char*)(temp_r3_4)  - 0x10);
            temp_r5_5 = *(void **)((char*)(temp_r3_3)  + 0x8);
            temp_r3_5 = *(u32*)((char*)(temp_r3_3)  + 0x4) - 1;
            *(u32*)((char*)(temp_r3_3)  + 0x4) = temp_r3_5;
            temp_r3_6 = (void **)((char *)temp_r5_5 + (temp_r3_5 << 7));
            (((SlotFn_fn_1_2A9160_1*)(*(void**)((char*)(*temp_r3_6) + 0)))[2])(temp_r3_6, -1, temp_r5_5);
        } else {
            var_r28_3 = (void *)((char*)(void *)((char*)var_r28_3 + 0x80));
        }
        goto loop_86;
    }
    fn_1_27089C(*(void**)((char*)(*(void**)((char*)(arg0) + 0x70)) + 0x14), &sp38);
    var_r29_3 = sp40;
loop_89:
    if (var_r29_3 != (u32) (sp40 + (sp3C << 7))) {
        fn_1_274AA0(temp_r3_3, (void *)((char *)(*(void **)((char *)temp_r3_3 + 0x8)) + (*(u32 *)((char *)temp_r3_3 + 0x4) << 7)), 1, (void *)(u32)var_r29_3);
        var_r29_3 += 0x80;
        goto loop_89;
    }
    temp_r3_7 = fn_1_27B318(*(void **)((char*)(arg0)  + 0x70));
    var_r3_5 = *(void **)((char*)(temp_r3_7)  + 0x8);
loop_104:
    temp_r8_2 = *(char**)((char*)(temp_r3_7)  + 0x8) + (*(u32*)((char*)(temp_r3_7)  + 0x4) * 8);
    if (var_r3_5 != temp_r8_2) {
        var_r6_2 = *(u32 **)((char *)_cspbuf32 + 64);
        var_r5_4 = var_r6_2;
        temp_r7_3 = &var_r6_2[*(s32 *)((char *)_cspbuf32 + 60)];
loop_93:
        if ((var_r5_4 != temp_r7_3) && ((u32) *var_r5_4 != (u32) *(void**)((char*)(*(void**)((char*)(var_r3_5) + 0x0)) + 0x18))) {
            var_r5_4 = (u32 *)((char*)(u32 *)((char*)var_r5_4 + 4));
            goto loop_93;
        }
        var_r0_3 = (u32) ((temp_r7_3 - var_r5_4) | (var_r5_4 - temp_r7_3)) >> 0x1FU;
        if (var_r0_3 == 0) {
loop_98:
            if ((var_r6_2 != temp_r7_3) && ((u32) *var_r6_2 != (u32) *(void**)((char*)(*(void**)((char*)(var_r3_5) + 0x4)) + 0x18))) {
                var_r6_2 = (u32 *)((char*)(u32 *)((char*)var_r6_2 + 4));
                goto loop_98;
            }
            var_r0_3 = var_r6_2 != temp_r7_3;
        }
        if ((u8) var_r0_3 != 0) {
            *(u32*)((char*)(var_r3_5)  + 0x0) = *(u32 *)((char *)temp_r8_2 - 0x8);
            *(u32*)((char*)(var_r3_5)  + 0x4) = *(u32 *)((char *)temp_r8_2 - 0x4);
            *(u32*)((char*)(temp_r3_7)  + 0x4) = (s32) (*(char**)((char*)(temp_r3_7)  + 0x4) - 1);
        } else {
            var_r3_5 = (void *)((char*)(void *)((char*)var_r3_5 + 8));
        }
        goto loop_104;
    }
    var_r29_4 = sp34;
    temp_r28_2 = var_r29_4 + (sp30 * 8);
loop_107:
    if (var_r29_4 != temp_r28_2) {
        fn_1_2632EC(temp_r3_7, (void *)((char *)(*(void **)((char *)temp_r3_7 + 0x8)) + (*(u32 *)((char *)temp_r3_7 + 0x4) * 8)), 1, (void **)(u32)var_r29_4);
        var_r29_4 += 8;
        goto loop_107;
    }
    fn_1_38298(&sp2C, 0);
    fn_1_38238(&sp38, 0);
    if (*(void **)((char *)_cspbuf32 + 64) != NULL) {
        fn_1_236D24(*(void **)((char *)_cspbuf32 + 64));
    }
    if (*(void **)((char *)_cspbuf32 + 76) != NULL) {
        fn_1_236D24(*(void **)((char *)_cspbuf32 + 76));
    }
}
void fn_1_2A9964(void *arg0, void *arg1) {
    f32 _cspbuf32[24];
    u32 sp24;
    s32 sp20;
    u32 sp18;
    s32 sp14;
    u8 sp9;
    u8 sp8;
    f32 temp_f0;
    f32 temp_f29;
    f32 temp_f30;
    f32 var_f1;
    f32 var_f26;
    f32 var_f26_2;
    f32 var_f27;
    f32 var_f27_2;
    f32 var_f28;
    void **temp_r27;
    void **temp_r28;
    void **temp_r3;
    void **temp_r3_2;
    void **var_r29;

    temp_r28 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x0)) + 0x18);
    temp_r27 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x4)) + 0x18);
    temp_f30 = *(f32*)((char*)(temp_r28)  + 0x14);
    temp_f29 = *(f32*)((char*)(temp_r27)  + 0x14);
    if (temp_f30 < temp_f29) {
        var_f28 = temp_f30;
    } else {
        var_f28 = temp_f29;
    }
    if (temp_f30 != temp_f29) {
        if (temp_f30 > temp_f29) {
            var_r29 = temp_r28;
        } else {
            var_r29 = temp_r27;
        }
        sp20 = 0;
        sp24 = 0U;
        *( void* *)((char*)_cspbuf32 + 28) = NULL;
        sp9 = 1;
        fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, &sp20);
        if (sp9 == 0) {
            fn_1_38238(&sp20, 0);
            return;
        }
        fn_1_382F8(&sp20);
        (((SlotFn_fn_1_2A9964_6*)(*(void**)((char*)(*var_r29) + 0)))[11])(var_r29, var_f28);
        fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, &sp20);
        if (sp9 == 0) {
            if ((sp24 != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 28))  + 0x54) <(((SlotFn_fn_1_2A9964_1*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
                fn_1_38238(&sp20, 0);
                return;
            }
            var_f27 = 0.5f * (f32) fabsf(temp_f30 - temp_f29);
            var_f26 = var_f28 + var_f27;
loop_20:
            if (!(var_f27 > 0.0001f)) {
                if (sp9 == 0) {
                    (((SlotFn_fn_1_2A9964_7*)(*(void**)((char*)(*var_r29) + 0)))[11])(var_r29, var_f28);
                    fn_1_38238(&sp20, 0);
                    return;
                }
                goto block_23;
            }
            (((SlotFn_fn_1_2A9964_8*)(*(void**)((char*)(*var_r29) + 0)))[11])(var_r29, var_f26);
            fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp9, &sp20);
            if (sp9 != 0) {
                var_f27 *= 0.5f;
                var_f26 -= var_f27;
                goto loop_20;
            }
            if ((sp24 != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 28))  + 0x54) <(((SlotFn_fn_1_2A9964_2*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
                fn_1_38238(&sp20, 0);
                return;
            }
            var_f27 *= 0.5f;
            var_f26 += var_f27;
            goto loop_20;
        }
block_23:
        fn_1_38238(&sp20, 0);
        goto block_24;
    }
block_24:
    var_f1 = *(f32*)((char*)(temp_r28)  + 0x14);
    temp_f0 = *(f32*)((char*)(temp_r27)  + 0x14);
    if (var_f1 < temp_f0) {

    } else {
        var_f1 = temp_f0;
    }
    sp14 = 0;
    var_f26_2 = var_f1 * 0.5f;
    sp18 = 0U;
    var_f27_2 = var_f26_2;
    *( void* *)((char*)_cspbuf32 + 16) = NULL;
    sp8 = 1;
loop_34:
    if (!(var_f27_2 > 0.0001f)) {
        0.0f;
        if ((var_f27_2 == 0.0001f) && (sp8 != 0)) {
            *( f32 *)((char*)_cspbuf32 + 0) = *(f32*)((char*)(arg1)  + 0x0);
            *( f32 *)((char*)_cspbuf32 + 4) = *(f32*)((char*)(arg1)  + 0x4);
            fn_1_270D60(*(void **)((char *)(*(void **)((char *)arg0 + 0x70)) + 0x14), &*(f32 *)((char *)_cspbuf32 + 0));
            temp_r3 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x0)) + 0x18);
            (((SlotFn_fn_1_2A9964_9*)(*(void**)((char*)(*temp_r3) + 0)))[11])(temp_r3, temp_f30);
            temp_r3_2 = *(void ***)((char*)(*(void**)((char*)(arg1) + 0x4)) + 0x18);
            (((SlotFn_fn_1_2A9964_10*)(*(void**)((char*)(*temp_r3_2) + 0)))[11])(temp_r3_2, temp_f29);
        }
        fn_1_38238(&sp14, 0);
        return;
    }(((SlotFn_fn_1_2A9964_3*)(*(void**)((char*)(temp_r28) + 0)))[11])(temp_r28, var_f26_2);(((SlotFn_fn_1_2A9964_4*)(*(void**)((char*)(temp_r27) + 0)))[11])(temp_r27, var_f26_2);
    fn_1_27B24C(*(void**)((char*)(arg0)  + 0x70), temp_r28, temp_r27, &sp8, &sp14);
    if (sp8 != 0) {
        var_f27_2 *= 0.5f;
        var_f26_2 -= var_f27_2;
        goto loop_34;
    }
    if ((sp18 != 0U) && (*(f32*)((char*)(*( void* *)((char*)_cspbuf32 + 16))  + 0x54) <(((SlotFn_fn_1_2A9964_5*)(*(void**)((char*)(arg0) + 0)))[8])(arg0))) {
        fn_1_38238(&sp14, 0);
        return;
    }
    var_f27_2 *= 0.5f;
    var_f26_2 += var_f27_2;
    goto loop_34;
}

}
