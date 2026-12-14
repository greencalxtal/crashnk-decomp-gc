// REL unit .text 0x2AB924..0x2ABEC8 (carved from auto/tu_2ab924):
// accessors fn_1_2AB924/fn_1_2AB95C; merge driver
// fn_1_2AB974 (fn_1_2ABB00 alloc, fn_1_2ABB94 merge with
// frame scratch, fn_80006B40 free); dtor fn_1_2ABA84;
// rotate fn_1_2ABE4C.  EQUIVALENT, not matching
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

extern f32 lbl_1_data_38158;
extern s32 lbl_80297540;


extern "C" {
f32 fn_1_2AB924(void *arg0);
void fn_1_2AB95C(void *arg0, f32 farg0);
void fn_1_2AB974(s32 *arg0, s32 *arg1, s32 *arg2);
void * fn_1_2ABA84(void *arg0, s16 arg1);
void fn_1_2ABB00(s32 * *arg0, s32 arg1);
s32 * fn_1_2ABB94(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4, s32 * *arg5, s32 * *arg6);
void fn_1_2ABE4C(s32 *arg0, s32 *arg1, s32 *arg2);
f32 fn_1_27B1F8(void* p);
void fn_80006B40(void* p);
s32 * fn_80006B8C(s32, void*);
void fn_80006E00(void* p);

f32 fn_1_2AB924(void *arg0) {
    if ((u32) *(u32*)((char*)(arg0)  + 0x70) != 0U) {
        return fn_1_27B1F8(*(void **)((char *)arg0 + 0x70));
    }
    return 0.0f;
}
void fn_1_2AB95C(void *arg0, f32 farg0) {
    void *temp_r3;

    temp_r3 = *(void **)((char*)(arg0)  + 0x70);
    if (temp_r3 != NULL) {
        *(f32*)((char*)(*(void**)((char*)(temp_r3) + 0x14)) + 0x18) = farg0;
    }
}
void fn_1_2AB974(s32 *arg0, s32 *arg1, s32 *arg2) {
    f32 _cspbuf32[29];
    s32 sp3C;
    s32 sp38;
    s32 spC;
    s32 sp8;
    s32 *temp_r10;
    s32 *temp_r4_2;
    s32 *var_r3;
    s32 temp_r0;
    s32 temp_r4;
    u32 var_ctr;

    var_r3 = &spC;
    temp_r4 = (s32) (arg1 - arg0) / 4;
    spC = temp_r4;
    temp_r0 = (s32) (arg2 - arg1) / 4;
    sp8 = temp_r0;
    if (temp_r0 < temp_r4) {
        var_r3 = &sp8;
    }
    fn_1_2ABB00((s32 **)((char *)_cspbuf32), *var_r3);
    sp38 = *(s32 *)((char *)_cspbuf32 + 4);
    temp_r10 = (s32 *)((char *)(*(s32 **)((char *)_cspbuf32 + 0)) + *(s32 *)((char *)_cspbuf32 + 4) * 4);
    *(void **)((char *)_cspbuf32 + 48) = *(void **)((char *)_cspbuf32 + 0);
    sp3C = 0;
    *(void **)((char *)_cspbuf32 + 8) = temp_r10;
    *( void* *)((char*)_cspbuf32 + 12) = &sp38;
    *(void **)((char *)_cspbuf32 + 16) = temp_r10;
    *( void* *)((char*)_cspbuf32 + 20) = &sp38;
    *(void **)((char *)_cspbuf32 + 24) = *(void **)((char *)_cspbuf32 + 0);
    *( void* *)((char*)_cspbuf32 + 28) = &sp38;
    *(void **)((char *)_cspbuf32 + 32) = *(void **)((char *)_cspbuf32 + 0);
    *( void* *)((char*)_cspbuf32 + 36) = &sp38;
    fn_1_2ABB94(arg0, arg1, arg2, spC, sp8, (s32 **)((char *)_cspbuf32 + 32), (s32 **)((char *)_cspbuf32 + 16));
    temp_r4_2 = (s32 *)((char *)(*(s32 **)((char *)_cspbuf32 + 48)) + sp3C * 4);
    var_ctr = (((u32)temp_r4_2 + 3) - (u32)*(s32 **)((char *)_cspbuf32 + 48)) >> 2;
    if (*(s32 **)((char *)_cspbuf32 + 48) < temp_r4_2) {
        do {
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_80006B40(*(void **)((char *)_cspbuf32 + 48));
}
void * fn_1_2ABA84(void *arg0, s16 arg1) {
    u32 temp_r3;
    u32 temp_r4;
    u32 var_ctr;

    if (arg0 != NULL) {
        temp_r3 = *(u32*)((char*)(arg0)  + 0x8);
        temp_r4 = temp_r3 + (*(u32*)((char*)(arg0)  + 0x4) * 4);
        var_ctr = (u32) ((temp_r4 + 3) - temp_r3) >> 2U;
        if (temp_r3 < temp_r4) {
            do {
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        fn_80006B40((void *)(u32)temp_r3);
        if (arg1 > 0) {
            fn_80006E00((void*)(arg0));
        }
    }
    return arg0;
}
void fn_1_2ABB00(s32 * *arg0, s32 arg1) {
    s32 *var_r3;
    s32 var_r29;
    s32 var_r30;

    var_r29 = arg1;
    var_r3 = NULL;
    var_r30 = lbl_1_data_38158;
loop_4:
    if (var_r29 > 0) {
        var_r3 = fn_80006B8C(var_r29 * 4, &lbl_80297540);
        if (var_r3 != NULL) {
            var_r30 = var_r29;
        } else {
            var_r29 = (s32) (((u32) var_r29 >> 0x1FU) + var_r29) >> 1;
            goto loop_4;
        }
    }
    *(void**)((char*)(arg0)  + 0x0) = var_r3;
    *(u32*)((char*)(arg0)  + 0x4) = var_r30;
}
s32 * fn_1_2ABB94(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4, s32 * *arg5, s32 * *arg6) {
    s32 *temp_r4;
    s32 *temp_r4_2;
    s32 *temp_r7;
    s32 *temp_r7_2;
    s32 *temp_r7_3;
    s32 *var_r10;
    s32 *var_r10_2;
    s32 *var_r3;
    s32 *var_r4;
    s32 *var_r5;
    s32 *var_r6;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    void *temp_r1;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;

    var_r4 = arg1;
    var_r5 = arg2;
    char frameBuf[0xA0];
    temp_r1 = frameBuf;
    temp_r0 = (s32) (*(u32*)((char*)(arg6)  + 0x0) - *(u32*)((char*)(arg5)  + 0x0)) / 4;
    if ((arg3 <= arg4) && (arg3 <= temp_r0)) {
        var_r10 = arg0;
        *(s32 **)((char *)temp_r1 + 0x58) = *(s32 **)((char *)arg5 + 0x0);
        *(void **)((char *)temp_r1 + 0x5C) = *(void **)((char *)arg5 + 0x4);
loop_9:
        if (var_r10 != var_r4) {
            temp_r6 = *(void **)((char*)(temp_r1)  + 0x5c);
            temp_r7 = *(s32 **)((char*)(temp_r1)  + 0x58);
            *(void**)((char*)(temp_r1)  + 0x18) = temp_r7;
            *(void**)((char*)(temp_r1)  + 0x1c) = temp_r6;
            if ((s32) ((s32) (temp_r7 - *(void**)((char*)(temp_r6)  + 0x8)) / 4) < (s32) *(u32*)((char*)(temp_r6)  + 0x4)) {
                *temp_r7 = *var_r10;
            } else {
                if (temp_r7 != NULL) {
                    *(void**)((char*)(temp_r1)  + 0x8c) = temp_r1;
                    *temp_r7 = *var_r10;
                }
                temp_r6_2 = *(void **)((char*)(temp_r1)  + 0x1c);
                *(s32 *)((char *)temp_r6_2 + 0x4) = *(s32 *)((char *)temp_r6_2 + 0x4) + 1;
            }
            var_r10 = (s32 *)((char*)(s32 *)((char*)var_r10 + 4));
            *(s32 **)((char *)temp_r1 + 0x58) = (s32 *)((char *)(*(s32 **)((char *)temp_r1 + 0x58)) + 4);
            goto loop_9;
        }
        var_r6 = arg0;
        *(s32 **)((char *)arg6 + 0x0) = *(s32 **)((char *)temp_r1 + 0x58);
        *(void **)((char *)arg6 + 0x4) = *(void **)((char *)temp_r1 + 0x5C);
loop_12:
        if (var_r4 < var_r5) {
            temp_r0_2 = *var_r4;
            var_r4 = (s32 *)((char*)(s32 *)((char*)var_r4 + 4));
            *var_r6 = temp_r0_2;
            var_r6 = (s32 *)((char*)(s32 *)((char*)var_r6 + 4));
            goto loop_12;
        }
        *(s32 **)((char *)temp_r1 + 0x48) = *(s32 **)((char *)arg6 + 0x0);
        *(void **)((char *)temp_r1 + 0x4C) = *(void **)((char *)arg6 + 0x4);
        *(s32 **)((char *)temp_r1 + 0x50) = *(s32 **)((char *)arg5 + 0x0);
        *(void **)((char *)temp_r1 + 0x54) = *(void **)((char *)arg5 + 0x4);
loop_15:
        if (*(s32 **)((char *)temp_r1 + 0x48) != *(s32 **)((char *)temp_r1 + 0x50)) {
            temp_r4 = *(s32 **)((char*)(temp_r1)  + 0x48);
            temp_r4_2 = (s32 *)((char*)temp_r4 - 4);
            *(void**)((char*)(temp_r1)  + 0x48) = temp_r4_2;
            *(void**)((char*)(temp_r1)  + 0x28) = temp_r4_2;
            *(void **)((char *)temp_r1 + 0x2C) = *(void **)((char *)temp_r1 + 0x4C);
            var_r5 = (s32 *)((char*)(s32 *)((char*)var_r5 - 4));
            *(u32*)((char*)(var_r5)  - 0x4) = (s32) *(u32*)((char*)(temp_r4)  - 0x4);
            goto loop_15;
        }
        return var_r5;
    }
    if (arg4 <= temp_r0) {
        var_r10_2 = var_r4;
        *(s32 **)((char *)temp_r1 + 0x40) = *(s32 **)((char *)arg5 + 0x0);
        *(void **)((char *)temp_r1 + 0x44) = *(void **)((char *)arg5 + 0x4);
loop_25:
        if (var_r10_2 != var_r5) {
            temp_r6_3 = *(void **)((char*)(temp_r1)  + 0x44);
            temp_r7_2 = *(s32 **)((char*)(temp_r1)  + 0x40);
            *(void**)((char*)(temp_r1)  + 0x10) = temp_r7_2;
            *(void**)((char*)(temp_r1)  + 0x14) = temp_r6_3;
            if ((s32) ((s32) (temp_r7_2 - *(void**)((char*)(temp_r6_3)  + 0x8)) / 4) < (s32) *(u32*)((char*)(temp_r6_3)  + 0x4)) {
                *temp_r7_2 = *var_r10_2;
            } else {
                if (temp_r7_2 != NULL) {
                    *(void**)((char*)(temp_r1)  + 0x74) = temp_r1;
                    *temp_r7_2 = *var_r10_2;
                }
                temp_r6_4 = *(void **)((char*)(temp_r1)  + 0x14);
                *(s32 *)((char *)temp_r6_4 + 0x4) = *(s32 *)((char *)temp_r6_4 + 0x4) + 1;
            }
            var_r10_2 = (s32 *)((char*)(s32 *)((char*)var_r10_2 + 4));
            *(s32 **)((char *)temp_r1 + 0x40) = (s32 *)((char *)(*(s32 **)((char *)temp_r1 + 0x40)) + 4);
            goto loop_25;
        }
        *(u32*)((char*)(arg6)  + 0x0) = *(u32*)((char*)(temp_r1)  + 0x40);
        *(void **)((char *)arg6 + 0x4) = *(void **)((char *)temp_r1 + 0x44);
loop_28:
        if (var_r4 > arg0) {
            temp_r0_3 = *(u32*)((char*)(var_r4)  - 0x4);
            var_r4 = (s32 *)((char*)(s32 *)((char*)var_r4 - 4));
            var_r5 = (s32 *)((char*)(s32 *)((char*)var_r5 - 4));
            *(u32*)((char*)(var_r5)  - 0x4) = temp_r0_3;
            goto loop_28;
        }
        var_r3 = arg0;
        *(s32 **)((char *)temp_r1 + 0x30) = *(s32 **)((char *)arg6 + 0x0);
        *(void **)((char *)temp_r1 + 0x34) = *(void **)((char *)arg6 + 0x4);
        *(s32 **)((char *)temp_r1 + 0x38) = *(s32 **)((char *)arg5 + 0x0);
        *(void **)((char *)temp_r1 + 0x3C) = *(void **)((char *)arg5 + 0x4);
loop_31:
        temp_r7_3 = *(s32 **)((char*)(temp_r1)  + 0x38);
        if (temp_r7_3 != *(s32 **)((char *)temp_r1 + 0x30)) {
            *(void**)((char*)(temp_r1)  + 0x20) = temp_r7_3;
            *var_r3 = *temp_r7_3;
            var_r3 = (s32 *)((char*)(s32 *)((char*)var_r3 + 4));
            *(void **)((char *)temp_r1 + 0x24) = *(void **)((char *)temp_r1 + 0x3C);
            *(s32 **)((char *)temp_r1 + 0x38) = (s32 *)((char *)(*(s32 **)((char *)temp_r1 + 0x38)) + 4);
            goto loop_31;
        }
        return var_r3;
    }
    *(u8 *)((char *)temp_r1 + 0xC) = *(u8 *)((char *)temp_r1 + 0x8);
    fn_1_2ABE4C(arg0, var_r3, temp_r7_3);
    return &arg0[arg4];
}
void fn_1_2ABE4C(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 *var_r3;
    s32 *var_r4;
    s32 *var_r7;
    s32 temp_r6;

    var_r3 = arg0;
    var_r4 = arg1;
    var_r7 = var_r4;
loop_1:
    temp_r6 = *var_r3;
    *var_r3 = *var_r7;
    var_r3 = (s32 *)((char*)(s32 *)((char*)var_r3 + 4));
    *var_r7 = temp_r6;
    if (var_r3 != var_r4) {
        var_r7 = (s32 *)((char*)(s32 *)((char*)var_r7 + 4));
        if (var_r7 == arg2) {
            var_r7 = var_r4;
        }
        goto loop_1;
    }
    var_r7 = (s32 *)((char*)(s32 *)((char*)var_r7 + 4));
    if (var_r7 != arg2) {
        var_r4 = var_r7;
        goto loop_1;
    }
}

}
