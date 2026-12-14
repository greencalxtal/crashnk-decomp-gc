// REL unit .text 0x2A85A8..0x2A88B0 (carved from auto/tu_2a85a8):
// zero-init fn_1_2A85A8; dtor fn_1_2A85C8 (fn_1_236D24 frees
// at +0x14/+8, fn_1_236F64(arg0,0x1C,0xD)); union-find
// fn_1_2A8670/fn_1_2A8718 over the s32 array at arg0+8;
// index accessors fn_1_2A8880/8890/88A0.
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



extern "C" {
void fn_1_2A85A8(void *arg0);
void * fn_1_2A85C8(void *arg0, s16 arg1);
s32 fn_1_2A8670(void *arg0, void*arg1, s32 arg2);
s32 fn_1_2A8718(void *arg0, s32 arg1);
s32 * fn_1_2A8880(void *arg0, s32 arg1);
s32 * fn_1_2A8890(void *arg0, s32 arg1);
s32 * fn_1_2A88A0(void *arg0, s32 arg1);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
s32 *fn_1_2A88B0(void *p);

void fn_1_2A85A8(void *arg0) {
    *(u32*)((char*)(arg0)  + 0x0) = 0;
    *(u32*)((char*)(arg0)  + 0x4) = 0;
    *(u32*)((char*)(arg0)  + 0x8) = 0;
    *(u32*)((char*)(arg0)  + 0xc) = 0;
    *(u32*)((char*)(arg0)  + 0x10) = 0;
    *(u32*)((char*)(arg0)  + 0x14) = 0;
}
void * fn_1_2A85C8(void *arg0, s16 arg1) {
    s32 temp_cr0_eq;

    if (arg0 != NULL) {
        if ((((void *)((char*)arg0 + 0xC)) != 0) && (((void *)((char*)arg0 + 0xC)) != 0) && (((void *)((char*)arg0 + 0xC)) != 0) && (((void *)((char*)arg0 + 0xC)) != 0) && ((u32) *(u32*)((char*)(arg0)  + 0x14) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x14));
        }
        temp_cr0_eq = arg0 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0) && (temp_cr0_eq == 0) && (temp_cr0_eq == 0) && ((u32) *(u32*)((char*)(arg0)  + 0x8) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x8));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0, 0x1C, 0xD);
        }
    }
    return arg0;
}
s32 fn_1_2A8670(void *arg0, void*arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r3;

    temp_r31 = fn_1_2A8718(arg0, (s32)(u32)arg1);
    var_r3 = fn_1_2A8718(arg0, arg2);
    if (temp_r31 != var_r3) {
        temp_r5 = *(u32*)((char*)(arg0)  + 0x8);
        temp_r7 = temp_r31 * 4;
        temp_r6 = var_r3 * 4;
        temp_r4 = *(s32 *)((char *)(u32)temp_r5 + temp_r7);
        temp_r0 = *(s32 *)((char *)(u32)temp_r5 + temp_r6);
        if (temp_r4 <= temp_r0) {
            *(s32 *)((char *)(u32)temp_r5 + temp_r7) = temp_r4 + temp_r0;
            *(s32 *)((char *)(*(void **)((char *)arg0 + 0x8)) + temp_r6) = temp_r31;
        } else {
            *(s32 *)((char *)(u32)temp_r5 + temp_r6) = temp_r0 + temp_r4;
            *(s32 *)((char *)(*(void **)((char *)arg0 + 0x8)) + temp_r7) = var_r3;
        }
    }
    if (temp_r31 < var_r3) {
        var_r3 = temp_r31;
    }
    return var_r3;
}
s32 fn_1_2A8718(void *arg0, s32 arg1) {
    s32 *temp_r22;
    s32 temp_r0;
    s32 temp_r20;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r31;
    s32 var_r21;

    temp_r30 = arg1 * 4;
    temp_r29 = *(u32*)((char*)(arg0)  + 0x8);
    var_r21 = *(s32 *)((char *)(u32)temp_r29 + temp_r30);
    if (var_r21 >= 0) {
        temp_r31 = var_r21 * 4;
        temp_r0 = *(s32 *)((char *)(u32)temp_r29 + temp_r31);
        if (temp_r0 >= 0) {
            temp_r25 = temp_r0 * 4;
            var_r21 = *(s32 *)((char *)(u32)temp_r29 + temp_r25);
            if (var_r21 >= 0) {
                temp_r24 = var_r21 * 4;
                if ((s32) *(fn_1_2A88B0(arg0) + temp_r24) >= 0) {
                    temp_r26 = *(u32*)((char*)(arg0)  + 0x8);
                    var_r21 = *(s32 *)((char *)(u32)temp_r26 + temp_r24);
                    if ((s32) *fn_1_2A88A0(arg0, var_r21) >= 0) {
                        temp_r27 = *fn_1_2A88B0(arg0);
                        temp_r23 = var_r21 * 4;
                        var_r21 = *(s32 *)((char *)fn_1_2A88B0(arg0) + temp_r23);
                        if ((s32) *fn_1_2A8890(arg0, var_r21) >= 0) {
                            temp_r22 = fn_1_2A88A0(arg0, var_r21);
                            temp_r20 = *fn_1_2A88A0(arg0, var_r21);
                            if ((s32) *fn_1_2A8880(arg0, temp_r20) >= 0) {
                                var_r21 = fn_1_2A8718(arg0, *fn_1_2A8880(arg0, temp_r20));
                                *fn_1_2A8880(arg0, temp_r20) = var_r21;
                            } else {
                                var_r21 = temp_r20;
                            }
                            *temp_r22 = var_r21;
                        }
                        *(s32 *)((char *)(u32)temp_r27 + temp_r23) = var_r21;
                    }
                    *(s32 *)((char *)(u32)temp_r26 + temp_r24) = var_r21;
                }
                *(s32 *)((char *)(u32)temp_r29 + temp_r25) = var_r21;
            } else {
                var_r21 = temp_r0;
            }
            *(s32 *)((char *)(u32)temp_r29 + temp_r31) = var_r21;
        }
        *(s32 *)((char *)(u32)temp_r29 + temp_r30) = var_r21;
        return var_r21;
    }
    return arg1;
}
s32 * fn_1_2A8880(void *arg0, s32 arg1) {
    return (s32 *)((char *)(*(void **)((char *)arg0 + 0x8)) + arg1 * 4);
}
s32 * fn_1_2A8890(void *arg0, s32 arg1) {
    return (s32 *)((char *)(*(void **)((char *)arg0 + 0x8)) + arg1 * 4);
}
s32 * fn_1_2A88A0(void *arg0, s32 arg1) {
    return (s32 *)((char *)(*(void **)((char *)arg0 + 0x8)) + arg1 * 4);
}

}
