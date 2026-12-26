// REL unit .text 0x2AAAF54..0x2AB924 (carved from auto/tu_2aaf54):
// broadcast-walk fns fn_1_2AAF54/fn_1_2AB054/fn_1_2AB184/
// fn_1_2AB1E8 (fabsf/floor/ceil wrap, slots 15/7/16/19);
// bisection fn_1_2AB314 (slots 8/11/9/10/14); fn_1_2AB768
// slot-8 apply; accessors fn_1_2AB7F0/fn_1_2AB808; dispatch
// fn_1_2AB86C; fn_1_2AB8CC teardown (fn_1_270A18/270648).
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


typedef void (*SlotFn_fn_1_2AAF54_1)(void*, void*);
typedef void (*SlotFn_fn_1_2AB054_1)(void*, void*, void*);
typedef void (*SlotFn_fn_1_2AB184_1)(void*);
typedef void (*SlotFn_fn_1_2AB1E8_1)(void*, void*);
typedef f32 (*SlotFn_fn_1_2AB314_1)(void*);
typedef void (*SlotFn_fn_1_2AB314_2)(void*, f32);
typedef void (*SlotFn_fn_1_2AB314_3)(void*, f32);
typedef s32 (*SlotFn_fn_1_2AB314_4)(void*, s32);
typedef void (*SlotFn_fn_1_2AB314_5)(void*, s32);
typedef void (*SlotFn_fn_1_2AB314_6)(void*);
typedef void (*SlotFn_fn_1_2AB768_1)(void*, void*, void*);

extern "C" {
double floor(double x);
double ceil(double x);
void fn_1_2AAF54(void *arg0, f32 farg0);
void fn_1_2AB054(void *arg0, f32 farg0);
void fn_1_2AB184(void *arg0);
void fn_1_2AB1E8(void *arg0, f32 farg0);
void fn_1_2AB314(void *arg0, void *arg1, void *arg2);
void fn_1_2AB768(void *arg0);
s32 fn_1_2AB7F0(void *arg0);
s32 fn_1_2AB808(void *arg0, s32 arg1, void*arg2);
s32 fn_1_2AB86C(void*arg0, void*arg1, s32 arg2, s32 arg3);
void fn_1_2AB8CC(void *arg0, void*arg1, u8 arg2);
void fn_1_26A1E0(void* arg0_, void* arg1);
void fn_1_270648(void *arg0, void *arg1);
void fn_1_270A18(void *arg0, void *arg1);
s32 fn_1_270E34(void *);
s32 fn_1_270EF8(void *, void *);
s32 fn_1_271294(void *, void *);
s32 fn_1_288BC0(void **, s32 *);
void fn_1_2AA754(void *arg0, void *arg1);
void fn_1_2AA7FC(void *arg0, void *arg1);
void fn_1_2AA9E8(void *arg0, void *arg1);

void fn_1_2AAF54(void *arg0, f32 farg0) {
    struct { s32 sp8; f32 spC; } at8; // contiguous in retail, read through its address
    f32 sp14;
    s32 sp10;
    f32 var_f1;
    f32 var_f31;
    s32 var_r29;
    void ***temp_r30;
    void ***temp_r4;
    void ***var_r28;
    void **temp_r3;

    *(u8*)((char*)(arg0)  + 0x60) = 1;
    var_f31 = *(f32*)((char*)(arg0)  + 0x5c) + farg0;
    temp_r4 = *(void ****)((char*)(arg0)  + 0x38);
    var_r29 = *(u32*)((char*)(arg0)  + 0x58);
    var_r28 = temp_r4;
    temp_r30 = (void ***)((char *)temp_r4 + (*(u32 *)((char *)arg0 + 0x34) * 4));
    0.0f;
    if ((f32) fabsf(var_f31) >= 1.0f) {
        if (var_f31 > 0.0f) {
            var_f1 = (f32) floor(var_f31);
        } else {
            var_f1 = (f32) ceil(var_f31);
        }
        var_f31 -= var_f1;
        var_r29 += (s32) var_f1;
    }
    sp14 = var_f31;
    sp10 = var_r29;
loop_7:
    if (var_r28 != temp_r30) {
        at8.sp8 = var_r29;
        at8.spC = sp14;
        temp_r3 = *var_r28;
        (((SlotFn_fn_1_2AAF54_1*)(*temp_r3))[15])(temp_r3, &at8.sp8);
        var_r28 = (void ***)((char*)(void ***)((char*)var_r28 + 4));
        goto loop_7;
    }
    *(u8*)((char*)(arg0)  + 0x60) = 0;
}
void fn_1_2AB054(void *arg0, f32 farg0) {
    struct { s32 sp10; f32 sp14; } at10; // contiguous in retail, read through its address
    f32 spC;
    s32 sp8;
    f32 var_f1;
    f32 var_f30;
    s32 var_r30;
    void ***temp_r31;
    void ***temp_r4;
    void ***var_r29;
    void **temp_r3;

    temp_r4 = *(void ****)((char*)(arg0)  + 0x44);
    var_r29 = temp_r4;
    temp_r31 = (void ***)((char *)temp_r4 + (*(u32 *)((char *)arg0 + 0x40) * 4));
loop_7:
    if (var_r29 != temp_r31) {
        var_r30 = *(u32*)((char*)(arg0)  + 0x58);
        var_f30 = *(f32*)((char*)(arg0)  + 0x5c) + farg0;
        0.0f;
        if ((f32) fabsf(var_f30) >= 1.0f) {
            if (var_f30 > 0.0f) {
                var_f1 = (f32) floor(var_f30);
            } else {
                var_f1 = (f32) ceil(var_f30);
            }
            var_f30 -= var_f1;
            var_r30 += (s32) var_f1;
        }
        spC = var_f30;
        at10.sp10 = var_r30;
        at10.sp14 = spC;
        temp_r3 = *var_r29;
        sp8 = var_r30;
        (((SlotFn_fn_1_2AB054_1*)(*temp_r3))[7])(temp_r3, arg0, &at10.sp10);
        var_r29 = (void ***)((char*)(void ***)((char*)var_r29 + 4));
        goto loop_7;
    }
}
void fn_1_2AB184(void *arg0) {
    void ***temp_r31;
    void ***temp_r3;
    void ***var_r30;
    void **temp_r3_2;

    temp_r3 = *(void ****)((char*)(arg0)  + 0x38);
    var_r30 = temp_r3;
    temp_r31 = (void ***)((char *)temp_r3 + (*(u32 *)((char *)arg0 + 0x34) * 4));
loop_2:
    if (var_r30 != temp_r31) {
        temp_r3_2 = *var_r30;
        (((SlotFn_fn_1_2AB184_1*)(*temp_r3_2))[16])(temp_r3_2);
        var_r30 = (void ***)((char*)(void ***)((char*)var_r30 + 4));
        goto loop_2;
    }
}
void fn_1_2AB1E8(void *arg0, f32 farg0) {
    struct { s32 sp10; f32 sp14; } at10; // contiguous in retail, read through its address
    f32 spC;
    s32 sp8;
    f32 var_f1;
    f32 var_f30;
    s32 var_r30;
    void ***temp_r31;
    void ***temp_r4;
    void ***var_r29;
    void **temp_r3;

    temp_r4 = *(void ****)((char*)(arg0)  + 0x38);
    var_r29 = temp_r4;
    temp_r31 = temp_r4 + *(u32*)((char*)(arg0)  + 0x34);
loop_7:
    if (var_r29 != temp_r31) {
        var_r30 = *(u32*)((char*)(arg0)  + 0x58);
        var_f30 = *(f32*)((char*)(arg0)  + 0x5c) + farg0;
        0.0f;
        if ((f32) fabsf(var_f30) >= 1.0f) {
            if (var_f30 > 0.0f) {
                var_f1 = (f32) floor(var_f30);
            } else {
                var_f1 = (f32) ceil(var_f30);
            }
            var_f30 -= var_f1;
            var_r30 += (s32) var_f1;
        }
        spC = var_f30;
        at10.sp10 = var_r30;
        at10.sp14 = spC;
        temp_r3 = *var_r29;
        sp8 = var_r30;
        (((SlotFn_fn_1_2AB1E8_1*)(*temp_r3))[19])(temp_r3, &at10.sp10);
        var_r29 = (void ***)((char*)(void ***)((char*)var_r29 + 4));
        goto loop_7;
    }
}
void fn_1_2AB314(void *arg0, void *arg1, void *arg2) {
    struct { s32 sp8; f32 spC; } at8; // contiguous in retail, read through its address
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f26;
    f32 var_f29;
    f32 var_f2;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r4;
    s32 var_r29;
    void ***temp_r24;
    u8 temp_r3_3;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r31;
    void ***temp_r3_8;
    void ***var_r23;
    void ***var_r23_2;
    void **temp_r3_4;
    void ***temp_r24_2;
    void *temp_r3_2;
    void *temp_r3_7;
    void *temp_r4_2;

    temp_r4 = *(u32*)((char*)(arg1)  + 0x58);
    temp_r3 = *(u32*)((char*)(arg2)  + 0x0);
    if (temp_r4 > temp_r3) {
        var_r0 = 1;
    } else if (temp_r4 == temp_r3) {
        0.0f;
        var_r0 = *(f32*)((char*)(arg1)  + 0x5c) >= *(f32*)((char*)(arg2)  + 0x4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        *(u32*)((char*)(arg0)  + 0x0) = temp_r4;
        *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x5c);
        return;
    }
    if (*(u8*)((char*)(arg1)  + 0x14) != 0) {
        temp_r4_2 = *(void **)((char*)(arg1)  + 0x70);
        var_r29 = 0;
        var_f26 = (f32) (temp_r3 - temp_r4) + (*(f32*)((char*)(arg2)  + 0x4) - *(f32*)((char*)(arg1)  + 0x5c));
        if (temp_r4_2 != NULL) {
            fn_1_270E34(*(void **)((char *)temp_r4_2 + 0x14));
        }
        var_f29 =(((SlotFn_fn_1_2AB314_1*)(*(void**)((char*)(arg1) + 0)))[8])(arg1);
        do {
            temp_r3_2 = *(void **)((char*)(arg1)  + 0x70);
            if ((temp_r3_2 != NULL) && ((u32) *(u32*)((char*)(arg1)  + 0x74) != 0U)) {
                fn_1_271294(*(void **)((char *)temp_r3_2 + 0x14), *(void **)((char *)arg1 + 0x74));
            }(((SlotFn_fn_1_2AB314_2*)(*(void**)((char*)(arg1) + 0)))[11])(arg1, var_f26);
loop_15:
            var_f29 *= 0.5f;(((SlotFn_fn_1_2AB314_3*)(*(void**)((char*)(arg1) + 0)))[9])(arg1, var_f29);
            fn_1_2AAF54(arg1, var_f26);
            fn_1_2AB054(arg1, var_f26);
            fn_1_2AB184(arg1);
            temp_r3_3 =(((SlotFn_fn_1_2AB314_4*)(*(void**)((char*)(arg1) + 0)))[10])(arg1, 0);
            var_r31 = 0;
            if ((temp_r3_3 != 0) && (var_f26 > 0.00001f) && (var_r29 < 0x1E)) {
                var_r31 = 1;
            }
            if (var_r31 == 1) {
                var_r23 = *(void ****)((char*)(arg1)  + 0x38);
                temp_r24 = (void ***)((char *)var_r23 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_22:
                if (var_r23 != temp_r24) {
                    temp_r3_4 = *var_r23;
                    (((SlotFn_fn_1_2AB314_6*)(*temp_r3_4))[14])(temp_r3_4);
                    var_r23 = (void ***)((char*)(void ***)((char*)var_r23 + 4));
                    goto loop_22;
                }
                var_f26 *= 0.5f;
                if (var_f26 < 0.00001f) {
                    var_f26 = 0.00001f;
                }
                var_r29 += 1;
            }
            if (var_r31 == 1) {
                goto loop_15;
            }
            if (temp_r3_3 != 0) {(((SlotFn_fn_1_2AB314_5*)(*(void**)((char*)(arg1) + 0)))[10])(arg1, 0);
                fn_1_26A1E0(*(void**)((char*)(*(void**)((char*)(arg1) + 0x70)) + 0x14), *(void**)((char*)(arg1)  + 0x78));
            }
            fn_1_2AB1E8(arg1, var_f26);
            *(f32*)((char*)(arg1)  + 0x5c) = (f32) (*(f32*)((char*)(arg1)  + 0x5c) + var_f26);
            temp_f1 = *(f32*)((char*)(arg1)  + 0x5c);
            0.0f;
            if ((f32) fabsf(temp_f1) >= 1.0f) {
                if (temp_f1 > 0.0f) {
                    var_f2 = (f32)floor(temp_f1);
                } else {
                    var_f2 = (f32)ceil(temp_f1);
                }
                *(f32*)((char*)(arg1)  + 0x5c) = (f32) (*(f32*)((char*)(arg1)  + 0x5c) - var_f2);
                *(u32*)((char*)(arg1)  + 0x58) = (s32) (*(char**)((char*)(arg1)  + 0x58) + (s32) var_f2);
            }
            temp_r3_5 = *(s32 *)((char *)arg2 + 0x0);
            temp_f1_2 = *(f32*)((char*)(arg2)  + 0x4);
            temp_f0 = (f32) (temp_r3_5 - *(s32*)((char*)(arg1)  + 0x58)) + (temp_f1_2 - *(f32*)((char*)(arg1)  + 0x5c));
            var_f26 = temp_f0;
            if (temp_f0 < 0.00001f) {
                *(u32*)((char*)(arg1)  + 0x58) = temp_r3_5;
                *(f32*)((char*)(arg1)  + 0x5c) = temp_f1_2;
            }
            temp_r3_6 = *(u32*)((char*)(arg1)  + 0x58);
            temp_r0 = *(u32*)((char*)(arg2)  + 0x0);
            if (temp_r3_6 < temp_r0) {
                var_r0_2 = 1;
            } else if (temp_r3_6 == temp_r0) {
                var_r0_2 = *(f32*)((char*)(arg1)  + 0x5c) < *(f32*)((char*)(arg2)  + 0x4);
            } else {
                var_r0_2 = 0;
            }
        } while (var_r0_2 != 0);
        temp_r3_7 = *(void **)((char*)(arg1)  + 0x70);
        if ((temp_r3_7 != NULL) && ((u32) *(u32*)((char*)(arg1)  + 0x78) != 0U)) {
            fn_1_270EF8(*(void **)((char *)temp_r3_7 + 0x14), *(void **)((char *)arg1 + 0x78));
        }
    } else {
        temp_r3_8 = *(void ****)((char*)(arg1)  + 0x38);
        var_r23_2 = temp_r3_8;
        temp_r24_2 = (void ***)((char *)temp_r3_8 + (*(u32 *)((char *)arg1 + 0x34) * 4));
loop_47:
        if (var_r23_2 != temp_r24_2) {
            at8.sp8 = *(u32*)((char*)(arg2)  + 0x0);
            at8.spC = *(f32*)((char*)(arg2)  + 0x4);
            fn_1_288BC0((void **)(*var_r23_2), &at8.sp8);
            var_r23_2 = (void ***)((char*)(void ***)((char*)var_r23_2 + 4));
            goto loop_47;
        }
        *(u32*)((char*)(arg1)  + 0x58) = (s32) *(void**)((char*)(arg2)  + 0x0);
        *(f32*)((char*)(arg1)  + 0x5c) = (f32) *(f32*)((char*)(arg2)  + 0x4);
    }
    *(s32 *)((char *)arg0 + 0x0) = *(s32 *)((char *)arg1 + 0x58);
    *(f32*)((char*)(arg0)  + 0x4) = (f32) *(f32*)((char*)(arg1)  + 0x5c);
}
void fn_1_2AB768(void *arg0) {
    struct { s32 sp8; s32 spC; } at8; // contiguous in retail, read through its address
    void ***temp_r31;
    void ***temp_r3;
    void ***var_r30;
    void **temp_r3_2;

    temp_r3 = *(void ****)((char*)(arg0)  + 0x50);
    var_r30 = temp_r3;
    temp_r31 = (void ***)((char *)temp_r3 + (*(u32 *)((char *)arg0 + 0x4C) * 4));
loop_2:
    if (var_r30 != temp_r31) {
        at8.sp8 = *(u32*)((char*)(arg0)  + 0x58);
        at8.spC = *(u32*)((char*)(arg0)  + 0x5c);
        temp_r3_2 = *var_r30;
        (((SlotFn_fn_1_2AB768_1*)(*temp_r3_2))[8])(temp_r3_2, arg0, &at8.sp8);
        var_r30 = (void ***)((char*)(void ***)((char*)var_r30 + 4));
        goto loop_2;
    }
}
s32 fn_1_2AB7F0(void *arg0) {
    return *(s32 *)((char *)arg0 + 0x34) + *(s32 *)((char *)arg0 + 0x40) + *(s32 *)((char *)arg0 + 0x4C);
}
s32 fn_1_2AB808(void *arg0, s32 arg1, void*arg2) {
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;

    temp_r0 = *(u32*)((char*)(arg0)  + 0x34);
    if (arg1 < temp_r0) {
        return *(s32 *)((char *)(*(void **)((char *)arg0 + 0x38)) + arg1 * 4);
    }
    temp_r5 = *(u32*)((char*)(arg0)  + 0x40);
    temp_r4_2 = arg1 - temp_r0;
    if (temp_r4_2 < temp_r5) {
        return *(s32 *)((char *)(*(void **)((char *)arg0 + 0x44)) + temp_r4_2 * 4);
    }
    temp_r4 = temp_r4_2 - temp_r5;
    if (temp_r4 < (s32) *(u32*)((char*)(arg0)  + 0x4c)) {
        return *(s32 *)((char *)(*(void **)((char *)arg0 + 0x50)) + temp_r4 * 4);
    }
    return 0;
}
s32 fn_1_2AB86C(void*arg0, void*arg1, s32 arg2, s32 arg3) {
    if (arg3 == 1) {
        switch (arg2) {                             /* irregular */
        case 0:
            fn_1_2AA9E8(arg0, arg1);
            break;
        case 1:
            fn_1_2AA754(arg0, arg1);
            break;
        case 2:
            fn_1_2AA7FC(arg0, arg1);
            break;
        }
    }
    return 0;
}
void fn_1_2AB8CC(void *arg0, void*arg1, u8 arg2) {
    void *temp_r3;

    temp_r3 = *(void **)((char*)(arg0)  + 0x70);
    if (temp_r3 != NULL) {
        if (arg2 == 1) {
            fn_1_270A18(*(void**)((char*)(temp_r3)  + 0x14), arg1);
            return;
        }
        fn_1_270648(*(void**)((char*)(temp_r3)  + 0x14), arg1);
    }
}

}
