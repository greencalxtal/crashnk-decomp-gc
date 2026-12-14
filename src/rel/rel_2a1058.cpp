// REL unit .text 0x2A1058..0x2A135C (carved from auto/tu_2a1058):
// fn_1_2A1058 gated matrix apply over the arg1 arrays with
// arg2-indexed accumulations; fn_1_2A129C vec3 update by the
// arg2-indexed float weights.  EQUIVALENT, not matching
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



extern "C" {
void fn_1_2A1058(void *arg0, void *arg1, void *arg2, s32 arg3, void*arg4, void*arg5, void*arg6, void*arg7);
void fn_1_2A129C(void *arg0, void *arg1, void *arg2);

void fn_1_2A1058(void *arg0, void *arg1, void *arg2, s32 arg3, void*arg4, void*arg5, void*arg6, void*arg7) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r11;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 var_ctr;
    s32 var_r8;
    u8 temp_r0;
    void *var_r10;
    void *var_r12;
    void *var_r9;

    temp_r0 = *(u8*)((char*)(arg0)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        temp_f0 = *(f32*)((char*)(arg0)  + 0xa4);
        var_r8 = 0;
        var_r9 = *(void **)((char*)(arg1)  + 0x4);
        var_r10 = *(void **)((char*)(arg1)  + 0x8);
        do {
            temp_f8 = *(f32*)((char*)(var_r9)  + 0x14);
            temp_r31 = var_r8 - 1;
            temp_f10 = *(f32*)((char*)(var_r9)  + 0x10);
            temp_f12 = *(f32*)((char*)(var_r9)  + 0x18);
            *(f32*)((char*)(var_r10)  + 0x0) = (f32) ((*(f32*)((char*)(arg0)  + 0x140) * temp_f12) + ((*(f32*)((char*)(arg0)  + 0x120) * temp_f10) + (*(f32*)((char*)(arg0)  + 0x130) * temp_f8)));
            *(f32*)((char*)(var_r10)  + 0x4) = (f32) ((*(f32*)((char*)(arg0)  + 0x144) * temp_f12) + ((*(f32*)((char*)(arg0)  + 0x124) * temp_f10) + (*(f32*)((char*)(arg0)  + 0x134) * temp_f8)));
            *(f32*)((char*)(var_r10)  + 0x8) = (f32) ((*(f32*)((char*)(arg0)  + 0x148) * temp_f12) + ((*(f32*)((char*)(arg0)  + 0x128) * temp_f10) + (*(f32*)((char*)(arg0)  + 0x138) * temp_f8)));
            temp_r11 = *(u32*)((char*)(var_r9)  + 0x24);
            temp_r7 = temp_r11 * 4;
            *(f32 *)((char *)arg3 + temp_r7) = *(f32 *)((char *)arg3 + temp_r7) + ((temp_f12 * *(f32*)((char*)(arg0)  + 0x78)) + ((temp_f10 * *(f32*)((char*)(arg0)  + 0x70)) + (temp_f8 * *(f32*)((char*)(arg0)  + 0x74))) + ((*(u32*)((char*)(var_r9)  + 0x8) * *(f32*)((char*)(arg0)  + 0x68)) + ((*(u32*)((char*)(var_r9)  + 0x0) * *(f32*)((char*)(arg0)  + 0x60)) + (*(u32*)((char*)(var_r9)  + 0x4) * *(f32*)((char*)(arg0)  + 0x64)))));
            var_r12 = *(void **)((char*)(arg1)  + 0x4);
            var_ctr = temp_r31 + 1;
            if (temp_r31 >= 0) {
                do {
                    temp_r30 = *(u32*)((char*)(var_r12)  + 0x24);
                    temp_f1 = (*(f32*)((char*)(var_r9)  + 0x0) * *(f32*)((char*)(var_r12)  + 0x0)) + (*(f32*)((char*)(var_r9)  + 0x4) * *(f32*)((char*)(var_r12)  + 0x4));
                    temp_r0_2 = temp_r30 * *(u32*)((char*)(arg2)  + 0xc);
                    temp_f2 = *(f32*)((char*)(var_r12)  + 0x8);
                    temp_f4 = (*(f32*)((char*)(var_r10)  + 0x0) * *(f32*)((char*)(var_r12)  + 0x10)) + (*(f32*)((char*)(var_r10)  + 0x4) * *(f32*)((char*)(var_r12)  + 0x14));
                    temp_f5 = *(f32*)((char*)(var_r12)  + 0x18);
                    var_r12 = (void *)((char*)(void *)((char*)var_r12 + 0x30));
                    temp_r7_2 = *(u32*)((char*)(arg2)  + 0x0);
                    temp_r0_3 = (temp_r11 + temp_r0_2) * 4;
                    temp_f2_2 = (*(f32*)((char*)(var_r10)  + 0x8) * temp_f5) + temp_f4 + (temp_f0 * ((*(f32*)((char*)(var_r9)  + 0x8) * temp_f2) + temp_f1));
                    *(f32 *)((char *)(u32)temp_r7_2 + temp_r0_3) = *(f32 *)((char *)(u32)temp_r7_2 + temp_r0_3) + temp_f2_2;
                    temp_r7_3 = *(u32*)((char*)(arg2)  + 0x0);
                    temp_r0_4 = (temp_r30 + (temp_r11 * *(u32*)((char*)(arg2)  + 0xc))) * 4;
                    *(f32 *)((char *)(u32)temp_r7_3 + temp_r0_4) = *(f32 *)((char *)(u32)temp_r7_3 + temp_r0_4) + temp_f2_2;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            temp_f2_3 = *(f32*)((char*)(var_r9)  + 0x0);
            var_r8 += 1;
            temp_f1_2 = *(f32*)((char*)(var_r9)  + 0x4);
            temp_f3 = *(f32*)((char*)(var_r9)  + 0x8);
            temp_r7_4 = *(u32*)((char*)(arg2)  + 0x0);
            temp_f2_4 = (*(f32*)((char*)(var_r10)  + 0x8) * *(f32*)((char*)(var_r9)  + 0x18)) + ((*(f32*)((char*)(var_r10)  + 0x0) * *(f32*)((char*)(var_r9)  + 0x10)) + (*(f32*)((char*)(var_r10)  + 0x4) * *(f32*)((char*)(var_r9)  + 0x14)));
            temp_f1_3 = temp_f0 * ((temp_f3 * temp_f3) + ((temp_f2_3 * temp_f2_3) + (temp_f1_2 * temp_f1_2)));
            temp_r0_5 = (temp_r11 + (temp_r11 * *(u32*)((char*)(arg2)  + 0xc))) * 4;
            var_r9 = (void *)((char*)(void *)((char*)var_r9 + 0x30));
            var_r10 = (void *)((char*)(void *)((char*)var_r10 + 0x10));
            *(f32 *)((char *)(u32)temp_r7_4 + temp_r0_5) = *(f32 *)((char *)(u32)temp_r7_4 + temp_r0_5) + (temp_f2_4 + temp_f1_3);
        } while (var_r8 < (s32) *(void**)((char*)(arg1)  + 0x0));
    }
}
void fn_1_2A129C(void *arg0, void *arg1, void *arg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 var_r6;
    u8 temp_r0;
    void *var_r4;
    void *var_r7;

    temp_r0 = *(u8*)((char*)(arg0)  + 0x18);
    if ((((s32) ((temp_r0 << 0x1A) & 0xC0000000) >> 0x1F) | ((s32) ((temp_r0 << 0x18) & 0xC0000000) >> 0x1F)) == 0) {
        var_r7 = *(void **)((char*)(arg1)  + 0x4);
        var_r6 = *(u32*)((char*)(arg1)  + 0x0) - 1;
        var_r4 = *(void **)((char*)(arg1)  + 0x8);
        do {
            var_r6 -= 1;
            temp_f2 = *(f32 *)((char *)arg2 + *(u32 *)((char *)var_r7 + 0x24) * 4);
            *(f32*)((char*)(arg0)  + 0x70) = (f32) ((temp_f2 * *(f32 *)((char *)var_r4 + 0x0)) + *(f32*)((char*)(arg0)  + 0x70));
            *(f32*)((char*)(arg0)  + 0x74) = (f32) ((temp_f2 * *(f32 *)((char *)var_r4 + 0x4)) + *(f32*)((char*)(arg0)  + 0x74));
            temp_f1 = *(f32*)((char*)(var_r4)  + 0x8);
            var_r4 = (void *)((char*)(void *)((char*)var_r4 + 0x10));
            *(f32*)((char*)(arg0)  + 0x78) = (f32) ((temp_f2 * temp_f1) + *(f32*)((char*)(arg0)  + 0x78));
            temp_f2_2 = *(f32*)((char*)(arg0)  + 0xa4) * *(f32 *)((char *)arg2 + *(u32 *)((char *)var_r7 + 0x24) * 4);
            *(f32*)((char*)(arg0)  + 0x60) = (f32) ((temp_f2_2 * *(f32 *)((char *)var_r7 + 0x0)) + *(f32*)((char*)(arg0)  + 0x60));
            *(f32*)((char*)(arg0)  + 0x64) = (f32) ((temp_f2_2 * *(f32 *)((char *)var_r7 + 0x4)) + *(f32*)((char*)(arg0)  + 0x64));
            temp_f1_2 = *(f32*)((char*)(var_r7)  + 0x8);
            var_r7 = (void *)((char*)(void *)((char*)var_r7 + 0x30));
            *(f32*)((char*)(arg0)  + 0x68) = (f32) ((temp_f2_2 * temp_f1_2) + *(f32*)((char*)(arg0)  + 0x68));
        } while (var_r6 >= 0);
    }
}

}
