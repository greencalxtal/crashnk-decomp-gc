// REL unit .text 0x29BDDC..0x29CDB4 (carved from auto/tu_29bddc):
// fn_1_29BDDC gated item integrals with fn_1_2A129C updates;
// fn_1_29C294/fn_1_29C35C matrix builds with fn_1_297B50 and
// fn_1_2A1058 passes; fn_1_29CCAC conditional fn_80006FAC
// registration and fn_80006E00; small getters at the tail.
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

extern f32 lbl_1_data_374FC;
extern f32 lbl_1_rodata_1B6E8;
extern f32 lbl_1_rodata_1B6EC;


extern "C" {
void fn_1_29BDDC(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1);
void fn_1_29C294(void *arg0, void *arg1);
s32 fn_1_29C35C(void *arg0, void *arg1, void*arg2, f32 farg0);
s32 fn_1_29CCAC(s32 arg0, s16 arg1);
void fn_1_29CD10(void *arg0);
void * fn_1_29CD30(void *arg0, s16 arg1);
void fn_1_236F64(char* self, unsigned index);
void* fn_1_25FD64(void* arg0, s32 arg1);
void fn_1_297AD4(void *arg0, void *arg1, void *arg2);
void fn_1_297B50(void *arg0, void *arg1, f32 arg_sp1C, f32 arg_sp2C, f32 arg_sp3C, f32 arg_sp4C, s32 arg_sp94, s32 arg_sp98, s32 arg_sp9C, s32 arg_spA0, s32 arg_spA4, s32 arg_spA8, s32 arg_spAC, s32 arg_spB0, s32 arg_spB4, s32 arg_spB8, s32 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8);
s32 fn_1_297E1C();
s32 fn_1_29A5B0(void *arg0, f32 farg0);
void * fn_1_29A940(void *arg0, s16 arg1);
s32 fn_1_29CE44(void *, void *, void *);
s32 fn_1_29CF68(void *, void *, void *);
s32 fn_1_29D298(void *, void *);
s32 fn_1_29D604(void *, void *, void *, f32, f32);
s32 fn_1_29F8E8(void *, void *);
s32 fn_1_2A1058(void *, void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 fn_1_2A129C(void *item, void *srcBase, void *vecBuf);
void fn_80006E00(void* p);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
f64 fn_800821A8(f32 x);

void fn_1_29BDDC(void *arg0, void *arg1, void *arg2, f32 farg0, f32 farg1) {
    f32 _spbuf32[27];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 var_f3;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_6;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 var_r25;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r0_5;
    u8 temp_r0_7;
    void *temp_r24;
    void *temp_r24_2;
    void *temp_r30;
    void *temp_r31;
    void *temp_r6;
    void *temp_r7;
    void *temp_r8;
    void *var_r27;
    void *var_r28;
    void *var_r29;
    void *var_r4;
    void *var_r4_2;
    void *var_r4_3;
    void *var_r4_4;

    temp_r31 = *(void **)((char*)(arg0)  + 0xc);
    temp_r30 = *(void **)((char*)(arg0)  + 0x10);
    var_r29 = arg2;
    var_r28 = arg2;
    var_r27 = arg0;
    var_r25 = 0;
    do {
        temp_r24 = (void *)((char*)var_r29 + 0x220);
        *(f32*)((char*)(var_r29)  + 0x22c) = 0.0f;
        *(f32*)((char*)(var_r29)  + 0x228) = 0.0f;
        *(f32*)((char*)(var_r29)  + 0x224) = 0.0f;
        *(f32*)((char*)(var_r29)  + 0x220) = 0.0f;
        temp_r0 = *(u8*)((char*)(temp_r31)  + 0x18);
        if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            var_r4 = *(void **)((char*)(temp_r24)  + 0xb4);
            var_r3 = *(u32*)((char*)(temp_r24)  + 0xb0) - 1;
            do {
                var_r3 -= 1;
                temp_f0 = (*(f32*)((char*)(var_r4)  + 0x0) * *(f32*)((char*)(temp_r31)  + 0x60)) + (*(f32*)((char*)(var_r4)  + 0x4) * *(f32*)((char*)(temp_r31)  + 0x64));
                temp_f2 = *(f32*)((char*)(var_r4)  + 0x8);
                temp_f3 = (*(f32*)((char*)(var_r4)  + 0x18) * *(f32*)((char*)(temp_r31)  + 0x78)) + ((*(f32*)((char*)(var_r4)  + 0x10) * *(f32*)((char*)(temp_r31)  + 0x70)) + (*(f32*)((char*)(var_r4)  + 0x14) * *(f32*)((char*)(temp_r31)  + 0x74)));
                temp_r0_2 = *(u32*)((char*)(var_r4)  + 0x24) * 4;
                var_r4 = (void *)((char*)(void *)((char*)var_r4 + 0x30));
                *(f32 *)((char *)temp_r24 + temp_r0_2) = *(f32 *)((char *)temp_r24 + temp_r0_2) + (temp_f3 + ((temp_f2 * *(f32*)((char*)(temp_r31)  + 0x68)) + temp_f0));
            } while (var_r3 >= 0);
        }
        temp_r0_3 = *(u8*)((char*)(temp_r30)  + 0x18);
        if ((((s32) ((temp_r0_3 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_3 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            var_r4_2 = *(void **)((char*)(temp_r24)  + 0xc0);
            var_r3_2 = *(u32*)((char*)(temp_r24)  + 0xbc) - 1;
            do {
                var_r3_2 -= 1;
                temp_f0_2 = (*(f32*)((char*)(var_r4_2)  + 0x0) * *(f32*)((char*)(temp_r30)  + 0x60)) + (*(f32*)((char*)(var_r4_2)  + 0x4) * *(f32*)((char*)(temp_r30)  + 0x64));
                temp_f2_2 = *(f32*)((char*)(var_r4_2)  + 0x8);
                temp_f3_2 = (*(f32*)((char*)(var_r4_2)  + 0x18) * *(f32*)((char*)(temp_r30)  + 0x78)) + ((*(f32*)((char*)(var_r4_2)  + 0x10) * *(f32*)((char*)(temp_r30)  + 0x70)) + (*(f32*)((char*)(var_r4_2)  + 0x14) * *(f32*)((char*)(temp_r30)  + 0x74)));
                temp_r0_4 = *(u32*)((char*)(var_r4_2)  + 0x24) * 4;
                var_r4_2 = (void *)((char*)(void *)((char*)var_r4_2 + 0x30));
                *(f32 *)((char *)temp_r24 + temp_r0_4) = *(f32 *)((char *)temp_r24 + temp_r0_4) + (temp_f3_2 + ((temp_f2_2 * *(f32*)((char*)(temp_r30)  + 0x68)) + temp_f0_2));
            } while (var_r3_2 >= 0);
        }
        temp_f3_3 = *(f32*)((char*)(var_r27)  + 0xa8);
        temp_f1 = -((*(f32*)((char*)(var_r29)  + 0x220) * *(f32*)((char*)(arg1)  + 0x4)) - *(f32*)((char*)(var_r28)  + 0x200));
        0.0f;
        if (temp_f1 == temp_f3_3) {
            temp_f0_3 = *(f32*)((char*)(var_r27)  + 0xac);
            0.0f;
            if (temp_f1 != temp_f0_3) {
                var_f3 = temp_f1 - temp_f0_3;
                goto block_11;
            }
        } else {
            var_f3 = temp_f1 - temp_f3_3;
block_11:
            temp_f1_2 = *(f32*)((char*)(arg0)  + 0xa4);
            temp_f2_3 = *(f32*)((char*)(var_r28)  + 0x210);
            *( f32 *)((char*)_spbuf32 + 0) = temp_f2_3 * (farg0 * (var_f3 * (temp_f1_2 * *(f32*)((char*)(arg1)  + 0x8))));
            fn_1_2A129C(temp_r31, (void *)((char*)temp_r24 + 0xB0), &*( f32 *)((char*)_spbuf32 + 0));
            fn_1_2A129C(temp_r30, (void *)((char*)temp_r24 + 0xBC), &*( f32 *)((char*)_spbuf32 + 0));
        }
        var_r25 += 1;
        var_r28 = (void *)((char*)(void *)((char*)var_r28 + 4));
        var_r27 = (void *)((char*)(void *)((char*)var_r27 + 8));
        var_r29 = (void *)((char*)(void *)((char*)var_r29 + 0xD0));
    } while (var_r25 < 3);
    temp_r24_2 = (void *)((char*)arg2 + 0x10);
    *(f32*)((char*)(arg2)  + 0x1c) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x18) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x14) = 0.0f;
    *(f32*)((char*)(arg2)  + 0x10) = 0.0f;
    temp_r0_5 = *(u8*)((char*)(temp_r31)  + 0x18);
    if ((((s32) ((temp_r0_5 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_5 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r4_3 = *(void **)((char*)(temp_r24_2)  + 0x1d4);
        var_r3_3 = *(u32*)((char*)(temp_r24_2)  + 0x1d0) - 1;
        do {
            var_r3_3 -= 1;
            temp_f0_4 = (*(f32*)((char*)(var_r4_3)  + 0x0) * *(f32*)((char*)(temp_r31)  + 0x60)) + (*(f32*)((char*)(var_r4_3)  + 0x4) * *(f32*)((char*)(temp_r31)  + 0x64));
            temp_f2_4 = *(f32*)((char*)(var_r4_3)  + 0x8);
            temp_f3_4 = (*(f32*)((char*)(var_r4_3)  + 0x18) * *(f32*)((char*)(temp_r31)  + 0x78)) + ((*(f32*)((char*)(var_r4_3)  + 0x10) * *(f32*)((char*)(temp_r31)  + 0x70)) + (*(f32*)((char*)(var_r4_3)  + 0x14) * *(f32*)((char*)(temp_r31)  + 0x74)));
            temp_r0_6 = *(u32*)((char*)(var_r4_3)  + 0x24) * 4;
            var_r4_3 = (void *)((char*)(void *)((char*)var_r4_3 + 0x30));
            *(f32 *)((char *)temp_r24_2 + temp_r0_6) = *(f32 *)((char *)temp_r24_2 + temp_r0_6) + (temp_f3_4 + ((temp_f2_4 * *(f32*)((char*)(temp_r31)  + 0x68)) + temp_f0_4));
        } while (var_r3_3 >= 0);
    }
    temp_r0_7 = *(u8*)((char*)(temp_r30)  + 0x18);
    if ((((s32) ((temp_r0_7 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0_7 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r4_4 = *(void **)((char*)(temp_r24_2)  + 0x1e0);
        var_r3_4 = *(u32*)((char*)(temp_r24_2)  + 0x1dc) - 1;
        do {
            var_r3_4 -= 1;
            temp_f0_5 = (*(f32*)((char*)(var_r4_4)  + 0x0) * *(f32*)((char*)(temp_r30)  + 0x60)) + (*(f32*)((char*)(var_r4_4)  + 0x4) * *(f32*)((char*)(temp_r30)  + 0x64));
            temp_f2_5 = *(f32*)((char*)(var_r4_4)  + 0x8);
            temp_f3_5 = (*(f32*)((char*)(var_r4_4)  + 0x18) * *(f32*)((char*)(temp_r30)  + 0x78)) + ((*(f32*)((char*)(var_r4_4)  + 0x10) * *(f32*)((char*)(temp_r30)  + 0x70)) + (*(f32*)((char*)(var_r4_4)  + 0x14) * *(f32*)((char*)(temp_r30)  + 0x74)));
            temp_r0_8 = *(u32*)((char*)(var_r4_4)  + 0x24) * 4;
            var_r4_4 = (void *)((char*)(void *)((char*)var_r4_4 + 0x30));
            *(f32 *)((char *)temp_r24_2 + temp_r0_8) = *(f32 *)((char *)temp_r24_2 + temp_r0_8) + (temp_f3_5 + ((temp_f2_5 * *(f32*)((char*)(temp_r30)  + 0x68)) + temp_f0_5));
        } while (var_r3_4 >= 0);
    }
    temp_r0_9 = *(u32*)((char*)(temp_r24_2)  + 0x19c) * 4;
    temp_r8 = *(void **)((char*)(temp_r24_2)  + 0x190);
    temp_f7 = farg0 * *(f32*)((char*)(arg0)  + 0xa4) * *(f32*)((char*)(arg1)  + 0x8);
    temp_r6 = (void *)((char*)temp_r8 + temp_r0_9);
    temp_f5 = temp_f7 * *(f32*)((char*)(arg2)  + 0x0);
    temp_f8 = -1.0f * farg1 * *(f32*)((char*)(arg0)  + 0xa0);
    temp_f4 = temp_f7 * *(f32*)((char*)(arg2)  + 0x4);
    temp_f6 = (temp_f8 * *(f32*)((char*)(arg2)  + 0x10)) + temp_f5;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f5;
    temp_f7_2 = temp_f7 * *(f32*)((char*)(arg2)  + 0x8);
    temp_r7 = (void *)((char*)temp_r6 + temp_r0_9);
    temp_f3_6 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x0);
    *( f32 *)((char*)_spbuf32 + 36) = temp_f4;
    temp_f5_2 = (temp_f8 * *(f32*)((char*)(temp_r24_2)  + 0x4)) + temp_f4;
    temp_f4_2 = (temp_f8 * *(f32*)((char*)(temp_r24_2)  + 0x8)) + temp_f7_2;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f7_2;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f3_6;
    *( f32 *)((char*)_spbuf32 + 32) = temp_f6;
    temp_f2_6 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x4);
    *( f32 *)((char*)_spbuf32 + 36) = temp_f5_2;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f2_6;
    *( f32 *)((char*)_spbuf32 + 40) = temp_f4_2;
    temp_f1_3 = temp_f6 * *(f32*)((char*)(temp_r8)  + 0x8);
    *( f32 *)((char*)_spbuf32 + 24) = temp_f1_3;
    temp_f3_7 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x0)) + temp_f3_6;
    *( f32 *)((char*)_spbuf32 + 16) = temp_f3_7;
    temp_f2_7 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x4)) + temp_f2_6;
    *( f32 *)((char*)_spbuf32 + 20) = temp_f2_7;
    temp_f1_4 = (temp_f5_2 * *(f32*)((char*)(temp_r6)  + 0x8)) + temp_f1_3;
    *( f32 *)((char*)_spbuf32 + 24) = temp_f1_4;
    *( f32 *)((char*)_spbuf32 + 16) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x0)) + temp_f3_7;
    *( f32 *)((char*)_spbuf32 + 20) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x4)) + temp_f2_7;
    *( f32 *)((char*)_spbuf32 + 24) = (temp_f4_2 * *(f32*)((char*)(temp_r7)  + 0x8)) + temp_f1_4;
    fn_1_2A129C(temp_r31, (void *)((char*)temp_r24_2 + 0x1D0), &*( f32 *)((char*)_spbuf32 + 16));
    fn_1_2A129C(temp_r30, (void *)((char*)temp_r24_2 + 0x1DC), &*( f32 *)((char*)_spbuf32 + 16));
}
void fn_1_29C294(void *arg0, void *arg1) {
    f32 _spbuf32[153];
    *( void* *)((char*)_spbuf32 + 416) = &*( f32 *)((char*)_spbuf32 + 0) + 0x1B0;
    *( f32 *)((char*)_spbuf32 + 420) = 3;
    *( f32 *)((char*)_spbuf32 + 424) = 3;
    *( f32 *)((char*)_spbuf32 + 428) = 4;
    fn_80007024(&*( f32 *)((char*)_spbuf32 + 0) + 0x220, fn_1_29CD10, &fn_1_297E1C, 0xD0, 3);
    fn_1_29C35C(arg0, arg1, &*( f32 *)((char*)_spbuf32 + 0), 1.0f);
    fn_80006FAC(&*( f32 *)((char*)_spbuf32 + 544), &fn_1_297E1C, 0xD0, 3);
}
s32 fn_1_29C35C(void *arg0, void *arg1, void*arg2, f32 farg0) {
    void* var_r23;
    void* var_r25;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 var_f3;
    s32 temp_r0_3;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 var_r20_2;
    s32 var_r22;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_3;
    s32 var_r6;
    s32 var_r6_2;
    void **var_r19;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r19;
    void *temp_r19_2;
    void *temp_r19_3;
    void *temp_r1;
    void *temp_r20;
    void *temp_r21;
    void *temp_r21_2;
    void *temp_r26;
    void *temp_r27;
    void *temp_r4;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;
    void *temp_r7_4;
    void *temp_r8;
    void *temp_r9;
    void *temp_r9_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    void *var_r20;
    void *var_r21;
    void *var_r22_2;
    void *var_r24;
    void *var_r5_2;
    void *var_r5_4;

    char _framebuf[0x320];
    temp_r1 = _framebuf;
    if (arg2 != NULL) {
        *(u32*)((char*)(arg2)  + 0x1a0) = (s32) ((void*)((char*)arg2 + 0x1B0));
        *(u32*)((char*)(arg2)  + 0x1a4) = 3;
        *(u32*)((char*)(arg2)  + 0x1a8) = 3;
        *(void**)((char*)(temp_r1)  + 0x94) = temp_r1;
        *(u32*)((char*)(arg2)  + 0x1ac) = 4;
        fn_80007024((void*)((char*)arg2 + 0x220), fn_1_29CD10, &fn_1_297E1C, 0xD0, 3);
    }
    temp_r27 = *(void **)((char*)(arg0)  + 0xc);
    var_r20 = arg0;
    temp_r26 = *(void **)((char*)(arg0)  + 0x10);
    var_r19 = (void **)((char *)temp_r1 + 0x14);
    *(void**)((char*)(temp_r1)  + 0x14) = temp_r27;
    var_r21 = (void *)((char*)temp_r1 + 0x210);
    var_r22 = 0;
    *(void**)((char*)(temp_r1)  + 0x18) = temp_r26;
loop_5:
    if (var_r22 < 2) {
        fn_1_297B50((void *)((char *)temp_r1 + 0x140), (void *)*var_r19, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        fn_1_29CE44(var_r21, (void *)((char*)temp_r1 + 0x140), (void *)((char*)var_r20 + 0x20));
        var_r19 = (void **)((char*)(void **)((char*)var_r19 + 4));
        var_r20 = (void *)((char*)(void *)((char*)var_r20 + 0x40));
        var_r21 = (void *)((char*)(void *)((char*)var_r21 + 0x30));
        var_r22 += 1;
        goto loop_5;
    }
    fn_1_29CF68((void *)((char*)temp_r1 + 0x1B0), (void *)((char*)temp_r1 + 0x210), (void *)((char*)temp_r1 + 0x240));
    fn_1_29D298((void *)((char*)temp_r1 + 0x70), (void *)((char*)temp_r1 + 0x1B0));
    *(f32*)((char*)(temp_r1)  + 0x2c) = 1.0f;
    *(f32*)((char*)(temp_r1)  + 0x20) = 0.0f;
    *(f32*)((char*)(temp_r1)  + 0x24) = 0.0f;
    *(f32*)((char*)(temp_r1)  + 0x28) = 0.0f;
    fn_1_29D604((void *)((char*)temp_r1 + 0x60), (void *)((char*)temp_r1 + 0x20), (void *)((char*)temp_r1 + 0x70), 0.5f, 0.0f);
    temp_r19 = (void *)((char*)temp_r1 + 0x180);
    fn_1_29F8E8(temp_r19, (void *)((char*)temp_r1 + 0x60));
    fn_1_29CE44((void *)((char*)temp_r1 + 0x1E0), (void *)((char*)temp_r1 + 0x210), temp_r19);
    temp_f30 = (f32) fn_800821A8(*(f32*)((char*)(temp_r1)  + 0x78));
    temp_f31 = (f32) fn_800821A8(*(f32*)((char*)(temp_r1)  + 0x74));
    *(f32*)((char*)(arg2)  + 0x200) = (f32) (2.0f * (f32) fn_800821A8(*(f32*)((char*)(temp_r1)  + 0x70)));
    *(f32*)((char*)(arg2)  + 0x204) = (f32) (2.0f * temp_f31);
    *(f32*)((char*)(arg2)  + 0x208) = (f32) (2.0f * temp_f30);
    if (*(f32*)((char*)(temp_r1)  + 0x7c) < 0.0f) {
        *(f32*)((char*)(arg2)  + 0x200) = (f32) (*(f32*)((char*)(arg2)  + 0x200) * -1.0f);
        *(f32*)((char*)(arg2)  + 0x204) = (f32) (*(f32*)((char*)(arg2)  + 0x204) * -1.0f);
        *(f32*)((char*)(arg2)  + 0x208) = (f32) (*(f32*)((char*)(arg2)  + 0x208) * -1.0f);
    }
    var_r25 = arg2;
    var_r23 = arg2;
    var_r22_2 = arg0;
    var_r24 = (void *)((char*)temp_r1 + 0x1E0);
    var_r20_2 = 0;
loop_21:
    if (var_r20_2 < 3) {
        temp_r19_2 = (void*)((char*)var_r25 + 0x220);
        *(void **)((char *)var_r25 + 0x2d8) = (void *) ((void *)((char*)temp_r19_2 + 0x10));
        temp_r0 = (void *)((char*)temp_r19_2 + 0x60);
        *(void **)((char *)var_r25 + 0x2e4) = (void *) ((void *)((char*)temp_r19_2 + 0x20));
        *(void **)((char *)var_r25 + 0x2d4) = (void *) ((void *)((char*)temp_r19_2 + 0x30));
        *(void**)((char*)(var_r25)  + 0x2e0) = temp_r0;
        *(u32*)((char*)(var_r25)  + 0x2e8) = 0;
        *(u32*)((char*)(var_r25)  + 0x2ec) = 0;
        var_r5 = (*(u32*)((char*)(var_r25)  + 0x2bc) * *(u32*)((char*)(var_r25)  + 0x2b4)) - 1;
        var_r6 = var_r5 * 4;
loop_11:
        if (var_r5 >= 0) {
            var_r5 -= 1;
            *(f32 *)((char *)(*(void **)((char *)temp_r19_2 + 0x90)) + var_r6) = 0.0f;
            var_r6 -= 4;
            goto loop_11;
        }
        var_r5_2 = temp_r19_2;
        var_r4 = 0;
loop_14:
        if (var_r4 >= 0) {
            var_r4 -= 1;
            *(f32*)((char*)(var_r5_2)  + 0xc) = 0.0f;
            *(f32*)((char*)(var_r5_2)  + 0x8) = 0.0f;
            *(f32*)((char*)(var_r5_2)  + 0x4) = 0.0f;
            *(f32*)((char*)(var_r5_2)  + 0x0) = 0.0f;
            var_r5_2 = (void *)((char*)(void *)((char*)var_r5_2 + 0x10));
            goto loop_14;
        }
        temp_r9 = (void *)((char *)temp_r19_2 + *(u32 *)((char *)temp_r19_2 + 0xc8));
        *(f32*)((char*)(temp_r9)  + 0x38) = 0.0f;
        *(f32*)((char*)(temp_r9)  + 0x34) = 0.0f;
        *(f32*)((char*)(temp_r9)  + 0x30) = 0.0f;
        *(f32*)((char*)(temp_r9)  + 0x40) = (f32) (1.0f * *(f32*)((char*)(var_r24)  + 0x0));
        *(f32*)((char*)(temp_r9)  + 0x44) = (f32) (1.0f * *(f32*)((char*)(var_r24)  + 0x4));
        *(f32*)((char*)(temp_r9)  + 0x48) = (f32) (1.0f * *(f32*)((char*)(var_r24)  + 0x8));
        *(u32 *)((char *)temp_r9 + 0x54) = *(u32 *)((char *)temp_r19_2 + 0xcc);
        *(u32*)((char*)(temp_r9)  + 0x50) = 0;
        temp_r7 = (void *)((char *)temp_r0 + *(u32 *)((char *)temp_r19_2 + 0xc8));
        *(f32*)((char*)(temp_r7)  + 0x8) = 0.0f;
        *(f32*)((char*)(temp_r7)  + 0x4) = 0.0f;
        *(f32*)((char*)(temp_r7)  + 0x0) = 0.0f;
        *(f32*)((char*)(temp_r7)  + 0x10) = (f32) (-1.0f * *(f32*)((char*)(var_r24)  + 0x0));
        *(f32*)((char*)(temp_r7)  + 0x14) = (f32) (-1.0f * *(f32*)((char*)(var_r24)  + 0x4));
        *(f32*)((char*)(temp_r7)  + 0x18) = (f32) (-1.0f * *(f32*)((char*)(var_r24)  + 0x8));
        *(u32 *)((char *)temp_r7 + 0x24) = *(u32 *)((char *)temp_r19_2 + 0xcc);
        *(u32*)((char*)(temp_r7)  + 0x20) = 0;
        *(u32*)((char*)(temp_r19_2)  + 0xcc) = (s32) (*(char**)((char*)(temp_r19_2)  + 0xcc) + 1);
        temp_r7_2 = *(u32*)((char*)(temp_r19_2)  + 0xc8);
        *(u32*)((char*)(temp_r19_2)  + 0xc8) = (s32) (temp_r7_2 + 0x30);
        *(u32 *)((char *)temp_r19_2 + 0xb0) = *(u32 *)((char *)temp_r19_2 + 0xcc);
        *(u32*)((char*)(temp_r19_2)  + 0xbc) = (s32) *(u32*)((char*)(temp_r19_2)  + 0xcc);
        fn_1_2A1058(temp_r27, (void *)((char *)temp_r19_2 + 0xB0), (void *)((char *)temp_r19_2 + 0x90), temp_r19_2, (void *)(u32)temp_r7_2, (void *)0, temp_r9, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        temp_r21 = (void *)((char*)temp_r19_2 + 0xBC);
        *(u32 *)((char *)temp_r19_2 + 0xb0) = *(u32 *)((char *)temp_r19_2 + 0xcc);
        *(u32*)((char*)(temp_r19_2)  + 0xbc) = (s32) *(u32*)((char*)(temp_r19_2)  + 0xcc);
        fn_1_2A1058(temp_r26, temp_r21, (void *)((char *)temp_r19_2 + 0x90), temp_r19_2, (void *)(u32)temp_r7_2, (void *)0, temp_r9, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        *(f32*)((char*)(var_r23)  + 0x210) = (f32) (1.0f / *(f32 *)(*(void **)((char *)temp_r19_2 + 0x90)));
        temp_f3 = *(f32*)((char*)(var_r22_2)  + 0xa8);
        temp_f1 = -((*(f32*)((char*)(var_r25)  + 0x220) * *(f32*)((char*)(arg1)  + 0x4)) - *(f32*)((char*)(var_r23)  + 0x200));
        0.0f;
        if (temp_f1 == temp_f3) {
            temp_f0 = *(f32*)((char*)(var_r22_2)  + 0xac);
            0.0f;
            if (temp_f1 != temp_f0) {
                var_f3 = temp_f1 - temp_f0;
                goto block_19;
            }
        } else {
            var_f3 = temp_f1 - temp_f3;
block_19:
            temp_f1_2 = *(f32*)((char*)(arg0)  + 0xa4);
            temp_f2 = *(f32*)((char*)(var_r23)  + 0x210);
            *(f32*)((char*)(temp_r1)  + 0x10) = (f32) (temp_f2 * (farg0 * (var_f3 * (temp_f1_2 * *(f32*)((char*)(arg1)  + 0x8)))));
            fn_1_2A129C(temp_r27, (void *)((char*)temp_r19_2 + 0xB0), (void *)((char*)temp_r1 + 0x10));
            fn_1_2A129C(temp_r26, temp_r21, (void *)((char*)temp_r1 + 0x10));
        }
        var_r25 = (void*)((char*)(void*)((char*)var_r25 + 0xD0));
        var_r24 = (void *)((char*)(void *)((char*)var_r24 + 0x10));
        var_r23 = (void*)((char*)(void*)((char*)var_r23 + 4));
        var_r22_2 = (void *)((char*)(void *)((char*)var_r22_2 + 8));
        var_r20_2 += 1;
        goto loop_21;
    }
    temp_r19_3 = (void*)((char*)arg2 + 0x10);
    fn_1_297B50((void *)((char*)temp_r1 + 0x100), temp_r27, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297AD4((void *)((char*)temp_r1 + 0xA0), (void *)((char*)temp_r1 + 0x100), (void *)((char*)arg0 + 0x50));
    fn_1_297B50((void *)((char*)temp_r1 + 0xC0), temp_r26, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    fn_1_297AD4((void *)((char*)temp_r1 + 0xB0), (void *)((char*)temp_r1 + 0xC0), (void *)((char*)arg0 + 0x90));
    temp_r0_2 = (void *)((char*)temp_r19_3 + 0x100);
    *(f32*)((char*)(arg2)  + 0x0) = (f32) (*(f32 *)((char *)temp_r1 + 0xb0) - *(f32*)((char*)(temp_r1)  + 0xa0));
    *(f32*)((char*)(arg2)  + 0x4) = (f32) (*(f32*)((char*)(temp_r1)  + 0xb4) - *(f32*)((char*)(temp_r1)  + 0xa4));
    *(f32*)((char*)(arg2)  + 0x8) = (f32) (*(f32*)((char*)(temp_r1)  + 0xb8) - *(f32*)((char*)(temp_r1)  + 0xa8));
    *(void **)((char *)temp_r19_3 + 0x1d8) = (void *) ((void *)((char*)temp_r19_3 + 0x10));
    *(void **)((char *)temp_r19_3 + 0x1e4) = (void *) ((void *)((char*)temp_r19_3 + 0x40));
    *(void **)((char *)temp_r19_3 + 0x1d4) = (void *) ((void *)((char*)temp_r19_3 + 0x70));
    *(void**)((char*)(temp_r19_3)  + 0x1e0) = temp_r0_2;
    *(u32*)((char*)(temp_r19_3)  + 0x1e8) = 0;
    *(u32*)((char*)(temp_r19_3)  + 0x1ec) = 0;
    var_r5_3 = (*(u32*)((char*)(temp_r19_3)  + 0x19c) * *(u32*)((char*)(temp_r19_3)  + 0x194)) - 1;
    var_r6_2 = var_r5_3 * 4;
loop_24:
    if (var_r5_3 >= 0) {
        var_r5_3 -= 1;
        *(f32 *)((char *)(*(void **)((char *)temp_r19_3 + 0x190)) + var_r6_2) = 0.0f;
        var_r6_2 -= 4;
        goto loop_24;
    }
    var_r5_4 = temp_r19_3;
    var_r4_2 = 0;
loop_27:
    if (var_r4_2 >= 0) {
        var_r4_2 -= 1;
        *(f32*)((char*)(var_r5_4)  + 0xc) = 0.0f;
        *(f32*)((char*)(var_r5_4)  + 0x8) = 0.0f;
        *(f32*)((char*)(var_r5_4)  + 0x4) = 0.0f;
        *(f32*)((char*)(var_r5_4)  + 0x0) = 0.0f;
        var_r5_4 = (void *)((char*)(void *)((char*)var_r5_4 + 0x10));
        goto loop_27;
    }
    temp_f13 = *(f32*)((char*)(temp_r1)  + 0xa4) - *(f32*)((char*)(temp_r27)  + 0x34);
    temp_f7 = *(f32*)((char*)(temp_r1)  + 0xa8) - *(f32*)((char*)(temp_r27)  + 0x38);
    temp_f12 = *(f32*)((char*)(temp_r1)  + 0xa0) - *(f32*)((char*)(temp_r27)  + 0x30);
    temp_f0_2 = (f32) temp_f13;
    temp_r6 = (void *)((char *)temp_r19_3 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    temp_f6 = *(f32*)((char*)(temp_r1)  + 0xb4) - *(f32*)((char*)(temp_r26)  + 0x34);
    temp_f31_2 = (f32) temp_f7;
    temp_f4 = *(f32*)((char*)(temp_r1)  + 0xb8) - *(f32*)((char*)(temp_r26)  + 0x38);
    *(f32*)((char*)(temp_r6)  + 0x78) = 0.0f;
    temp_f11 = *(f32*)((char*)(temp_r1)  + 0xb0) - *(f32*)((char*)(temp_r26)  + 0x30);
    temp_f1_3 = (f32) temp_f6;
    *(f32*)((char*)(temp_r6)  + 0x74) = 0.0f;
    temp_f5 = (f32) temp_f4;
    *(f32*)((char*)(temp_r6)  + 0x70) = 0.0f;
    *(f32*)((char*)(temp_r6)  + 0x70) = 1.0f;
    *(f32*)((char*)(temp_r6)  + 0x80) = 0.0f;
    *(f32*)((char*)(temp_r6)  + 0x84) = (f32) (1.0f * temp_f31_2);
    *(f32*)((char*)(temp_r6)  + 0x88) = (f32) (-temp_f0_2 * 1.0f);
    *(f32*)((char*)(temp_r1)  + 0x50) = temp_f12;
    *(u32*)((char*)(temp_r6)  + 0x94) = (s32) *(u32*)((char*)(temp_r19_3)  + 0x1ec);
    *(u32*)((char*)(temp_r6)  + 0x90) = 0;
    *(f32*)((char*)(temp_r1)  + 0x54) = temp_f13;
    temp_r4 = (void *)((char *)temp_r0_2 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    *(f32*)((char*)(temp_r4)  + 0x8) = 0.0f;
    *(f32*)((char*)(temp_r4)  + 0x4) = 0.0f;
    *(f32*)((char*)(temp_r4)  + 0x0) = 0.0f;
    *(f32*)((char*)(temp_r4)  + 0x0) = -1.0f;
    *(f32*)((char*)(temp_r4)  + 0x10) = 0.0f;
    *(f32*)((char*)(temp_r4)  + 0x14) = (f32) (-1.0f * temp_f5);
    *(f32*)((char*)(temp_r4)  + 0x18) = (f32) (-temp_f1_3 * -1.0f);
    *(f32*)((char*)(temp_r1)  + 0x58) = temp_f7;
    *(u32 *)((char *)temp_r4 + 0x24) = *(u32 *)((char *)temp_r19_3 + 0x1ec);
    *(u32*)((char*)(temp_r4)  + 0x20) = 0;
    *(f32*)((char*)(temp_r1)  + 0x40) = temp_f11;
    temp_r9_2 = (void *)((char *)temp_r19_3 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    *(f32*)((char*)(temp_r1)  + 0x44) = temp_f6;
    *(f32*)((char*)(temp_r1)  + 0x48) = temp_f4;
    *(f32*)((char*)(temp_r9_2)  + 0xa8) = 0.0f;
    temp_f7_2 = (f32) temp_f12;
    *(f32*)((char*)(temp_r9_2)  + 0xa4) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0xa0) = 0.0f;
    *(f32*)((char*)(temp_r9_2)  + 0xa4) = 1.0f;
    temp_f6_2 = (f32) temp_f11;
    temp_f7_3 = temp_f7_2 * 1.0f;
    *(f32*)((char*)(temp_r9_2)  + 0xb0) = (f32) (-temp_f31_2 * 1.0f);
    *(f32*)((char*)(temp_r9_2)  + 0xb4) = 0.0f;
    temp_f3_2 = temp_f0_2 * 1.0f;
    temp_f5_2 = -temp_f5 * -1.0f;
    *(f32*)((char*)(temp_r9_2)  + 0xb8) = temp_f7_3;
    temp_f6_3 = temp_f6_2 * -1.0f;
    temp_f4_2 = -temp_f7_2 * 1.0f;
    temp_f2_2 = -temp_f6_2;
    *(u32*)((char*)(temp_r9_2)  + 0xc4) = (s32) (*(char**)((char*)(temp_r19_3)  + 0x1ec) + 1);
    temp_f1_4 = temp_f2_2 * -1.0f;
    *(u32*)((char*)(temp_r9_2)  + 0xc0) = 0;
    temp_r9_3 = (void *)((char *)temp_r0_2 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    *(f32*)((char*)(temp_r9_3)  + 0x38) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x34) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x30) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x34) = -1.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x40) = temp_f5_2;
    *(f32*)((char*)(temp_r9_3)  + 0x44) = 0.0f;
    *(f32*)((char*)(temp_r9_3)  + 0x48) = temp_f6_3;
    *(u32 *)((char *)temp_r9_3 + 0x54) = *(u32 *)((char *)temp_r19_3 + 0x1ec) + 1;
    *(u32*)((char*)(temp_r9_3)  + 0x50) = 0;
    temp_r9_4 = (void *)((char *)temp_r19_3 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    *(f32*)((char*)(temp_r9_4)  + 0xd8) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0xd4) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0xd0) = 0.0f;
    *(f32*)((char*)(temp_r9_4)  + 0xd8) = 1.0f;
    *(f32*)((char*)(temp_r9_4)  + 0xe0) = temp_f3_2;
    *(f32*)((char*)(temp_r9_4)  + 0xe4) = temp_f4_2;
    *(f32*)((char*)(temp_r9_4)  + 0xe8) = 0.0f;
    *(u32*)((char*)(temp_r9_4)  + 0xf4) = (s32) (*(char**)((char*)(temp_r19_3)  + 0x1ec) + 2);
    *(u32*)((char*)(temp_r9_4)  + 0xf0) = 0;
    temp_r9_5 = (void *)((char *)temp_r0_2 + *(u32 *)((char *)temp_r19_3 + 0x1e8));
    *(f32*)((char*)(temp_r9_5)  + 0x68) = 0.0f;
    *(f32*)((char*)(temp_r9_5)  + 0x64) = 0.0f;
    *(f32*)((char*)(temp_r9_5)  + 0x60) = 0.0f;
    *(f32*)((char*)(temp_r9_5)  + 0x68) = -1.0f;
    *(f32*)((char*)(temp_r9_5)  + 0x70) = (f32) (temp_f1_3 * -1.0f);
    *(f32*)((char*)(temp_r9_5)  + 0x74) = temp_f1_4;
    *(f32*)((char*)(temp_r9_5)  + 0x78) = 0.0f;
    *(u32 *)((char *)temp_r9_5 + 0x84) = *(u32 *)((char *)temp_r19_3 + 0x1ec) + 2;
    *(u32*)((char*)(temp_r9_5)  + 0x80) = 0;
    *(u32*)((char*)(temp_r19_3)  + 0x1ec) = (s32) (*(char**)((char*)(temp_r19_3)  + 0x1ec) + 3);
    temp_r7_3 = *(u32*)((char*)(temp_r19_3)  + 0x1e8);
    *(u32*)((char*)(temp_r19_3)  + 0x1e8) = (s32) (temp_r7_3 + 0x90);
    *(u32*)((char*)(temp_r19_3)  + 0x1d0) = (s32) *(u32*)((char*)(temp_r19_3)  + 0x1ec);
    *(u32*)((char*)(temp_r19_3)  + 0x1dc) = (s32) *(u32*)((char*)(temp_r19_3)  + 0x1ec);
    fn_1_2A1058(temp_r27, (void *)((char*)temp_r19_3 + 0x1D0), (void *)((char*)temp_r19_3 + 0x190), temp_r19_3, (void *)(u32)temp_r7_3, (void *)0, temp_r9_5, temp_f1_4, temp_f2_2, temp_f3_2, temp_f4_2, temp_f5_2, temp_f6_3, temp_f7_3, -1.0f, 1.0f, 0.0f, temp_f11, temp_f12, temp_f13);
    temp_r21_2 = (void *)((char*)temp_r19_3 + 0x1DC);
    *(u32*)((char*)(temp_r19_3)  + 0x1d0) = (s32) *(u32*)((char*)(temp_r19_3)  + 0x1ec);
    *(u32*)((char*)(temp_r19_3)  + 0x1dc) = (s32) *(u32*)((char*)(temp_r19_3)  + 0x1ec);
    fn_1_2A1058(temp_r26, temp_r21_2, (void *)((char *)temp_r19_3 + 0x190), temp_r19_3, (void *)(u32)temp_r7_3, (void *)0, temp_r9_5, temp_f1_4, temp_f2_2, temp_f3_2, temp_f4_2, temp_f5_2, temp_f6_3, temp_f7_3, -1.0f, 1.0f, 0.0f, temp_f11, temp_f12, temp_f13);
    temp_r20 = (void *)((char*)temp_r19_3 + 0x190);
    temp_f4_3 = *(f32*)((char*)(arg0)  + 0xa4) * *(f32*)((char*)(arg1)  + 0x8);
    temp_f3_3 = -1.0f * *(f32*)((char*)(arg0)  + 0xa0);
    temp_f2_3 = *(f32*)((char*)(temp_r19_3)  + 0x4);
    temp_f31_3 = (temp_f3_3 * *(f32*)((char*)(arg2)  + 0x10)) + (temp_f4_3 * *(f32*)((char*)(arg2)  + 0x0));
    temp_f30_2 = (temp_f3_3 * temp_f2_3) + (temp_f4_3 * *(f32*)((char*)(arg2)  + 0x4));
    temp_f29 = (temp_f3_3 * *(f32*)((char*)(temp_r19_3)  + 0x8)) + (temp_f4_3 * *(f32*)((char*)(arg2)  + 0x8));
    fn_1_29A5B0(temp_r20, 0.0f);
    temp_r8 = *(void **)((char*)(temp_r19_3)  + 0x190);
    temp_r0_3 = *(u32*)((char*)(temp_r20)  + 0xc) * 4;
    temp_f0_3 = temp_f31_3 * *(f32*)((char*)(temp_r8)  + 0x0);
    temp_r6_2 = (void *)((char*)temp_r8 + temp_r0_3);
    temp_r7_4 = (void *)((char*)temp_r6_2 + temp_r0_3);
    *(f32*)((char*)(temp_r1)  + 0x30) = temp_f0_3;
    temp_f0_4 = temp_f31_3 * *(f32*)((char*)(temp_r8)  + 0x4);
    *(f32*)((char*)(temp_r1)  + 0x34) = temp_f0_4;
    temp_f0_5 = temp_f31_3 * *(f32*)((char*)(temp_r8)  + 0x8);
    *(f32*)((char*)(temp_r1)  + 0x38) = temp_f0_5;
    temp_f2_4 = (temp_f30_2 * *(f32*)((char*)(temp_r6_2)  + 0x0)) + (f32) temp_f0_3;
    *(f32*)((char*)(temp_r1)  + 0x30) = temp_f2_4;
    temp_f1_5 = (temp_f30_2 * *(f32*)((char*)(temp_r6_2)  + 0x4)) + (f32) temp_f0_4;
    *(f32*)((char*)(temp_r1)  + 0x34) = temp_f1_5;
    temp_f0_6 = (temp_f30_2 * *(f32*)((char*)(temp_r6_2)  + 0x8)) + (f32) temp_f0_5;
    *(f32*)((char*)(temp_r1)  + 0x38) = temp_f0_6;
    temp_f3_4 = *(f32*)((char*)(temp_r7_4)  + 0x0);
    *(f32*)((char*)(temp_r1)  + 0x30) = (f32) ((temp_f29 * temp_f3_4) + (f32) temp_f2_4);
    temp_f2_5 = *(f32*)((char*)(temp_r7_4)  + 0x4);
    *(f32*)((char*)(temp_r1)  + 0x34) = (f32) ((temp_f29 * temp_f2_5) + (f32) temp_f1_5);
    temp_f1_6 = *(f32*)((char*)(temp_r7_4)  + 0x8);
    *(f32*)((char*)(temp_r1)  + 0x38) = (f32) ((temp_f29 * temp_f1_6) + (f32) temp_f0_6);
    fn_1_2A129C(temp_r27, (void *)((char*)temp_r19_3 + 0x1D0), (void *)((char*)temp_r1 + 0x30));
    fn_1_2A129C(temp_r26, temp_r21_2, (void *)((char*)temp_r1 + 0x30));
    return 0x490;
}
s32 fn_1_29CCAC(s32 arg0, s16 arg1) {
    if (arg0 != 0) {
        fn_80006FAC((void *)((char *)arg0 + 0x220), &fn_1_297E1C, 0xD0, 3);
        if (arg1 > 0) {
            fn_80006E00((void *)arg0);
        }
    }
    return arg0;
}
void fn_1_29CD10(void *arg0) {
    *(u32*)((char*)(arg0)  + 0x90) = (s32) ((void *)((char*)arg0 + 0xA0));
    *(u32*)((char*)(arg0)  + 0x94) = 1;
    *(u32*)((char*)(arg0)  + 0x98) = 1;
    *(u32*)((char*)(arg0)  + 0x9c) = 4;
}
void * fn_1_29CD30(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_374FC;
        fn_80006FAC((void *)((char*)arg0 + 0x20), &fn_1_25FD64, 0x40, 2);
        fn_1_29A940((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64((char*)(arg0), (s32)(*(s32*)((char*)(arg0)  + 0x4)));
        }
    }
    return arg0;
}

}
