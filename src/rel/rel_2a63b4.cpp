// REL unit .text 0x2A63B4..0x2A6B1C (carved from auto/tu_2a63b4):
// fn_1_2A63B4 erase-range over the 0x30-byte entries (inline
// 0x58/0x28 struct copies via structCopy); fn_1_2A65BC insert
// (length_error guard, fn_1_236CD0 growth, fn_1_2396A0 copies);
// fn_1_2A6AB0 clears the count at arg0+4.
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
static inline void structCopy(void *dst, void *src, s32 n) { s32 i; for (i = 0; i < n; i += 4) { *(u32 *)((char *)dst + i) = *(u32 *)((char *)src + i); } }

extern char lbl_1_data_35558;
extern char lbl_1_rodata_1BF7C;
extern char lbl_1_rodata_1BF98;
extern char lbl_1_data_35568;
extern "C" {
extern char lbl_1_data_35578;


extern "C" {
void * fn_1_2A63B4(void *arg0, void *arg1, void *arg2);
void fn_1_2A65BC(void *arg0, void *arg1, u32 arg2, void *arg3);
void fn_1_2A6AB0(void *arg0);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_2396A0(void* dst, void* src, s32 size);
void* fn_1_2588C4(void* arg0_, s16 arg1);
void fn_1_258AA8(void** out, void* buf);
s32 fn_1_2A6354(void *, s32);
void* fn_80006D70(u32 size);
void fn_800081C4(const char *str, void *exc, void *fn);
unsigned long strlen(const char *str);
char *strcpy(char *dst, const char *src);

void * fn_1_2A63B4(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 var_ctr;
    s32 temp_r11;
    u32 temp_r6;
    u32 temp_r7;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r7;
    void *temp_r8_3;
    void *var_r10;
    void *var_r9;

    if (arg1 == arg2) {
        return arg1;
    }
    temp_r6 = (u32)*(void **)((char *)arg0 + 0x8) + (*(u32 *)((char *)arg0 + 0x4) * 0x30);
    temp_r11 = (s32)(temp_r6 - (u32)arg2) / 48;
    if (temp_r11 != 0) {
        var_r9 = arg2;
        temp_r7 = (temp_r6 + 0x2F - (u32)var_r9);
        var_r7 = temp_r7 / 48U;
        var_r10 = arg1;
        if ((u32)var_r9 < temp_r6) {
            temp_r0 = temp_r7 / 96;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    structCopy(var_r10, var_r9, 0x58);
                    temp_r8 = *(u32*)((char*)(var_r9)  + 0x58);
                    temp_r0_2 = *(u32*)((char*)(var_r9)  + 0x5c);
                    var_r9 = (void *)((char*)(void *)((char*)var_r9 + 0x60));
                    *(u32*)((char*)(var_r10)  + 0x58) = temp_r8;
                    *(u32*)((char*)(var_r10)  + 0x5c) = temp_r0_2;
                    var_r10 = (void *)((char*)(void *)((char*)var_r10 + 0x60));
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r7 &= 1;
                if (var_r7 != 0) {
                    goto block_7;
                }
            } else {
block_7:
                var_ctr_2 = var_r7;
                do {
                    structCopy(var_r10, var_r9, 0x28);
                    temp_r8_2 = *(u32*)((char*)(var_r9)  + 0x28);
                    temp_r0_3 = *(u32*)((char*)(var_r9)  + 0x2c);
                    var_r9 = (void *)((char*)(void *)((char*)var_r9 + 0x30));
                    *(u32*)((char*)(var_r10)  + 0x28) = temp_r8_2;
                    *(u32*)((char*)(var_r10)  + 0x2c) = temp_r0_3;
                    var_r10 = (void *)((char*)(void *)((char*)var_r10 + 0x30));
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
    }
    temp_r8_3 = (void *)((char*)arg1 + (temp_r11 * 0x30));
    var_ctr_3 = (temp_r6 + 0x2F - (u32)temp_r8_3) / 48U;
    if ((u32)temp_r8_3 < temp_r6) {
        do {
            var_ctr_3 -= 1;
        } while (var_ctr_3 != 0);
    }
    *(u32 *)((char *)arg0 + 0x4) = *(u32 *)((char *)arg0 + 0x4) - ((s32)((u32)arg2 - (u32)arg1) / 48);
    return arg1;
}
void fn_1_2A65BC(void *arg0, void *arg1, u32 arg2, void *arg3) {
    s32 temp_r0;
    s32 temp_r25;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u32 temp_r24;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_4;
    u32 temp_r3_7;
    u32 temp_r3_9;
    u32 temp_r4;
    u32 var_r0;
    u32 var_r22_2;
    u32 var_r28;
    u32 var_r5;
    void *temp_r1;
    void *temp_r22;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_8;
    void *var_r22;
    void *var_r22_3;
    void *var_r23;
    void *var_r23_2;
    void *var_r24;
    void *var_r25;
    void *var_r29;
    void *var_r30;
    void *var_r4;
    void *var_r4_2;

    char frameBuf[0xE0];
    temp_r1 = frameBuf;
    var_r28 = arg2;
    var_r29 = arg3;
    if (var_r28 != 0) {
        if ((var_r28 > 0x05555555U) || ((u32) *(u32*)((char*)(arg0)  + 0x4) > (u32) (0x05555555 - var_r28))) {
            temp_r22 = (void *)((char*)temp_r1 + 0x14);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35578;
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35568;
            fn_1_258AA8((void **)((char *)temp_r22 + 4), fn_80006D70((u32)strlen(&lbl_1_rodata_1BF7C) + 1));
            strcpy(*(char **)((char *)temp_r22 + 4), &lbl_1_rodata_1BF7C);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35558;
            fn_800081C4(&lbl_1_rodata_1BF98, temp_r22, (void *)fn_1_2588C4);
        }
        temp_r3 = *(u32*)((char*)(arg0)  + 0x4);
        temp_r4 = temp_r3 + var_r28;
        if (temp_r4 <= (u32) *(u32*)((char*)(arg0)  + 0x0)) {
            var_r30 = (void *)((char *)(*(void **)((char *)arg0 + 0x8)) + temp_r3 * 0x30);
            temp_r24 = (u32)((u32)var_r30 - (u32)arg1) / 48;
            if (var_r28 > temp_r24) {
                var_r25 = var_r30;
loop_11:
                if (var_r28 > temp_r24) {
                    if (var_r25 != NULL) {
                        *(void**)((char*)(temp_r1)  + 0xac) = temp_r1;
                        fn_1_2396A0(var_r25, var_r29, 0x30);
                    }
                    var_r25 = (void *)((char*)(void *)((char*)var_r25 + 0x30));
                    var_r28 -= 1;
                    *(u32*)((char*)(arg0)  + 0x4) = (u32) (*(char**)((char*)(arg0)  + 0x4) + 1);
                    goto loop_11;
                }
                var_r24 = arg1;
loop_17:
                if (var_r24 < var_r30) {
                    if (var_r25 != NULL) {
                        *(void**)((char*)(temp_r1)  + 0x94) = temp_r1;
                        fn_1_2396A0(var_r25, var_r24, 0x30);
                    }
                    var_r24 = (void *)((char*)(void *)((char*)var_r24 + 0x30));
                    var_r25 = (void *)((char*)(void *)((char*)var_r25 + 0x30));
                    *(u32*)((char*)(arg0)  + 0x4) = (u32) (*(char**)((char*)(arg0)  + 0x4) + 1);
                    goto loop_17;
                }
            } else {
                temp_r25 = var_r28 * 0x30;
                var_r22 = var_r30;
                var_r23 = (void *)((char *)var_r30 - temp_r25);
loop_24:
                if (var_r23 < var_r30) {
                    if (var_r22 != NULL) {
                        *(void**)((char*)(temp_r1)  + 0x7c) = temp_r1;
                        fn_1_2396A0(var_r22, var_r23, 0x30);
                    }
                    var_r23 = (void *)((char*)(void *)((char*)var_r23 + 0x30));
                    var_r22 = (void *)((char*)(void *)((char*)var_r22 + 0x30));
                    *(u32*)((char*)(arg0)  + 0x4) = (u32) (*(char**)((char*)(arg0)  + 0x4) + 1);
                    goto loop_24;
                }
                temp_r3_2 = (temp_r24 - var_r28) * 0x30;
                if ((((u32)var_r30 - (u32)temp_r3_2) <= (u32)var_r29) && ((u32)var_r29 < (u32)var_r30)) {
                    var_r29 = (void *)((char *)var_r29 + temp_r25);
                }
                var_r4 = (void *)((char*)arg1 + temp_r3_2);
loop_30:
                if (var_r4 > arg1) {
                    structCopy(var_r30, var_r4, 0x28);
                    temp_r3_3 = *(u32*)((char*)(var_r4)  - 0x8);
                    temp_r0 = *(u32*)((char*)(var_r4)  - 0x4);
                    var_r4 = (void *)((char*)(void *)((char*)var_r4 - 0x30));
                    *(u32*)((char*)(var_r30)  - 0x8) = temp_r3_3;
                    *(u32*)((char*)(var_r30)  - 0x4) = temp_r0;
                    var_r30 = (void *)((char*)(void *)((char*)var_r30 - 0x30));
                    goto loop_30;
                }
            }
            var_r5 = var_r28;
            var_r4_2 = arg1;
loop_33:
            if (var_r5 != 0) {
                var_r5 -= 1;
                *(u32*)((char*)(var_r4_2)  + 0x0) = (s32) *(u32*)((char*)(var_r29)  + 0x0);
                *(u32*)((char*)(var_r4_2)  + 0x4) = (s32) *(u32*)((char*)(var_r29)  + 0x4);
                structCopy(var_r4_2, var_r29, 0x28);
                var_r4_2 = (void *)((char*)(void *)((char*)var_r4_2 + 0x30));
                goto loop_33;
            }
            return;
        }
        var_r0 = 1;
        *(u32*)((char*)(temp_r1)  + 0x8) = 0U;
        *(u32*)((char*)(temp_r1)  + 0xc) = 0U;
        *(u32*)((char*)(temp_r1)  + 0x10) = NULL;
        temp_r3_4 = *(u32*)((char*)(arg0)  + 0x0);
        if (temp_r3_4 != 0) {
            var_r0 = temp_r3_4;
        }
        var_r22_2 = var_r0;
loop_41:
        if (temp_r4 > var_r22_2) {
            if (var_r22_2 < 0x02AAAAAAU) {
                var_r22_2 *= 2;
            } else {
                var_r22_2 = 0x05555555;
            }
            goto loop_41;
        }
        temp_r3_5 = fn_1_236CD0(var_r22_2 * 0x30, 0xE);
        *(u32*)((char*)(temp_r1)  + 0x8) = var_r22_2;
        var_r22_3 = temp_r3_5;
        *(void**)((char*)(temp_r1)  + 0x10) = temp_r3_5;
        temp_r3_6 = *(void **)((char*)(arg0)  + 0x8);
        var_r23_2 = temp_r3_6;
        temp_r30 = (u32)temp_r3_6 + (*(u32 *)((char *)arg0 + 0x4) * 0x30);
loop_47:
        if (var_r23_2 < arg1) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x64) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r23_2, 0x30);
            }
            var_r23_2 = (void *)((char*)(void *)((char*)var_r23_2 + 0x30));
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x30));
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_47;
        }
loop_53:
        if (var_r28 != 0) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x4c) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r29, 0x30);
            }
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x30));
            var_r28 -= 1;
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_53;
        }
loop_59:
        if ((u32)var_r23_2 < temp_r30) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x34) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r23_2, 0x30);
            }
            var_r23_2 = (void *)((char*)(void *)((char*)var_r23_2 + 0x30));
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x30));
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_59;
        }
        if ((void *) ((void *)((char*)temp_r1 + 8)) != arg0) {
            temp_r3_7 = *(u32*)((char*)(temp_r1)  + 0x8);
            *(u32*)((char*)(temp_r1)  + 0x8) = (u32) *(u32*)((char*)(arg0)  + 0x0);
            *(u32*)((char*)(arg0)  + 0x0) = temp_r3_7;
            temp_r3_8 = *(void **)((char*)(temp_r1)  + 0x10);
            *(void **)((char *)temp_r1 + 0x10) = *(void **)((char *)arg0 + 0x8);
            *(void**)((char*)(arg0)  + 0x8) = temp_r3_8;
            temp_r3_9 = *(u32*)((char*)(temp_r1)  + 0xc);
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) *(u32*)((char*)(arg0)  + 0x4);
            *(u32*)((char*)(arg0)  + 0x4) = temp_r3_9;
        }
        fn_1_2A6354((void *)((char*)temp_r1 + 8), -1);
    }
}
void fn_1_2A6AB0(void *arg0) {
    u32 temp_r5;
    u32 temp_r6;
    u32 var_ctr;

    temp_r5 = *(u32*)((char*)(arg0)  + 0x8);
    temp_r6 = temp_r5 + (*(u32*)((char*)(arg0)  + 0x4) * 0x30);
    var_ctr = (u32) ((temp_r6 + 0x2F) - temp_r5) / 48U;
    if (temp_r6 > temp_r5) {
        do {
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    *(u32*)((char*)(arg0)  + 0x4) = 0;
}

}
}
