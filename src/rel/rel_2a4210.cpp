// REL unit .text 0x2A4210..0x2A4664 (carved from auto/tu_2a4210):
// ctor fn_1_2A4210 / dtor fn_1_2A425C (fn_1_236D24(ptr at
// +0x34), fn_1_236F64(arg0)*(+4),0xD)); fn_1_2A42F8 per-entry
// determinant accumulation into *(arg0+0x34) array;
// fn_1_2A45E4 scaled vec3 by indexed *(arg1+0x34) float.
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

extern f32 lbl_1_data_37A48;
extern f32 lbl_1_data_37B44;


extern "C" {
void * fn_1_2A4210(void *arg0);
void * fn_1_2A425C(void *arg0, s16 arg1);
void fn_1_2A42F8(void *arg0, void *arg1);
void fn_1_2A45E4(void *arg0, void *arg1, void *arg2, void *arg3);
void fn_1_236D24(void *p);
void fn_1_236F64(void *self, unsigned index, int flags);
void fn_1_2574E0(void* arg0_, u32 arg1, s32 arg2);
s32 fn_1_2A4A60(void* self);
s32 fn_1_2A4ABC(void *, s32);
s32 fn_1_2A5008(void *, void *);

void * fn_1_2A4210(void *arg0) {
    fn_1_2A4A60(arg0);
    *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37B44;
    *(u32*)((char*)(arg0)  + 0x2c) = 0;
    *(u32*)((char*)(arg0)  + 0x30) = 0;
    *(u32*)((char*)(arg0)  + 0x34) = 0;
    return arg0;
}
void * fn_1_2A425C(void *arg0, s16 arg1) {
    if (arg0 != NULL) {
        *(void**)((char*)(arg0)  + 0x0) = &lbl_1_data_37B44;
        if ((((void *)((char*)arg0 + 0x2C)) != 0) && (((void *)((char*)arg0 + 0x2C)) != NULL) && (((void *)((char*)arg0 + 0x2C)) != NULL) && (((void *)((char*)arg0 + 0x2C)) != NULL) && ((u32) *(u32*)((char*)(arg0)  + 0x34) != 0U)) {
            fn_1_236D24(*(void **)((char *)arg0 + 0x34));
        }
        fn_1_2A4ABC((void*)(arg0), 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0, (u32)(*(s32 *)((char *)arg0 + 0x4)), 0xD);
        }
    }
    return arg0;
}
void fn_1_2A42F8(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    s32 var_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *var_r6;

    fn_1_2574E0((void *)((char*)arg0 + 0x2C), (s32)(*(s32*)((char*)(arg1)  + 0x4)), (s32)(&lbl_1_data_37A48));
    var_r3 = 0;
    temp_r4 = *(void **)((char*)(arg1)  + 0x8);
    var_r6 = temp_r4;
loop_2:
    if (var_r6 != (void *)((char *)temp_r4 + (*(u32 *)((char *)arg1 + 0x4) << 7))) {
        temp_r5 = *(void **)((char*)(*(void**)((char*)(var_r6) + 0x8)) + 0x18);
        temp_r4_2 = *(void **)((char*)(*(void**)((char*)(var_r6) + 0xc)) + 0x18);
        temp_f2 = *(f32*)((char*)(var_r6)  + 0x20);
        temp_f7 = temp_f2 - *(f32*)((char*)(temp_r5)  + 0x30);
        temp_f27 = *(f32*)((char*)(var_r6)  + 0x18);
        temp_f10 = temp_f2 - *(f32*)((char*)(temp_r4_2)  + 0x30);
        temp_f3 = *(f32*)((char*)(var_r6)  + 0x28);
        temp_f9 = temp_f3 - *(f32*)((char*)(temp_r5)  + 0x38);
        temp_f25 = *(f32*)((char*)(var_r6)  + 0x14);
        temp_f12 = temp_f3 - *(f32*)((char*)(temp_r4_2)  + 0x38);
        temp_f5 = *(f32*)((char*)(var_r6)  + 0x24);
        temp_f26 = *(f32*)((char*)(var_r6)  + 0x10);
        temp_f8 = temp_f5 - *(f32*)((char*)(temp_r5)  + 0x34);
        temp_f11 = temp_f5 - *(f32*)((char*)(temp_r4_2)  + 0x34);
        temp_f31 = (temp_f7 * temp_f25) - (temp_f8 * temp_f26);
        temp_f29 = (temp_f11 * temp_f27) - (temp_f12 * temp_f25);
        temp_f0 = (temp_f9 * temp_f26) - (temp_f7 * temp_f27);
        temp_f13 = (temp_f8 * temp_f27) - (temp_f9 * temp_f25);
        temp_f28 = (temp_f12 * temp_f26) - (temp_f10 * temp_f27);
        temp_f5_2 = (temp_f10 * temp_f25) - (temp_f11 * temp_f26);
        temp_f30 = (*(f32*)((char*)(temp_r5)  + 0x140) * temp_f31) + ((*(f32*)((char*)(temp_r5)  + 0x120) * temp_f13) + (*(f32*)((char*)(temp_r5)  + 0x130) * temp_f0));
        temp_f17 = (*(f32*)((char*)(temp_r5)  + 0x148) * temp_f31) + ((*(f32*)((char*)(temp_r5)  + 0x128) * temp_f13) + (*(f32*)((char*)(temp_r5)  + 0x138) * temp_f0));
        temp_f6 = (*(f32*)((char*)(temp_r5)  + 0x144) * temp_f31) + ((*(f32*)((char*)(temp_r5)  + 0x124) * temp_f13) + (*(f32*)((char*)(temp_r5)  + 0x134) * temp_f0));
        temp_f20 = *(f32*)((char*)(temp_r4_2)  + 0x148);
        temp_f31_2 = (temp_f17 * temp_f7) - (temp_f30 * temp_f9);
        temp_f1 = *(f32*)((char*)(temp_r4_2)  + 0x144);
        temp_f23 = temp_f17 * temp_f8;
        temp_f13_2 = *(f32*)((char*)(temp_r4_2)  + 0xa4);
        temp_f2_2 = (*(f32*)((char*)(temp_r4_2)  + 0x128) * temp_f29) + (*(f32*)((char*)(temp_r4_2)  + 0x138) * temp_f28);
        temp_f28_2 = *(f32*)((char*)(temp_r5)  + 0xa4);
        temp_f0_2 = (*(f32*)((char*)(temp_r4_2)  + 0x124) * temp_f29) + (*(f32*)((char*)(temp_r4_2)  + 0x134) * temp_f28);
        temp_f17_2 = (*(f32*)((char*)(temp_r4_2)  + 0x140) * temp_f5_2) + ((*(f32*)((char*)(temp_r4_2)  + 0x120) * temp_f29) + (*(f32*)((char*)(temp_r4_2)  + 0x130) * temp_f28));
        var_r6 = (void *)((char*)(void *)((char*)var_r6 + 0x80));
        temp_f4 = (temp_f1 * temp_f5_2) + temp_f0_2;
        temp_f2_3 = (temp_f20 * temp_f5_2) + temp_f2_2;
        *(f32 *)((char *)(*(void **)((char *)arg0 + 0x34)) + var_r3) = (temp_f27 * ((temp_f17_2 * temp_f11) - (temp_f4 * temp_f10))) + ((temp_f26 * ((temp_f4 * temp_f12) - (temp_f2_3 * temp_f11))) + (temp_f25 * ((temp_f2_3 * temp_f10) - (temp_f17_2 * temp_f12)))) + ((temp_f27 * ((temp_f30 * temp_f8) - (temp_f6 * temp_f7))) + ((temp_f26 * ((temp_f6 * temp_f9) - temp_f23)) + (temp_f25 * temp_f31_2)) + (temp_f28_2 + temp_f13_2));
        var_r3 += 4;
        goto loop_2;
    }
    fn_1_2A5008(arg0, arg1);
}
void fn_1_2A45E4(void *arg0, void *arg1, void *arg2, void *arg3) {
    f32 temp_f3;
    f32 var_f0;

    if ((u8) *(void**)((char*)(arg3)  + 0x14) != 0) {
        var_f0 = 0.01f;
    } else {
        var_f0 = *(f32*)((char*)(arg2)  + 0x60) * *(f32*)((char*)(arg2)  + 0x64);
    }
    temp_f3 = (-(1.0f + var_f0) * *(f32*)((char*)(arg3)  + 0x10)) / *(f32 *)((char *)(*(void **)((char *)arg1 + 0x34)) + *(u32 *)((char *)arg2 + 0x70) * 4);
    *(f32*)((char*)(arg0)  + 0x0) = (f32) (temp_f3 * *(f32*)((char*)(arg2)  + 0x10));
    *(f32*)((char*)(arg0)  + 0x4) = (f32) (temp_f3 * *(f32 *)((char *)arg2 + 0x14));
    *(f32*)((char*)(arg0)  + 0x8) = (f32) (temp_f3 * *(f32*)((char*)(arg2)  + 0x18));
}

}
