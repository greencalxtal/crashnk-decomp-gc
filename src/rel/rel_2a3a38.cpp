// REL unit .text 0x2A3A38..0x2A41FC (carved from auto/tu_2a3a38):
// fn_1_2A3A38 erase-range over the 0x90-byte arg0 entries
// (count at +4 adjusted by (arg2-arg1)/144); fn_1_2A3B90
// insert-count (length_error guard path, fn_1_236CD0 growth,
// fn_1_2396A0 element copies, fn_1_2A39D8 release);
// fn_1_2A41A4 clears the count at arg0+4.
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

extern char lbl_1_data_35558;
extern char lbl_1_rodata_1BB9C;
extern char lbl_1_rodata_1BBB8;
extern char lbl_1_data_35568;
extern "C" {
extern char lbl_1_data_35578;


extern "C" {
void * fn_1_2A3A38(void *arg0, void *arg1, void *arg2);
void fn_1_2A3B90(void *arg0, void *arg1, u32 arg2, void *arg3);
void fn_1_2A41A4(void *arg0);
void* fn_1_236CD0(s32 size, s32 align);
void fn_1_2396A0(void* dst, void* src, s32 size);
void* fn_1_2588C4(void* arg0_, s16 arg1);
void fn_1_258AA8(void** out, void* buf);
s32 fn_1_2A39D8(void *, s32);
void* fn_80006D70(u32 size);
void fn_800081C4(const char *str, void *exc, void *fn);
unsigned long strlen(const char *str);
char *strcpy(char *dst, const char *src);

void * fn_1_2A3A38(void *arg0, void *arg1, void *arg2) {
    f64 temp_f0;
    f64 temp_f1;
    s32 temp_r10;
    u32 temp_r9;
    u32 var_ctr;
    u32 var_ctr_2;
    void *temp_r7;
    void *var_r7;
    void *var_r8;

    if (arg1 == arg2) {
        return arg1;
    }
    temp_r9 = (u32)*(void **)((char *)arg0 + 0x8) + (*(u32 *)((char *)arg0 + 0x4) * 0x90);
    temp_r10 = (s32)(temp_r9 - (u32)arg2) / 144;
    if (temp_r10 != 0) {
        var_r7 = arg2;
        var_r8 = arg1;
        var_ctr = (temp_r9 + 0x8F - (u32)var_r7) / 144U;
        if ((u32)var_r7 < temp_r9) {
            do {
                *(f64*)((char*)(var_r8)  + 0x0) = (f64) *(f64*)((char*)(var_r7)  + 0x0);
                *(f64*)((char*)(var_r8)  + 0x8) = (f64) *(f64*)((char*)(var_r7)  + 0x8);
                *(f64*)((char*)(var_r8)  + 0x10) = (f64) *(f64*)((char*)(var_r7)  + 0x10);
                *(f64*)((char*)(var_r8)  + 0x18) = (f64) *(f64*)((char*)(var_r7)  + 0x18);
                *(f64*)((char*)(var_r8)  + 0x20) = (f64) *(f64*)((char*)(var_r7)  + 0x20);
                *(f64*)((char*)(var_r8)  + 0x28) = (f64) *(f64*)((char*)(var_r7)  + 0x28);
                *(f64*)((char*)(var_r8)  + 0x30) = (f64) *(f64*)((char*)(var_r7)  + 0x30);
                *(f64*)((char*)(var_r8)  + 0x38) = (f64) *(f64*)((char*)(var_r7)  + 0x38);
                *(f64*)((char*)(var_r8)  + 0x40) = (f64) *(f64*)((char*)(var_r7)  + 0x40);
                *(f64*)((char*)(var_r8)  + 0x48) = (f64) *(f64*)((char*)(var_r7)  + 0x48);
                *(f64*)((char*)(var_r8)  + 0x50) = (f64) *(f64*)((char*)(var_r7)  + 0x50);
                *(f64*)((char*)(var_r8)  + 0x58) = (f64) *(f64*)((char*)(var_r7)  + 0x58);
                *(f64*)((char*)(var_r8)  + 0x60) = (f64) *(f64*)((char*)(var_r7)  + 0x60);
                *(f64*)((char*)(var_r8)  + 0x68) = (f64) *(f64*)((char*)(var_r7)  + 0x68);
                *(f64*)((char*)(var_r8)  + 0x70) = (f64) *(f64*)((char*)(var_r7)  + 0x70);
                *(f64*)((char*)(var_r8)  + 0x78) = (f64) *(f64*)((char*)(var_r7)  + 0x78);
                temp_f1 = *(f64*)((char*)(var_r7)  + 0x80);
                temp_f0 = *(f64*)((char*)(var_r7)  + 0x88);
                var_r7 = (void *)((char*)(void *)((char*)var_r7 + 0x90));
                *(f64*)((char*)(var_r8)  + 0x80) = temp_f1;
                *(f64*)((char*)(var_r8)  + 0x88) = temp_f0;
                var_r8 = (void *)((char*)(void *)((char*)var_r8 + 0x90));
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
    }
    temp_r7 = (void *)((char*)arg1 + (temp_r10 * 0x90));
    var_ctr_2 = (temp_r9 + 0x8F - (u32)temp_r7) / 144U;
    if ((u32)temp_r7 < temp_r9) {
        do {
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    *(u32 *)((char *)arg0 + 0x4) = *(u32 *)((char *)arg0 + 0x4) - ((s32)((u32)arg2 - (u32)arg1) / 144);
    return arg1;
}
void fn_1_2A3B90(void *arg0, void *arg1, u32 arg2, void *arg3) {
    f64 temp_f0;
    f64 temp_f1;
    s32 temp_r25;
    s32 temp_r3_2;
    u32 temp_r24;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_6;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 var_r0;
    u32 var_r22_2;
    u32 var_r28;
    u32 var_r4;
    void *temp_r1;
    void *temp_r22;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_7;
    void *var_r22;
    void *var_r22_3;
    void *var_r23;
    void *var_r23_2;
    void *var_r24;
    void *var_r25;
    void *var_r29;
    void *var_r30;
    void *var_r3;
    void *var_r3_2;

    char frameBuf[0xE0];
    temp_r1 = frameBuf;
    var_r28 = arg2;
    var_r29 = arg3;
    if (var_r28 != 0) {
        if ((var_r28 > 0x01C71C71U) || ((u32) *(u32*)((char*)(arg0)  + 0x4) > (u32) (0x01C71C71 - var_r28))) {
            temp_r22 = (void *)((char*)temp_r1 + 0x14);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35578;
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35568;
            fn_1_258AA8((void **)((char *)temp_r22 + 4), fn_80006D70((u32)strlen(&lbl_1_rodata_1BB9C) + 1));
            strcpy(*(char **)((char *)temp_r22 + 4), &lbl_1_rodata_1BB9C);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35558;
            fn_800081C4(&lbl_1_rodata_1BBB8, temp_r22, (void *)fn_1_2588C4);
        }
        temp_r3 = *(u32*)((char*)(arg0)  + 0x4);
        temp_r4 = temp_r3 + var_r28;
        if (temp_r4 <= (u32) *(void**)((char*)(arg0)  + 0x0)) {
            var_r30 = (void *)((char *)(*(void **)((char *)arg0 + 0x8)) + temp_r3 * 0x90);
            temp_r24 = ((u32)var_r30 - (u32)arg1) / 144;
            if (var_r28 > temp_r24) {
                var_r25 = var_r30;
loop_11:
                if (var_r28 > temp_r24) {
                    if (var_r25 != NULL) {
                        *(void**)((char*)(temp_r1)  + 0xac) = temp_r1;
                        fn_1_2396A0(var_r25, var_r29, 0x30);
                        fn_1_2396A0((void *)((char*)var_r25 + 0x30), (void *)((char*)var_r29 + 0x30), 0x30);
                        fn_1_2396A0((void *)((char*)var_r25 + 0x60), (void *)((char*)var_r29 + 0x60), 0x30);
                    }
                    var_r25 = (void *)((char*)(void *)((char*)var_r25 + 0x90));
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
                        fn_1_2396A0((void *)((char*)var_r25 + 0x30), (void *)((char*)var_r24 + 0x30), 0x30);
                        fn_1_2396A0((void *)((char*)var_r25 + 0x60), (void *)((char*)var_r24 + 0x60), 0x30);
                    }
                    var_r24 = (void *)((char*)(void *)((char*)var_r24 + 0x90));
                    var_r25 = (void *)((char*)(void *)((char*)var_r25 + 0x90));
                    *(u32*)((char*)(arg0)  + 0x4) = (u32) (*(char**)((char*)(arg0)  + 0x4) + 1);
                    goto loop_17;
                }
            } else {
                temp_r25 = var_r28 * 0x90;
                var_r22 = var_r30;
                var_r23 = (void *)((char *)var_r30 - temp_r25);
loop_24:
                if (var_r23 < var_r30) {
                    if (var_r22 != NULL) {
                        *(void**)((char*)(temp_r1)  + 0x7c) = temp_r1;
                        fn_1_2396A0(var_r22, var_r23, 0x30);
                        fn_1_2396A0((void *)((char*)var_r22 + 0x30), (void *)((char*)var_r23 + 0x30), 0x30);
                        fn_1_2396A0((void *)((char*)var_r22 + 0x60), (void *)((char*)var_r23 + 0x60), 0x30);
                    }
                    var_r23 = (void *)((char*)(void *)((char*)var_r23 + 0x90));
                    var_r22 = (void *)((char*)(void *)((char*)var_r22 + 0x90));
                    *(u32*)((char*)(arg0)  + 0x4) = (u32) (*(char**)((char*)(arg0)  + 0x4) + 1);
                    goto loop_24;
                }
                temp_r3_2 = (temp_r24 - var_r28) * 0x90;
                if ((((u32)var_r30 - (u32)temp_r3_2) <= (u32)var_r29) && ((u32)var_r29 < (u32)var_r30)) {
                    var_r29 = (void *)((char *)var_r29 + temp_r25);
                }
                var_r3 = (void *)((char*)arg1 + temp_r3_2);
loop_30:
                if (var_r3 > arg1) {
                    *(f64*)((char*)(var_r30)  - 0x90) = (f64) *(f64*)((char*)(var_r3)  - 0x90);
                    *(f64*)((char*)(var_r30)  - 0x88) = (f64) *(f64*)((char*)(var_r3)  - 0x88);
                    *(f64*)((char*)(var_r30)  - 0x80) = (f64) *(f64*)((char*)(var_r3)  - 0x80);
                    *(f64*)((char*)(var_r30)  - 0x78) = (f64) *(f64*)((char*)(var_r3)  - 0x78);
                    *(f64*)((char*)(var_r30)  - 0x70) = (f64) *(f64*)((char*)(var_r3)  - 0x70);
                    *(f64*)((char*)(var_r30)  - 0x68) = (f64) *(f64*)((char*)(var_r3)  - 0x68);
                    *(f64*)((char*)(var_r30)  - 0x60) = (f64) *(f64*)((char*)(var_r3)  - 0x60);
                    *(f64*)((char*)(var_r30)  - 0x58) = (f64) *(f64*)((char*)(var_r3)  - 0x58);
                    *(f64*)((char*)(var_r30)  - 0x50) = (f64) *(f64*)((char*)(var_r3)  - 0x50);
                    *(f64*)((char*)(var_r30)  - 0x48) = (f64) *(f64*)((char*)(var_r3)  - 0x48);
                    *(f64*)((char*)(var_r30)  - 0x40) = (f64) *(f64*)((char*)(var_r3)  - 0x40);
                    *(f64*)((char*)(var_r30)  - 0x38) = (f64) *(f64*)((char*)(var_r3)  - 0x38);
                    *(f64*)((char*)(var_r30)  - 0x30) = (f64) *(f64*)((char*)(var_r3)  - 0x30);
                    *(f64*)((char*)(var_r30)  - 0x28) = (f64) *(f64*)((char*)(var_r3)  - 0x28);
                    *(f64*)((char*)(var_r30)  - 0x20) = (f64) *(f64*)((char*)(var_r3)  - 0x20);
                    *(f64*)((char*)(var_r30)  - 0x18) = (f64) *(f64*)((char*)(var_r3)  - 0x18);
                    temp_f1 = *(f64*)((char*)(var_r3)  - 0x10);
                    temp_f0 = *(f64*)((char*)(var_r3)  - 0x8);
                    var_r3 = (void *)((char*)(void *)((char*)var_r3 - 0x90));
                    *(f32*)((char*)(var_r30)  - 0x10) = temp_f1;
                    *(f32*)((char*)(var_r30)  - 0x8) = temp_f0;
                    var_r30 = (void *)((char*)(void *)((char*)var_r30 - 0x90));
                    goto loop_30;
                }
            }
            var_r4 = var_r28;
            var_r3_2 = arg1;
loop_33:
            if (var_r4 != 0) {
                var_r4 -= 1;
                *(f64*)((char*)(var_r3_2)  + 0x0) = (f64) *(f32*)((char*)(var_r29)  + 0x0);
                *(f64*)((char*)(var_r3_2)  + 0x8) = (f64) *(f32*)((char*)(var_r29)  + 0x8);
                *(f64*)((char*)(var_r3_2)  + 0x10) = (f64) *(f32*)((char*)(var_r29)  + 0x10);
                *(f64*)((char*)(var_r3_2)  + 0x18) = (f64) *(f64*)((char*)(var_r29)  + 0x18);
                *(f64*)((char*)(var_r3_2)  + 0x20) = (f64) *(f64*)((char*)(var_r29)  + 0x20);
                *(f64*)((char*)(var_r3_2)  + 0x28) = (f64) *(f64*)((char*)(var_r29)  + 0x28);
                *(f64*)((char*)(var_r3_2)  + 0x30) = (f64) *(f64*)((char*)(var_r29)  + 0x30);
                *(f64*)((char*)(var_r3_2)  + 0x38) = (f64) *(f64*)((char*)(var_r29)  + 0x38);
                *(f64*)((char*)(var_r3_2)  + 0x40) = (f64) *(f64*)((char*)(var_r29)  + 0x40);
                *(f64*)((char*)(var_r3_2)  + 0x48) = (f64) *(f64*)((char*)(var_r29)  + 0x48);
                *(f64*)((char*)(var_r3_2)  + 0x50) = (f64) *(f64*)((char*)(var_r29)  + 0x50);
                *(f64*)((char*)(var_r3_2)  + 0x58) = (f64) *(f64*)((char*)(var_r29)  + 0x58);
                *(f64*)((char*)(var_r3_2)  + 0x60) = (f64) *(f64*)((char*)(var_r29)  + 0x60);
                *(f64*)((char*)(var_r3_2)  + 0x68) = (f64) *(f64*)((char*)(var_r29)  + 0x68);
                *(f64*)((char*)(var_r3_2)  + 0x70) = (f64) *(f64*)((char*)(var_r29)  + 0x70);
                *(f64*)((char*)(var_r3_2)  + 0x78) = (f64) *(f64*)((char*)(var_r29)  + 0x78);
                *(f64*)((char*)(var_r3_2)  + 0x80) = (f64) *(f64*)((char*)(var_r29)  + 0x80);
                *(f64*)((char*)(var_r3_2)  + 0x88) = (f64) *(f64*)((char*)(var_r29)  + 0x88);
                var_r3_2 = (void *)((char*)(void *)((char*)var_r3_2 + 0x90));
                goto loop_33;
            }
            return;
        }
        var_r0 = 1;
        *(void**)((char*)(temp_r1)  + 0x8) = 0U;
        *(u32*)((char*)(temp_r1)  + 0xc) = 0U;
        *(void**)((char*)(temp_r1)  + 0x10) = NULL;
        temp_r3_3 = *(u32*)((char*)(arg0)  + 0x0);
        if (temp_r3_3 != 0) {
            var_r0 = temp_r3_3;
        }
        var_r22_2 = var_r0;
loop_41:
        if (temp_r4 > var_r22_2) {
            if (var_r22_2 < 0xE38E38U) {
                var_r22_2 *= 2;
            } else {
                var_r22_2 = 0x01C71C71;
            }
            goto loop_41;
        }
        temp_r3_4 = fn_1_236CD0(var_r22_2 * 0x90, 0xE);
        *(u32*)((char*)(temp_r1)  + 0x8) = var_r22_2;
        var_r22_3 = temp_r3_4;
        *(void**)((char*)(temp_r1)  + 0x10) = temp_r3_4;
        temp_r3_5 = *(void **)((char*)(arg0)  + 0x8);
        var_r23_2 = temp_r3_5;
        temp_r30 = (u32)temp_r3_5 + (*(u32 *)((char *)arg0 + 0x4) * 0x90);
loop_47:
        if (var_r23_2 < arg1) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x64) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r23_2, 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x30), (void *)((char*)var_r23_2 + 0x30), 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x60), (void *)((char*)var_r23_2 + 0x60), 0x30);
            }
            var_r23_2 = (void *)((char*)(void *)((char*)var_r23_2 + 0x90));
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x90));
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_47;
        }
loop_53:
        if (var_r28 != 0) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x4c) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r29, 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x30), (void *)((char*)var_r29 + 0x30), 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x60), (void *)((char*)var_r29 + 0x60), 0x30);
            }
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x90));
            var_r28 -= 1;
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_53;
        }
loop_59:
        if ((u32)var_r23_2 < temp_r30) {
            if (var_r22_3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x34) = temp_r1;
                fn_1_2396A0(var_r22_3, var_r23_2, 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x30), (void *)((char*)var_r23_2 + 0x30), 0x30);
                fn_1_2396A0((void *)((char*)var_r22_3 + 0x60), (void *)((char*)var_r23_2 + 0x60), 0x30);
            }
            var_r23_2 = (void *)((char*)(void *)((char*)var_r23_2 + 0x90));
            var_r22_3 = (void *)((char*)(void *)((char*)var_r22_3 + 0x90));
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_59;
        }
        if ((void *) ((void *)((char*)temp_r1 + 8)) != arg0) {
            temp_r3_6 = *(u32*)((char*)(temp_r1)  + 0x8);
            *(void **)((char *)temp_r1 + 0x8) = *(void **)((char *)arg0 + 0x0);
            *(u32*)((char*)(arg0)  + 0x0) = temp_r3_6;
            temp_r3_7 = *(void **)((char*)(temp_r1)  + 0x10);
            *(void**)((char*)(temp_r1)  + 0x10) = (void *) *(void**)((char*)(arg0)  + 0x8);
            *(void**)((char*)(arg0)  + 0x8) = temp_r3_7;
            temp_r3_8 = *(u32*)((char*)(temp_r1)  + 0xc);
            *(u32*)((char*)(temp_r1)  + 0xc) = (u32) *(u32*)((char*)(arg0)  + 0x4);
            *(u32*)((char*)(arg0)  + 0x4) = temp_r3_8;
        }
        fn_1_2A39D8((void *)((char*)temp_r1 + 8), -1);
    }
}
void fn_1_2A41A4(void *arg0) {
    u32 temp_r5;
    u32 temp_r6;
    u32 var_ctr;

    temp_r5 = *(u32*)((char*)(arg0)  + 0x8);
    temp_r6 = temp_r5 + (*(u32*)((char*)(arg0)  + 0x4) * 0x90);
    var_ctr = (u32) ((temp_r6 + 0x8F) - temp_r5) / 144U;
    if (temp_r6 > temp_r5) {
        do {
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    *(u32*)((char*)(arg0)  + 0x4) = 0;
}

}
}
