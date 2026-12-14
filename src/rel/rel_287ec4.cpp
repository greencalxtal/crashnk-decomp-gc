// REL unit .text 0x287EC4..0x288068: constructor:
// fn_1_2349E8(arg0), vt chain at +0x14 (3CF0, 3655C,
// then 364FC+0x1C) and at +0 (364FC), arg1 at +0x1C,
// zero words +0x20..+0x5C and +0x74..+0x7C, float at
// +0x60 from lbl_1_rodata_1AD48, init sub-objects at
// +0x38/+0x44/+0x50, fill two entries at *(arg0+0x40)
// with ceil(*(double*)lbl_1_rodata_1AD50) and its
// difference from 1AD48, then +0x5C/+0x60 from the
// same ceil, +0x64=1, +0x68/+0x6C=0. Returns arg0.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_364FC[];
extern char lbl_1_data_3655C[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1AD48;
extern double lbl_1_rodata_1AD50;

extern "C" {
void* fn_1_287EC4(void* arg0, void* arg1);
void fn_1_2349E8(void* self);
void fn_1_288DF0(void* self, int n, void* a, void* b);
void fn_1_288E64(void* self, int n);
double ceil(double x);
}

extern "C" void* fn_1_287EC4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    s32 i;
    f32 base = lbl_1_rodata_1AD48;
    fn_1_2349E8(arg0_);
    *(void**)(arg0 + 0x14) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0x14) = lbl_1_data_3655C;
    *(void**)arg0 = lbl_1_data_364FC;
    *(void**)(arg0 + 0x14) = lbl_1_data_364FC + 0x1C;
    *(void**)(arg0 + 0x1C) = arg1;
    *(s32*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x38) = 0;
    *(s32*)(arg0 + 0x3C) = 0;
    *(s32*)(arg0 + 0x40) = 0;
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x48) = 0;
    *(s32*)(arg0 + 0x4C) = 0;
    *(s32*)(arg0 + 0x50) = 0;
    *(s32*)(arg0 + 0x54) = 0;
    *(s32*)(arg0 + 0x58) = 0;
    *(f32*)(arg0 + 0x60) = base;
    *(s32*)(arg0 + 0x74) = 0;
    *(s32*)(arg0 + 0x78) = 0;
    *(s32*)(arg0 + 0x7C) = 0;
    fn_1_288DF0(arg0 + 0x38, 2, lbl_1_data_364FC + 0x1C,
                lbl_1_data_364FC);
    fn_1_288E64(arg0 + 0x44, 2);
    fn_1_288E64(arg0 + 0x50, 2);
    for (i = 0; i < 2; i++) {
        f32 v = (f32)ceil(lbl_1_rodata_1AD50);
        char* entry = *(char**)(arg0 + 0x40) + i * 8;
        *(s32*)entry = (s32)v;
        *(f32*)(entry + 4) = base - v;
    }
    {
        f32 v = (f32)ceil(lbl_1_rodata_1AD50);
        *(s32*)(arg0 + 0x5C) = (s32)v;
        *(f32*)(arg0 + 0x60) = base - v;
    }
    *(s32*)(arg0 + 0x64) = 1;
    *(u8*)(arg0 + 0x6C) = 0;
    *(s32*)(arg0 + 0x68) = 0;
    return arg0_;
}
