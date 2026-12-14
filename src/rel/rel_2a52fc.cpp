// REL unit .text 0x2A52FC..0x2A5A9C (carved from auto/tu_2a52fc):
// fn_1_2A52FC index-fill of the *(arg0+0x24) s32 array (fn_1_2A145C
// + fn_1_2A175C gate); fn_1_2A557C matrix accumulate;
// fn_1_2A5800 reserve (length_error guard, fn_1_236CD0 growth).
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
extern char lbl_1_rodata_1BE48;
extern char lbl_1_rodata_1BE68;
extern char lbl_1_data_35568;
extern "C" {
extern char lbl_1_data_35578;
extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14[];

typedef void (*SlotFn_fn_1_2A52FC_1)(void*, void*);
typedef void (*SlotFn_fn_1_2A52FC_2)(void*, void*);

extern "C" {
void fn_1_2A52FC(void *arg0, void *arg1, void*arg2, void*arg3, f32 farg0);
void fn_1_2A557C(void *arg0, void *arg1);
void fn_1_2A5800(void *arg0, u32 arg1);
void* fn_1_236CD0(s32 size, s32 align);
void* fn_1_2588C4(void* arg0_, s16 arg1);
void fn_1_258AA8(void** out, void* buf);
void * fn_1_2A145C(void *arg0, void *arg1);
void * fn_1_2A16D0(void *arg0, s16 arg1);
s32 fn_1_2A175C(void *arg0, void *arg1);
s32 fn_1_2A52F8(void *);
void fn_1_38238(void* self, int zero);
void* fn_80006D70(u32 size);
void fn_800081C4(const char *str, void *exc, void *fn);
unsigned long strlen(const char *str);
char *strcpy(char *dst, const char *src);

void fn_1_2A52FC(void *arg0, void *arg1, void*arg2, void*arg3, f32 farg0) {
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r25;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r5_3;
    s32 var_r5_4;
    u32 temp_r3_2;
    u32 var_ctr;
    u32 var_ctr_3;

    if ((u32) *(u32*)((char*)(arg1)  + 0x4) != 0U) {
        *(f32*)((char*)(arg0)  + 0x14) = farg0;
        if ((u8) *(u8*)((char*)(arg0)  + 0x18) != 0) {
            fn_1_2A145C(&sp8, arg1);
loop_10:
            if (fn_1_2A175C(&sp8, (void *)((char*)arg0 + 0x1C)) != 0) {
                temp_r3 = *(u32*)((char*)(arg0)  + 0x20);
                var_r4 = 0;
                var_r5 = 0;
                if (temp_r3 > 0) {
                    temp_r6 = temp_r3 - 8;
                    if (temp_r3 > 8) {
                        var_ctr = (u32) (temp_r6 + 7) >> 3U;
                        if (temp_r6 > 0) {
                            do {
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + (var_r5 + 0x70)) = var_r4;
                                temp_r27 = var_r4 + 3;
                                temp_r12 = var_r5 + 0x1F0;
                                temp_r25 = var_r4 + 4;
                                temp_r10 = var_r5 + 0x270;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + (var_r5 + 0xF0)) = var_r4 + 1;
                                temp_r11 = var_r4 + 5;
                                temp_r8 = var_r5 + 0x2F0;
                                temp_r9 = var_r4 + 6;
                                temp_r7 = var_r4 + 7;
                                temp_r6_2 = var_r5 + 0x370;
                                temp_r0 = var_r5 + 0x3F0;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + (var_r5 + 0x170)) = var_r4 + 2;
                                var_r4 += 8;
                                var_r5 += 0x400;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r12) = temp_r27;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r10) = temp_r25;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r8) = temp_r11;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r6_2) = temp_r9;
                                *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r0) = temp_r7;
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                        }
                    }
                    var_r5_2 = var_r4 << 7;
                    var_ctr_2 = temp_r3 - var_r4;
                    if (var_r4 < temp_r3) {
                        do {
                            temp_r0_2 = var_r5_2 + 0x70;
                            var_r5_2 += 0x80;
                            *(s32 *)((char *)(*(void **)((char *)arg0 + 0x24)) + temp_r0_2) = var_r4;
                            var_r4 += 1;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }(((SlotFn_fn_1_2A52FC_1*)(*(void**)((char*)(arg0) + 0)))[7])(arg0, (void *)((char*)arg0 + 0x1C));
                goto loop_10;
            }
            fn_1_2A16D0(&sp8, -1);
            return;
        }
        temp_r3_2 = *(u32*)((char*)(arg1)  + 0x4);
        var_r4_2 = 0;
        var_r5_3 = 0;
        if ((s32) temp_r3_2 > 0) {
            temp_r6_3 = temp_r3_2 - 8;
            if ((s32) temp_r3_2 > 8) {
                var_ctr_3 = (u32) (temp_r6_3 + 7) >> 3U;
                if (temp_r6_3 > 0) {
                    do {
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + (var_r5_3 + 0x70)) = var_r4_2;
                        temp_r27_2 = var_r4_2 + 3;
                        temp_r12_2 = var_r5_3 + 0x1F0;
                        temp_r29 = var_r4_2 + 4;
                        temp_r10_2 = var_r5_3 + 0x270;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + (var_r5_3 + 0xF0)) = var_r4_2 + 1;
                        temp_r11_2 = var_r4_2 + 5;
                        temp_r8_2 = var_r5_3 + 0x2F0;
                        temp_r9_2 = var_r4_2 + 6;
                        temp_r7_2 = var_r4_2 + 7;
                        temp_r6_4 = var_r5_3 + 0x370;
                        temp_r0_3 = var_r5_3 + 0x3F0;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + (var_r5_3 + 0x170)) = var_r4_2 + 2;
                        var_r4_2 += 8;
                        var_r5_3 += 0x400;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r12_2) = temp_r27_2;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r10_2) = temp_r29;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r8_2) = temp_r11_2;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r6_4) = temp_r9_2;
                        *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r0_3) = temp_r7_2;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
            var_r5_4 = var_r4_2 << 7;
            var_ctr_4 = temp_r3_2 - var_r4_2;
            if (var_r4_2 < (s32) temp_r3_2) {
                do {
                    temp_r0_4 = var_r5_4 + 0x70;
                    var_r5_4 += 0x80;
                    *(s32 *)((char *)(*(void **)((char *)arg1 + 0x8)) + temp_r0_4) = var_r4_2;
                    var_r4_2 += 1;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }(((SlotFn_fn_1_2A52FC_2*)(*(void**)((char*)(arg0) + 0)))[7])(arg0, arg1);
        fn_1_2A52F8(arg1);
    }
}
void fn_1_2A557C(void *arg0, void *arg1) {

    f32 arg_sp10;
    f32 arg_sp14;
    f32 arg_sp18;
    f32 arg_sp20;
    f32 arg_sp24;
    f32 arg_sp28;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 temp_f9_2;
    u8 temp_r0;
    u8 temp_r6;
    void *temp_r8;
    void *temp_r9;

    temp_r9 = *(void **)((char*)(*(void**)((char*)(arg1) + 0xc)) + 0x18);
    temp_r8 = *(void **)((char*)(*(void**)((char*)(arg1) + 0x8)) + 0x18);
    temp_r6 = *(u8*)((char*)(temp_r9)  + 0x18);
    temp_r0 = *(u8*)((char*)(temp_r8)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        temp_f3 = *(f32*)((char*)(temp_r8)  + 0xa4);
        temp_f8 = *(f32*)((char*)(arg0)  + 0x0);
        temp_f11 = *(f32*)((char*)(arg0)  + 0x4);
        temp_f9 = *(f32*)((char*)(arg0)  + 0x8);
        *(f32*)((char*)(temp_r8)  + 0x60) = (f32) (*(f32*)((char*)(temp_r8)  + 0x60) + (temp_f3 * temp_f8));
        *(f32*)((char*)(temp_r8)  + 0x64) = (f32) (*(f32*)((char*)(temp_r8)  + 0x64) + (temp_f3 * temp_f11));
        *(f32*)((char*)(temp_r8)  + 0x68) = (f32) (*(f32*)((char*)(temp_r8)  + 0x68) + (temp_f3 * temp_f9));
        temp_f10 = *(f32*)((char*)(arg1)  + 0x20) - *(f32*)((char*)(temp_r8)  + 0x30);
        temp_f13 = *(f32*)((char*)(arg1)  + 0x28) - *(f32*)((char*)(temp_r8)  + 0x38);
        temp_f12 = *(f32*)((char*)(arg1)  + 0x24) - *(f32*)((char*)(temp_r8)  + 0x34);
        temp_f30 = (temp_f13 * temp_f8) - (temp_f10 * temp_f9);
        temp_f31 = (temp_f12 * temp_f9) - (temp_f13 * temp_f11);
        temp_f11_2 = (temp_f10 * temp_f11) - (temp_f12 * temp_f8);
        arg_sp20 = temp_f10;
        arg_sp24 = temp_f12;
        arg_sp28 = temp_f13;
        *(f32*)((char*)(temp_r8)  + 0x70) = (f32) (*(f32*)((char*)(temp_r8)  + 0x70) + ((*(f32*)((char*)(temp_r8)  + 0x140) * temp_f11_2) + ((*(f32*)((char*)(temp_r8)  + 0x120) * temp_f31) + (*(f32*)((char*)(temp_r8)  + 0x130) * temp_f30))));
        *(f32*)((char*)(temp_r8)  + 0x74) = (f32) (*(f32*)((char*)(temp_r8)  + 0x74) + ((*(f32*)((char*)(temp_r8)  + 0x144) * temp_f11_2) + ((*(f32*)((char*)(temp_r8)  + 0x124) * temp_f31) + (*(f32*)((char*)(temp_r8)  + 0x134) * temp_f30))));
        *(f32*)((char*)(temp_r8)  + 0x78) = (f32) (*(f32*)((char*)(temp_r8)  + 0x78) + ((*(f32*)((char*)(temp_r8)  + 0x148) * temp_f11_2) + ((*(f32*)((char*)(temp_r8)  + 0x128) * temp_f31) + (*(f32*)((char*)(temp_r8)  + 0x138) * temp_f30))));
    }
    if ((u8) ((((s32) ((temp_r6 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r6 << 0x18) & 0xC0000000) >> 0x1F)) == 0) != 0) {
        temp_f8_2 = -*(f32*)((char*)(arg0)  + 0x0);
        temp_f6 = *(f32*)((char*)(temp_r9)  + 0xa4);
        temp_f9_2 = -*(f32*)((char*)(arg0)  + 0x4);
        temp_f13_2 = -*(f32*)((char*)(arg0)  + 0x8);
        *(f32*)((char*)(temp_r9)  + 0x60) = (f32) (*(f32*)((char*)(temp_r9)  + 0x60) + (temp_f6 * temp_f8_2));
        *(f32*)((char*)(temp_r9)  + 0x64) = (f32) (*(f32*)((char*)(temp_r9)  + 0x64) + (temp_f6 * temp_f9_2));
        *(f32*)((char*)(temp_r9)  + 0x68) = (f32) (*(f32*)((char*)(temp_r9)  + 0x68) + (temp_f6 * temp_f13_2));
        temp_f10_2 = *(f32*)((char*)(arg1)  + 0x20) - *(f32*)((char*)(temp_r9)  + 0x30);
        temp_f12_2 = *(f32*)((char*)(arg1)  + 0x28) - *(f32*)((char*)(temp_r9)  + 0x38);
        temp_f11_3 = *(f32*)((char*)(arg1)  + 0x24) - *(f32*)((char*)(temp_r9)  + 0x34);
        temp_f30_2 = (temp_f12_2 * temp_f8_2) - (temp_f10_2 * temp_f13_2);
        temp_f13_3 = (temp_f11_3 * temp_f13_2) - (temp_f12_2 * temp_f9_2);
        temp_f31_2 = (temp_f10_2 * temp_f9_2) - (temp_f11_3 * temp_f8_2);
        arg_sp10 = temp_f10_2;
        arg_sp14 = temp_f11_3;
        arg_sp18 = temp_f12_2;
        *(f32*)((char*)(temp_r9)  + 0x70) = (f32) (*(f32*)((char*)(temp_r9)  + 0x70) + ((*(f32*)((char*)(temp_r9)  + 0x140) * temp_f31_2) + ((*(f32*)((char*)(temp_r9)  + 0x120) * temp_f13_3) + (*(f32*)((char*)(temp_r9)  + 0x130) * temp_f30_2))));
        *(f32*)((char*)(temp_r9)  + 0x74) = (f32) (*(f32*)((char*)(temp_r9)  + 0x74) + ((*(f32*)((char*)(temp_r9)  + 0x144) * temp_f31_2) + ((*(f32*)((char*)(temp_r9)  + 0x124) * temp_f13_3) + (*(f32*)((char*)(temp_r9)  + 0x134) * temp_f30_2))));
        *(f32*)((char*)(temp_r9)  + 0x78) = (f32) (*(f32*)((char*)(temp_r9)  + 0x78) + ((*(f32*)((char*)(temp_r9)  + 0x148) * temp_f31_2) + ((*(f32*)((char*)(temp_r9)  + 0x128) * temp_f13_3) + (*(f32*)((char*)(temp_r9)  + 0x138) * temp_f30_2))));
    }
}
void fn_1_2A5800(void *arg0, u32 arg1) {
    s32 temp_r3_3;
    u32 temp_r3;
    void *temp_r1;
    void *temp_r28;
    void *temp_r3_2;
    void *temp_r4;
    void *var_r3;
    void *var_r7;

    char frameBuf[0x50];
    temp_r1 = frameBuf;
    if (arg1 > (u32) *(u32*)((char*)(arg0)  + 0x0)) {
        if (arg1 > 0x01FFFFFFU) {
            temp_r28 = (void *)((char*)temp_r1 + 0x14);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35578;
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35568;
            fn_1_258AA8((void **)((char *)temp_r28 + 4), fn_80006D70((u32)strlen(&lbl_1_rodata_1BE48) + 1));
            strcpy(*(char **)((char *)temp_r28 + 4), &lbl_1_rodata_1BE48);
            *(void**)((char*)(temp_r1)  + 0x14) = &lbl_1_data_35558;
            fn_800081C4(&lbl_1_rodata_1BE68, temp_r28, (void *)fn_1_2588C4);
        }
        *(u32*)((char*)(temp_r1)  + 0x8) = 0U;
        *(u32*)((char*)(temp_r1)  + 0xc) = 0;
        *(void**)((char*)(temp_r1)  + 0x10) = NULL;
        var_r3 = fn_1_236CD0(arg1 << 7, 0xE);
        *(u32*)((char*)(temp_r1)  + 0x8) = arg1;
        *(void**)((char*)(temp_r1)  + 0x10) = var_r3;
        temp_r4 = *(void **)((char*)(arg0)  + 0x8);
        var_r7 = temp_r4;
loop_7:
        if (var_r7 < (void *)((char *)temp_r4 + (*(u32 *)((char *)arg0 + 0x4) << 7))) {
            if (var_r3 != NULL) {
                *(void**)((char*)(temp_r1)  + 0x34) = temp_r1;
                *(void**)((char*)(var_r3)  + 0x0) = &lbl_1_data_3CF0;
                *(u32*)((char*)(var_r3)  + 0x4) = (s32) *(u32*)((char*)(var_r7)  + 0x4);
                *(void**)((char*)(var_r3)  + 0x0) = &lbl_1_data_3D14;
                *(u32*)((char*)(var_r3)  + 0x8) = (s32) *(u32*)((char*)(var_r7)  + 0x8);
                *(u32*)((char*)(var_r3)  + 0xc) = (s32) *(u32*)((char*)(var_r7)  + 0xc);
                *(f32*)((char*)(var_r3)  + 0x10) = (f32) *(f32*)((char*)(var_r7)  + 0x10);
                *(f32*)((char*)(var_r3)  + 0x14) = (f32) *(f32*)((char*)(var_r7)  + 0x14);
                *(f32*)((char*)(var_r3)  + 0x18) = (f32) *(f32*)((char*)(var_r7)  + 0x18);
                *(f32*)((char*)(var_r3)  + 0x1c) = (f32) *(f32*)((char*)(var_r7)  + 0x1c);
                *(f32*)((char*)(var_r3)  + 0x20) = (f32) *(f32*)((char*)(var_r7)  + 0x20);
                *(f32*)((char*)(var_r3)  + 0x24) = (f32) *(f32*)((char*)(var_r7)  + 0x24);
                *(f32*)((char*)(var_r3)  + 0x28) = (f32) *(f32*)((char*)(var_r7)  + 0x28);
                *(f32*)((char*)(var_r3)  + 0x2c) = (f32) *(f32*)((char*)(var_r7)  + 0x2c);
                *(f32*)((char*)(var_r3)  + 0x30) = (f32) *(f32*)((char*)(var_r7)  + 0x30);
                *(f32*)((char*)(var_r3)  + 0x34) = (f32) *(f32*)((char*)(var_r7)  + 0x34);
                *(f32*)((char*)(var_r3)  + 0x38) = (f32) *(f32*)((char*)(var_r7)  + 0x38);
                *(f32*)((char*)(var_r3)  + 0x3c) = (f32) *(f32*)((char*)(var_r7)  + 0x3c);
                *(f32*)((char*)(var_r3)  + 0x40) = (f32) *(f32*)((char*)(var_r7)  + 0x40);
                *(f32*)((char*)(var_r3)  + 0x44) = (f32) *(f32*)((char*)(var_r7)  + 0x44);
                *(f32*)((char*)(var_r3)  + 0x48) = (f32) *(f32*)((char*)(var_r7)  + 0x48);
                *(f32*)((char*)(var_r3)  + 0x4c) = (f32) *(f32*)((char*)(var_r7)  + 0x4c);
                *(u8*)((char*)(var_r3)  + 0x50) = (u8) *(u8*)((char*)(var_r7)  + 0x50);
                *(f32*)((char*)(var_r3)  + 0x54) = (f32) *(f32*)((char*)(var_r7)  + 0x54);
                *(f32*)((char*)(var_r3)  + 0x58) = (f32) *(f32*)((char*)(var_r7)  + 0x58);
                *(f32*)((char*)(var_r3)  + 0x5c) = (f32) *(f32*)((char*)(var_r7)  + 0x5c);
                *(f32*)((char*)(var_r3)  + 0x60) = (f32) *(f32*)((char*)(var_r7)  + 0x60);
                *(f32*)((char*)(var_r3)  + 0x64) = (f32) *(f32*)((char*)(var_r7)  + 0x64);
                *(u32*)((char*)(var_r3)  + 0x68) = (s32) *(u32*)((char*)(var_r7)  + 0x68);
                *(u32*)((char*)(var_r3)  + 0x6c) = (s32) *(u32*)((char*)(var_r7)  + 0x6c);
                *(u32*)((char*)(var_r3)  + 0x70) = (s32) *(u32*)((char*)(var_r7)  + 0x70);
            }
            var_r7 = (void *)((char*)(void *)((char*)var_r7 + 0x80));
            var_r3 = (void *)((char*)(void *)((char*)var_r3 + 0x80));
            *(u32*)((char*)(temp_r1)  + 0xc) = (s32) (*(char**)((char*)(temp_r1)  + 0xc) + 1);
            goto loop_7;
        }
        if ((void *) ((void *)((char*)temp_r1 + 8)) != arg0) {
            temp_r3 = *(u32*)((char*)(temp_r1)  + 0x8);
            *(u32*)((char*)(temp_r1)  + 0x8) = (u32) *(u32*)((char*)(arg0)  + 0x0);
            *(u32*)((char*)(arg0)  + 0x0) = temp_r3;
            temp_r3_2 = *(void **)((char*)(temp_r1)  + 0x10);
            *(void**)((char*)(temp_r1)  + 0x10) = (void *) *(u32*)((char*)(arg0)  + 0x8);
            *(void**)((char*)(arg0)  + 0x8) = temp_r3_2;
            temp_r3_3 = *(u32*)((char*)(temp_r1)  + 0xc);
            *(u32*)((char*)(temp_r1)  + 0xc) = (s32) *(u32*)((char*)(arg0)  + 0x4);
            *(u32*)((char*)(arg0)  + 0x4) = temp_r3_3;
        }
        fn_1_38238((void *)((char*)temp_r1 + 8), -1);
    }
}

}
}
