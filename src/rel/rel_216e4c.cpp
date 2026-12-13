// REL unit .text 0x216E4C..0x216F94: fn_1_216E4C applies the reverb
// preset selected at +0x60 (registering/unregistering the AuxA
// callback as +0x310 changes), then fn_1_213C84(arg0);
// fn_1_216F14 resets the reverb state and registers nothing.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

struct ReverbRow {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
};

extern "C" {
void AXRegisterAuxACallback(void* callback, void* context);
void AXFXReverbHiInitDpl2(void* ctx, void* a, void* b, f32 v);
void fn_80194AE0(void* ctx, ReverbRow* row, s32 offset, f32 v);
void fn_80193C8C(void* a, void* b);
void fn_1_213C84(void* arg0);
void AXFXReverbHiCallbackDpl2();
void fn_1_216DEC();
void fn_1_216E0C();
extern ReverbRow lbl_1_rodata_17798[];
extern float lbl_1_rodata_177E8;
extern float lbl_1_rodata_177EC;
}

extern "C" void fn_1_216E4C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    if ((*(u32*)(arg0 + 8) & 0x10) != 0) {
        s32 idx = *(s32*)(arg0 + 0x60);
        if (idx == 0) {
            if (*(s32*)(arg0 + 0x310) != 0) {
                AXRegisterAuxACallback(0, 0);
            }
        } else {
            ReverbRow* row = &lbl_1_rodata_17798[idx];
            *(f32*)(arg0 + 0x2FC) = row->f0;
            *(f32*)(arg0 + 0x300) = row->f1;
            *(f32*)(arg0 + 0x304) = row->f2;
            *(f32*)(arg0 + 0x308) = row->f3;
            *(f32*)(arg0 + 0x30C) = row->f4;
            fn_80194AE0(arg0 + 0xA4, row, idx * 0x14, row->f3);
            if (*(s32*)(arg0 + 0x310) == 0) {
                AXRegisterAuxACallback((void*)AXFXReverbHiCallbackDpl2, arg0 + 0xA4);
            }
        }
        *(s32*)(arg0 + 0x310) = *(s32*)(arg0 + 0x60);
    }
    fn_1_213C84(arg0_);
}

extern "C" s32 fn_1_216F14(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_80193C8C((void*)fn_1_216DEC, (void*)fn_1_216E0C);
    *(u8*)(arg0 + 0x2F8) = 0;
    *(f32*)(arg0 + 0x304) = lbl_1_rodata_177E8;
    *(f32*)(arg0 + 0x30C) = lbl_1_rodata_177E8;
    *(f32*)(arg0 + 0x308) = lbl_1_rodata_177E8;
    *(f32*)(arg0 + 0x2FC) = lbl_1_rodata_177E8;
    *(f32*)(arg0 + 0x300) = lbl_1_rodata_177EC;
    AXFXReverbHiInitDpl2(arg0 + 0xA4, &lbl_1_rodata_177EC, &lbl_1_rodata_177E8, lbl_1_rodata_177E8);
    AXRegisterAuxACallback(0, 0);
    *(s32*)(arg0 + 0x310) = 0;
    return 1;
}
