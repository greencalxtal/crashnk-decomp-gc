// REL unit .text 0x232FF8..0x23327C: fn_1_232FF8 tears down the
// descriptor chain (33E04 level, +0x90/+0x10 subobjects, final
// 3CF0, then fn_1_236F64 with 0x13 for a positive flag);
// fn_1_2330B0 copies the source descriptor's vectors into the
// destination at +0x20/+0x50 and again at +0xA0/+0xD0, installing
// the 33E04/33DF8 vtables and clearing the bytes at +0x110.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

extern char lbl_1_data_33DF8[];
extern char lbl_1_data_33E04[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_232FF8(void* arg0, s16 arg1);
void* fn_1_2330B0(void* dst, void* src);
void fn_1_236F64(void* p, void* size, int n);
}

extern "C" void* fn_1_232FF8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33E04;
        *(void**)(arg0 + 0x90) = lbl_1_data_33DF8;
        *(void**)(arg0 + 0x90) = lbl_1_data_3CF0;
        *(void**)(arg0 + 0x10) = lbl_1_data_33DF8;
        *(void**)(arg0 + 0x10) = lbl_1_data_3CF0;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2330B0(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    s32 w4 = *(s32*)(src + 4);
    f32 f25 = *(f32*)(src + 0x10);
    f32 f26 = *(f32*)(src + 0x14);
    f32 f27 = *(f32*)(src + 0x18);
    f32 f28 = *(f32*)(src + 0x1C);
    f32 f29 = *(f32*)(src + 0x20);
    f32 f30 = *(f32*)(src + 0x24);
    f32 f31 = *(f32*)(src + 0x28);
    f32 f13 = *(f32*)(src + 0x2C);
    f32 f12 = *(f32*)(src + 0x30);
    f32 f11 = *(f32*)(src + 0x40);
    f32 f10 = *(f32*)(src + 0x44);
    f32 f9 = *(f32*)(src + 0x48);
    f32 f8 = *(f32*)(src + 0x4C);
    f32 f7 = *(f32*)(src + 0x50);
    f32 f6 = *(f32*)(src + 0x54);
    f32 f5 = *(f32*)(src + 0x58);
    f32 f4 = *(f32*)(src + 0x5C);
    f32 f3 = *(f32*)(src + 0x60);
    f32 f2 = *(f32*)(src + 0x64);
    f32 f1 = *(f32*)(src + 0x68);
    f32 f0 = *(f32*)(src + 0x6C);
    s32 w70 = *(s32*)(src + 0x70);
    *(void**)(dst + 0) = lbl_1_data_3CF0;
    *(void**)(dst + 0) = lbl_1_data_33E04;
    *(void**)(dst + 0x10) = lbl_1_data_3CF0;
    *(s32*)(dst + 0x14) = w4;
    *(void**)(dst + 0x10) = lbl_1_data_33DF8;
    *(f32*)(dst + 0x20) = f25;
    *(f32*)(dst + 0x24) = f26;
    *(f32*)(dst + 0x28) = f27;
    *(f32*)(dst + 0x2C) = f28;
    *(f32*)(dst + 0x30) = f29;
    *(f32*)(dst + 0x34) = f30;
    *(f32*)(dst + 0x38) = f31;
    *(f32*)(dst + 0x3C) = f13;
    *(f32*)(dst + 0x40) = f12;
    *(f32*)(dst + 0x50) = f11;
    *(f32*)(dst + 0x54) = f10;
    *(f32*)(dst + 0x58) = f9;
    *(f32*)(dst + 0x5C) = f8;
    *(f32*)(dst + 0x60) = f7;
    *(f32*)(dst + 0x64) = f6;
    *(f32*)(dst + 0x68) = f5;
    *(f32*)(dst + 0x6C) = f4;
    *(f32*)(dst + 0x70) = f3;
    *(f32*)(dst + 0x74) = f2;
    *(f32*)(dst + 0x78) = f1;
    *(f32*)(dst + 0x7C) = f0;
    *(s32*)(dst + 0x80) = w70;
    *(void**)(dst + 0x90) = lbl_1_data_3CF0;
    *(s32*)(dst + 0x94) = w4;
    *(void**)(dst + 0x90) = lbl_1_data_33DF8;
    *(f32*)(dst + 0xA0) = f25;
    *(f32*)(dst + 0xA4) = f26;
    *(f32*)(dst + 0xA8) = f27;
    *(f32*)(dst + 0xAC) = f28;
    *(f32*)(dst + 0xB0) = f29;
    *(f32*)(dst + 0xB4) = f30;
    *(f32*)(dst + 0xB8) = f31;
    *(f32*)(dst + 0xBC) = f13;
    *(f32*)(dst + 0xC0) = f12;
    *(f32*)(dst + 0xD0) = f11;
    *(f32*)(dst + 0xD4) = f10;
    *(f32*)(dst + 0xD8) = f9;
    *(f32*)(dst + 0xDC) = f8;
    *(f32*)(dst + 0xE0) = f7;
    *(f32*)(dst + 0xE4) = f6;
    *(f32*)(dst + 0xE8) = f5;
    *(f32*)(dst + 0xEC) = f4;
    *(f32*)(dst + 0xF0) = f3;
    *(f32*)(dst + 0xF4) = f2;
    *(f32*)(dst + 0xF8) = f1;
    *(f32*)(dst + 0xFC) = f0;
    *(s32*)(dst + 0x100) = w70;
    *(u8*)(dst + 0x110) = 0;
    *(u8*)(dst + 0x111) = 0;
    return dst_;
}
