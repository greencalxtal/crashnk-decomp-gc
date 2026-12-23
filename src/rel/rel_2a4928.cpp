// REL unit .text 0x2A4928..0x2A5064 (carved from auto/tu_2a4928):
// fn_1_2A4928 flag-gated fn_1_290968 transforms into arg1 with
// dot-product return; ctor fn_1_2A4A60 / dtor fn_1_2A4ABC
// (fn_1_236D64(0x30,0xD) block at +0x28, fn_1_236F64 frees);
// search loops fn_1_2A4B38/fn_1_2A4E94 (slot-8, fn_1_2A557C,
// recursive fn_1_2A4B38(var, *(arg0+0x14))); fn_1_2A5008 guard.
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

extern f32 lbl_1_bss_68C50[];
extern f32 lbl_1_data_37D04;
extern f32 lbl_1_rodata_1BD14;

typedef void (*SlotFn_fn_1_2A4E94_1)(void*, void*, void*, void*);

extern "C" {
f32 fn_1_2A4928(void *arg0, void *arg1);
void * fn_1_2A4A60(void *arg0);
void * fn_1_2A4ABC(void *arg0, s16 arg1);
void fn_1_2A4B38(void*arg0, f32 farg0);
void fn_1_2A4E94(void *arg0, void *arg1);
void fn_1_2A5008(void*arg0, void *arg1);
void* fn_1_236D64(u32 arg0, int align);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_290968(void* out, void* transform, void* point);
s32 fn_1_2A519C();
void *fn_1_2A51FC(void *arg0, s16 arg1);
s32 fn_1_2A557C(f32 *, void*, f32, f32, f32);

f32 fn_1_2A4928(void *arg0, void *arg1) {
    f32 _spbuf32[21];
    void *temp_r31;

    temp_r31 = *(void **)((char*)(*(void**)((char*)(arg0) + 0xc)) + 0x18);
    *(f32*)((char*)(arg1)  + 0x0) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x0);
    *(f32*)((char*)(arg1)  + 0x4) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x4);
    *(f32*)((char*)(arg1)  + 0x8) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0x8);
    *(f32*)((char*)(arg1)  + 0xc) = (f32) *(f32*)((char*)&(lbl_1_bss_68C50)  + 0xc);
    if ((s8) ((s32) ((*(u32 *)((char *)(*(void **)((char *)(*(void **)((char *)arg0 + 0x8)) + 0x18)) + 0x18) << 0x18) & 0xC0000000) >> 0x1F) == 0) {
        fn_1_290968(&*( f32 *)((char*)_spbuf32 + 16), *(void **)((char *)(*(void **)((char *)arg0 + 0x8)) + 0x18), (void *)((char *)arg0 + 0x20));
        *(f32*)((char*)(arg1)  + 0x0) = *( f32 *)((char*)_spbuf32 + 16);
        *(f32*)((char*)(arg1)  + 0x4) = *(f32 *)((char *)_spbuf32 + 20);
        *(f32*)((char*)(arg1)  + 0x8) = *(f32 *)((char *)_spbuf32 + 24);
        *(f32*)((char*)(arg1)  + 0xc) = *(f32 *)((char *)_spbuf32 + 28);
    }
    if ((s8) ((s32) ((*(u32*)((char*)(temp_r31)  + 0x18) << 0x18) & 0xC0000000) >> 0x1F) == 0) {
        fn_1_290968(&*( f32 *)((char*)_spbuf32 + 0), temp_r31, (void*)((char*)arg0 + 0x20));
        *(f32*)((char*)(arg1)  + 0x0) = (f32) (*(f32*)((char*)(arg1)  + 0x0) - *( f32 *)((char*)_spbuf32 + 0));
        *(f32*)((char*)(arg1)  + 0x4) = (f32) (*(f32 *)((char *)(arg1)  + 0x4) - *(f32 *)((char *)_spbuf32 + 4));
        *(f32*)((char*)(arg1)  + 0x8) = (f32) (*(f32 *)((char *)(arg1)  + 0x8) - *(f32 *)((char *)_spbuf32 + 8));
    }
    return (*(f32 *)((char *)arg1 + 0x8) * *(f32 *)((char *)arg0 + 0x18)) + ((*(f32 *)((char *)arg1 + 0x0) * *(f32 *)((char *)arg0 + 0x10)) + (*(f32 *)((char *)arg1 + 0x4) * *(f32 *)((char *)arg0 + 0x14)));
}
void * fn_1_2A4A60(void *arg0) {
    void *temp_r3;

    fn_1_2A519C();
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37D04;
    temp_r3 = fn_1_236D64(0x30, 0xD);
    if (temp_r3 != NULL) {
        *(s32 *)temp_r3 = 0x64;
    }
    *(void**)((char*)(arg0)  + 0x28) = temp_r3;
    return arg0;
}
void * fn_1_2A4ABC(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37D04;
        fn_1_236F64(*(void **)((char *)arg0 + 0x28), 0x30, 0xD);
        fn_1_2A51FC((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void fn_1_2A4B38(void*arg0, f32 farg0) {
    f32 _spbuf32[25];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f26_3;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f8;
    f32 temp_f9;
    u8 temp_r0;
    u8 temp_r4;
    void *temp_r4_2;
    void *temp_r6;

    temp_f3 = 0.9f * farg0;
    temp_f26 = (temp_f3 - *(f32*)((char*)(arg0)  + 0x54)) / temp_f3;
    if ((temp_f26 > 0.0f) && (temp_f26 < 1.0f) && (fn_1_2A4928(&*( f32 *)((char*)_spbuf32 + 32), &lbl_1_rodata_1BD14) > 0.0f)) {
        temp_r6 = *(void **)((char*)(*(void**)((char*)(arg0) + 0x8)) + 0x18);
        temp_f3_2 = temp_f26 * ((farg0 / 0.1f) * temp_f26);
        temp_r4 = *(u8*)((char*)(temp_r6)  + 0x18);
        temp_f0 = temp_f3_2 * *(f32*)((char*)(arg0)  + 0x10);
        temp_f1 = temp_f3_2 * *(f32*)((char*)(arg0)  + 0x14);
        temp_f2 = temp_f3_2 * *(f32*)((char*)(arg0)  + 0x18);
        temp_r4_2 = *(void **)((char*)(*(void**)((char*)(arg0) + 0xc)) + 0x18);
        if ((((s32) ((temp_r4 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r4 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            temp_f5 = *(f32*)((char*)(temp_r6)  + 0x1b0);
            temp_f6 = *(f32*)((char*)(temp_r6)  + 0xa4);
            temp_f3_3 = temp_f5 * temp_f0;
            temp_f4 = temp_f5 * temp_f1;
            temp_f5_2 = temp_f5 * temp_f2;
            *(f32*)((char*)(temp_r6)  + 0x60) = (f32) (*(f32*)((char*)(temp_r6)  + 0x60) + (temp_f6 * temp_f3_3));
            *(f32*)((char*)(temp_r6)  + 0x64) = (f32) (*(f32*)((char*)(temp_r6)  + 0x64) + (temp_f6 * temp_f4));
            *(f32*)((char*)(temp_r6)  + 0x68) = (f32) (*(f32*)((char*)(temp_r6)  + 0x68) + (temp_f6 * temp_f5_2));
            temp_f31 = *(f32*)((char*)(arg0)  + 0x20) - *(f32*)((char*)(temp_r6)  + 0x30);
            temp_f29 = *(f32*)((char*)(arg0)  + 0x28) - *(f32*)((char*)(temp_r6)  + 0x38);
            temp_f30 = *(f32*)((char*)(arg0)  + 0x24) - *(f32*)((char*)(temp_r6)  + 0x34);
            temp_f27 = (temp_f29 * temp_f3_3) - (temp_f31 * temp_f5_2);
            temp_f28 = (temp_f30 * temp_f5_2) - (temp_f29 * temp_f4);
            temp_f26_2 = (temp_f31 * temp_f4) - (temp_f30 * temp_f3_3);
            *( f32 *)((char*)_spbuf32 + 16) = temp_f31;
            *( f32 *)((char*)_spbuf32 + 20) = temp_f30;
            *( f32 *)((char*)_spbuf32 + 24) = temp_f29;
            *(f32*)((char*)(temp_r6)  + 0x70) = (f32) (*(f32*)((char*)(temp_r6)  + 0x70) + ((*(f32*)((char*)(temp_r6)  + 0x140) * temp_f26_2) + ((*(f32*)((char*)(temp_r6)  + 0x120) * temp_f28) + (*(f32*)((char*)(temp_r6)  + 0x130) * temp_f27))));
            *(f32*)((char*)(temp_r6)  + 0x74) = (f32) (*(f32*)((char*)(temp_r6)  + 0x74) + ((*(f32*)((char*)(temp_r6)  + 0x144) * temp_f26_2) + ((*(f32*)((char*)(temp_r6)  + 0x124) * temp_f28) + (*(f32*)((char*)(temp_r6)  + 0x134) * temp_f27))));
            *(f32*)((char*)(temp_r6)  + 0x78) = (f32) (*(f32*)((char*)(temp_r6)  + 0x78) + ((*(f32*)((char*)(temp_r6)  + 0x148) * temp_f26_2) + ((*(f32*)((char*)(temp_r6)  + 0x128) * temp_f28) + (*(f32*)((char*)(temp_r6)  + 0x138) * temp_f27))));
        }
        temp_r0 = *(u8*)((char*)(temp_r4_2)  + 0x18);
        if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
            temp_f8 = *(f32*)((char*)(temp_r4_2)  + 0xa4);
            temp_f5_3 = -1.0f * *(f32*)((char*)(temp_r4_2)  + 0x1b0);
            temp_f9 = temp_f5_3 * temp_f0;
            temp_f0_2 = temp_f5_3 * temp_f1;
            temp_f10 = temp_f5_3 * temp_f2;
            *(f32*)((char*)(temp_r4_2)  + 0x60) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x60) + (temp_f8 * temp_f9));
            *(f32*)((char*)(temp_r4_2)  + 0x64) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x64) + (temp_f8 * temp_f0_2));
            *(f32*)((char*)(temp_r4_2)  + 0x68) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x68) + (temp_f8 * temp_f10));
            temp_f11 = *(f32*)((char*)(arg0)  + 0x20) - *(f32*)((char*)(temp_r4_2)  + 0x30);
            temp_f13 = *(f32*)((char*)(arg0)  + 0x28) - *(f32*)((char*)(temp_r4_2)  + 0x38);
            temp_f12 = *(f32*)((char*)(arg0)  + 0x24) - *(f32*)((char*)(temp_r4_2)  + 0x34);
            temp_f27_2 = (temp_f13 * temp_f9) - (temp_f11 * temp_f10);
            temp_f26_3 = (temp_f12 * temp_f10) - (temp_f13 * temp_f0_2);
            temp_f28_2 = (temp_f11 * temp_f0_2) - (temp_f12 * temp_f9);
            *( f32 *)((char*)_spbuf32 + 0) = temp_f11;
            *( f32 *)((char*)_spbuf32 + 4) = temp_f12;
            *( f32 *)((char*)_spbuf32 + 8) = temp_f13;
            *(f32*)((char*)(temp_r4_2)  + 0x70) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x70) + ((*(f32*)((char*)(temp_r4_2)  + 0x140) * temp_f28_2) + ((*(f32*)((char*)(temp_r4_2)  + 0x120) * temp_f26_3) + (*(f32*)((char*)(temp_r4_2)  + 0x130) * temp_f27_2))));
            *(f32*)((char*)(temp_r4_2)  + 0x74) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x74) + ((*(f32*)((char*)(temp_r4_2)  + 0x144) * temp_f28_2) + ((*(f32*)((char*)(temp_r4_2)  + 0x124) * temp_f26_3) + (*(f32*)((char*)(temp_r4_2)  + 0x134) * temp_f27_2))));
            *(f32*)((char*)(temp_r4_2)  + 0x78) = (f32) (*(f32*)((char*)(temp_r4_2)  + 0x78) + ((*(f32*)((char*)(temp_r4_2)  + 0x148) * temp_f28_2) + ((*(f32*)((char*)(temp_r4_2)  + 0x128) * temp_f26_3) + (*(f32*)((char*)(temp_r4_2)  + 0x138) * temp_f27_2))));
        }
    }
}
void fn_1_2A4E94(void *arg0, void *arg1) {
    f32 _spbuf32[24];
    void* temp_r3;
    void* var_r28;
    s32 temp_r25;
    s32 temp_r29;
    s32 var_r26;
    s32 var_r31;
    u8 var_r0;
    void *temp_r27;
    void *temp_r30;
    void *temp_r5;

    var_r28 = NULL;
    temp_r5 = *(void **)((char*)(arg0)  + 0x28);
    *(u32*)((char*)(temp_r5)  + 0x4) = 0;
    var_r26 = 0;
    *(u32*)((char*)(temp_r5)  + 0x8) = (s32) *(u32*)((char*)(arg1)  + 0x4);
    temp_r25 = *(u32*)((char*)(*(void**)((char*)(arg0) + 0x28)) + 0x0);
    temp_r29 = temp_r25 * 4;
loop_2:
    if (var_r26 < temp_r29) {
        temp_r30 = *(void **)((char*)(arg0)  + 0x28);
        var_r31 = 0;
        temp_r27 = (void *)((char*)temp_r30 + 0x10);
loop_7:
        if (var_r31 >= (s32) *(u32*)((char*)(temp_r30)  + 0x8)) {
            var_r0 = 0;
        } else {
            temp_r3 = (void *)((char *)(*(void **)((char *)arg1 + 0x8)) + (*(u32 *)((char *)temp_r30 + 0x4) << 7));
            var_r28 = temp_r3;
            *(f32 *)((char *)temp_r30 + 0x20) = fn_1_2A4928(temp_r3, (void *)((char *)temp_r30 + 0x10));
            *(u32 *)((char *)temp_r30 + 0x4) = (s32)((*(u32 *)((char *)temp_r30 + 0x4) + 1) % *(u32 *)((char *)temp_r30 + 0x8));
            if (*(u32*)((char*)(temp_r30)  + 0x20) < -0.001f) {
                var_r0 = 1;
            } else {
                var_r31 += 1;
                goto loop_7;
            }
        }
        if (var_r0 != 0) {
            *(s8 *)((char *)temp_r27 + 0x14) = (s8)(temp_r25 < var_r26);
            var_r26 += 1;(((SlotFn_fn_1_2A4E94_1*)(*(void**)((char*)(arg0) + 0)))[8])(&*( f32 *)((char*)_spbuf32 + 0), arg0, var_r28, temp_r27);
            *( f32 *)((char*)_spbuf32 + 16) = *( f32 *)((char*)_spbuf32 + 0);
            *( f32 *)((char*)_spbuf32 + 20) = *(f32 *)((char *)_spbuf32 + 4);
            *( f32 *)((char*)_spbuf32 + 24) = *(f32 *)((char *)_spbuf32 + 8);
            *( f32 *)((char*)_spbuf32 + 28) = *(f32 *)((char *)_spbuf32 + 12);
            fn_1_2A557C(&*( f32 *)((char*)_spbuf32 + 16), var_r28, *(f32 *)((char *)_spbuf32 + 8), *(f32 *)((char *)_spbuf32 + 4), *( f32 *)((char*)_spbuf32 + 0));
            fn_1_2A4B38(var_r28, *(f32 *)((char *)arg0 + 0x14));
            goto loop_2;
        }
    }
}
void fn_1_2A5008(void*arg0, void *arg1) {
    if ((*(u32*)((char*)(arg1)  + 0x4) << 7) != 0) {
        fn_1_2A4E94(arg0, arg1);
    }
}

}
