// REL unit .text 0x28F4A8..0x28FD10 region:
// fn_1_28F4A8 ctor: fn_1_287BB4(arg0), vt
// lbl_1_data_369A4, fields from rodata/BSS floats
// and cos/sin of lbl_1_rodata_1B068, three
// fn_1_2396A0 matrix builds from lbl_1_bss_68B90.
// fn_1_28F814 clone: allocate 0x2B0, copy-construct
// via fn_1_28F944, fn_1_232258(made+8), then for
// each entry of arg0's +0x290 list call slot 0x2C
// (entry,made), fn_1_28F0F0(result,made), and
// append the result to made+0x288; tail fields
// from lbl_1_bss_68C50.
// fn_1_28F944 copy ctor: fn_1_28FC98 base copy,
// vt 369A4, field copies and fn_1_2396A0 matrices
// (scales are the leftover f1 floats at each call:
// src+0x9C, src+0x108, src+0x1B4, src+0x1B4).
// fn_1_28FC98: fn_1_28FD10(arg0), vt 36454, copy
// +0x14..+0x28 fields from arg1.

typedef signed int s32;
typedef float f32;
typedef double f64;

extern char lbl_1_data_36454[];
extern char lbl_1_data_369A4[];
extern float lbl_1_rodata_1B060[];
extern double lbl_1_rodata_1B068[];
extern float lbl_1_rodata_1B070[];
extern float lbl_1_rodata_1B074[];
extern float lbl_1_rodata_1B078[];
extern float lbl_1_rodata_1B07C[];
extern float lbl_1_bss_66D3C;
extern float lbl_1_bss_68B90[];
extern float lbl_1_bss_68C00[];
extern float lbl_1_bss_68C50[];
extern float lbl_1_bss_68C70[];

typedef void* (*Slot2CFn)(void* self, void* arg);

extern "C" {
void* fn_1_28F4A8(void* arg0);
void* fn_1_28F814(void* arg0);
void* fn_1_28F944(void* arg0, void* arg1);
void* fn_1_28FC98(void* arg0, void* arg1);

void fn_1_287BB4(void* self);
void fn_1_2396A0(void* out, void* src, s32 size, f32 scale);
void* fn_1_236D64(s32 size, s32 align);
void fn_1_232258(void* p);
void fn_1_28F0F0(void* obj, void* arg);
void fn_1_23A1C8(void* vec, void* pos, s32 one, void** item);
void fn_1_278570(void* vec, void* src);
void fn_1_28FD10(void* arg0);
double cos(double x);
double sin(double x);
}

static inline void copyWords(char* dst, char* src, s32 off,
                             s32 count) {
    s32 i;
    for (i = 0; i < count; i++) {
        *(s32*)(dst + off + i * 4) = *(s32*)(src + off + i * 4);
    }
}

extern "C" void* fn_1_28F4A8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 uninit;
    f32 sinv;
    f32 zero = lbl_1_rodata_1B060[0];
    fn_1_287BB4(arg0_);
    *(void**)arg0 = lbl_1_data_369A4;
    *(f32*)(arg0 + 0x30) = zero;
    *(f32*)(arg0 + 0x34) = zero;
    *(f32*)(arg0 + 0x38) = zero;
    *(f32*)(arg0 + 0x40) = (f32)cos(lbl_1_rodata_1B068[0]);
    *(f32*)(arg0 + 0x50) = zero;
    *(f32*)(arg0 + 0x54) = lbl_1_rodata_1B070[0];
    *(f32*)(arg0 + 0x58) = zero;
    *(f32*)(arg0 + 0x5C) = uninit;
    sinv = (f32)sin(lbl_1_rodata_1B068[0]);
    *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x50) * sinv;
    *(f32*)(arg0 + 0x54) = *(f32*)(arg0 + 0x54) * sinv;
    *(f32*)(arg0 + 0x58) = *(f32*)(arg0 + 0x58) * sinv;
    *(f32*)(arg0 + 0x60) = zero;
    *(f32*)(arg0 + 0x64) = zero;
    *(f32*)(arg0 + 0x68) = zero;
    *(f32*)(arg0 + 0x70) = zero;
    *(f32*)(arg0 + 0x74) = zero;
    *(f32*)(arg0 + 0x78) = zero;
    *(f32*)(arg0 + 0x80) = zero;
    *(f32*)(arg0 + 0x84) = zero;
    *(f32*)(arg0 + 0x88) = zero;
    *(f32*)(arg0 + 0x90) = zero;
    *(f32*)(arg0 + 0x94) = zero;
    *(f32*)(arg0 + 0x98) = zero;
    *(s32*)(arg0 + 0xA0) = 0;
    *(f32*)(arg0 + 0xA4) = lbl_1_rodata_1B070[0];
    fn_1_2396A0(arg0 + 0xB0, lbl_1_bss_68B90, 0x30, zero);
    copyWords(arg0, (char*)lbl_1_bss_68C00, 0xE0, 12);
    *(f32*)(arg0 + 0x150) = zero;
    *(f32*)(arg0 + 0x154) = zero;
    *(f32*)(arg0 + 0x158) = zero;
    *(f32*)(arg0 + 0x160) = (f32)cos(lbl_1_rodata_1B068[0]);
    *(f32*)(arg0 + 0x170) = zero;
    *(f32*)(arg0 + 0x174) = zero;
    *(f32*)(arg0 + 0x178) = zero;
    *(f32*)(arg0 + 0x17C) = uninit;
    sinv = (f32)sin(lbl_1_rodata_1B068[0]);
    *(f32*)(arg0 + 0x170) = *(f32*)(arg0 + 0x170) * sinv;
    *(f32*)(arg0 + 0x174) = *(f32*)(arg0 + 0x174) * sinv;
    *(f32*)(arg0 + 0x178) = *(f32*)(arg0 + 0x178) * sinv;
    *(f32*)(arg0 + 0x180) = zero;
    *(f32*)(arg0 + 0x184) = zero;
    *(f32*)(arg0 + 0x188) = zero;
    *(f32*)(arg0 + 0x190) = zero;
    *(f32*)(arg0 + 0x194) = zero;
    *(f32*)(arg0 + 0x198) = zero;
    *(s32*)(arg0 + 0x1A4) = 0;
    *(f32*)(arg0 + 0x1AC) = zero;
    *(f32*)(arg0 + 0x1B0) = lbl_1_rodata_1B070[0];
    *(f32*)(arg0 + 0x1B4) = lbl_1_rodata_1B074[0];
    *(f32*)(arg0 + 0x1B8) = lbl_1_rodata_1B078[0];
    fn_1_2396A0(arg0 + 0x1C0, lbl_1_bss_68B90, 0x30,
                lbl_1_rodata_1B078[0]);
    fn_1_2396A0(arg0 + 0x1F0, lbl_1_bss_68B90, 0x30,
                lbl_1_rodata_1B078[0]);
    *(f32*)(arg0 + 0x220) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x224) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x228) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x22C) = uninit;
    *(f32*)(arg0 + 0x230) = lbl_1_bss_68C70[0];
    *(f32*)(arg0 + 0x240) = lbl_1_bss_68C70[4];
    *(f32*)(arg0 + 0x244) = lbl_1_bss_68C70[5];
    *(f32*)(arg0 + 0x248) = lbl_1_bss_68C70[6];
    *(f32*)(arg0 + 0x24C) = lbl_1_bss_68C70[7];
    *(f32*)(arg0 + 0x250) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x254) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x258) = lbl_1_bss_66D3C;
    *(f32*)(arg0 + 0x25C) = uninit;
    *(f32*)(arg0 + 0x260) = lbl_1_bss_68C70[0];
    *(f32*)(arg0 + 0x270) = lbl_1_bss_68C70[4];
    *(f32*)(arg0 + 0x274) = lbl_1_bss_68C70[5];
    *(f32*)(arg0 + 0x278) = lbl_1_bss_68C70[6];
    *(f32*)(arg0 + 0x27C) = lbl_1_bss_68C70[7];
    *(f32*)(arg0 + 0x280) = lbl_1_rodata_1B07C[0];
    *(s32*)(arg0 + 0x288) = 0;
    *(s32*)(arg0 + 0x28C) = 0;
    *(s32*)(arg0 + 0x290) = 0;
    *(s32*)(arg0 + 0x294) = 0;
    *(f32*)(arg0 + 0x2A0) = lbl_1_bss_68C50[0];
    *(f32*)(arg0 + 0x2A4) = lbl_1_bss_68C50[1];
    *(f32*)(arg0 + 0x2A8) = lbl_1_bss_68C50[2];
    *(f32*)(arg0 + 0x2AC) = lbl_1_bss_68C50[3];
    return arg0_;
}

extern "C" void* fn_1_28F814(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* made = (char*)fn_1_236D64(0x2B0, 8);
    void** p;
    s32 count;
    s32 i;
    *(s32*)(made + 4) = 0x2B0;
    if (made != 0) {
        fn_1_28F944(made, arg0_);
    }
    fn_1_232258(made + 8);
    *(s32*)(made + 0x28C) = 0;
    p = *(void***)(arg0 + 0x290);
    count = *(s32*)(arg0 + 0x28C);
    for (i = 0; i < count; i++) {
        void* item = *p;
        void* result = ((Slot2CFn*)(*(char**)item))[11](item,
                                                        made);
        fn_1_28F0F0(result, made);
        fn_1_23A1C8(made + 0x288,
                    *(char**)(made + 0x290) +
                        *(s32*)(made + 0x28C) * 4,
                    1, &result);
        p += 1;
    }
    *(f32*)(made + 0x60) = lbl_1_bss_68C50[0];
    *(f32*)(made + 0x64) = lbl_1_bss_68C50[1];
    *(f32*)(made + 0x68) = lbl_1_bss_68C50[2];
    *(f32*)(made + 0x6C) = lbl_1_bss_68C50[3];
    *(f32*)(made + 0x70) = lbl_1_bss_68C50[0];
    *(f32*)(made + 0x74) = lbl_1_bss_68C50[1];
    *(f32*)(made + 0x78) = lbl_1_bss_68C50[2];
    *(f32*)(made + 0x7C) = lbl_1_bss_68C50[3];
    *(f32*)(made + 0x80) = lbl_1_rodata_1B060[0];
    *(f32*)(made + 0x84) = lbl_1_rodata_1B060[0];
    *(f32*)(made + 0x88) = lbl_1_rodata_1B060[0];
    *(f32*)(made + 0x90) = lbl_1_rodata_1B060[0];
    *(f32*)(made + 0x94) = lbl_1_rodata_1B060[0];
    *(f32*)(made + 0x98) = lbl_1_rodata_1B060[0];
    *(s32*)(made + 0x28) = *(s32*)(arg0 + 0x28);
    return made;
}

extern "C" void* fn_1_28F944(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    fn_1_28FC98(arg0_, arg1_);
    *(void**)arg0 = lbl_1_data_369A4;
    copyWords(arg0, arg1, 0x30, 5);
    copyWords(arg0, arg1, 0x50, 22);
    fn_1_2396A0(arg0 + 0xB0, arg1 + 0xB0, 0x30,
                *(f32*)(arg1 + 0x9C));
    copyWords(arg0, arg1, 0xE0, 12);
    fn_1_2396A0(arg0 + 0x120, arg1 + 0x120, 0x30,
                *(f32*)(arg1 + 0x108));
    copyWords(arg0, arg1, 0x150, 5);
    copyWords(arg0, arg1, 0x170, 19);
    fn_1_2396A0(arg0 + 0x1C0, arg1 + 0x1C0, 0x30,
                *(f32*)(arg1 + 0x1B4));
    fn_1_2396A0(arg0 + 0x1F0, arg1 + 0x1F0, 0x30,
                *(f32*)(arg1 + 0x1B4));
    copyWords(arg0, arg1, 0x220, 5);
    copyWords(arg0, arg1, 0x240, 9);
    copyWords(arg0, arg1, 0x270, 6);
    fn_1_278570(arg0 + 0x288, arg1 + 0x288);
    *(s32*)(arg0 + 0x294) = *(s32*)(arg1 + 0x294);
    copyWords(arg0, arg1, 0x2A0, 4);
    return arg0_;
}

extern "C" void* fn_1_28FC98(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    fn_1_28FD10(arg0_);
    *(void**)arg0 = lbl_1_data_36454;
    *(f32*)(arg0 + 0x14) = *(f32*)(arg1 + 0x14);
    *(s32*)(arg0 + 0x18) = *(s32*)(arg1 + 0x18);
    *(s32*)(arg0 + 0x1C) = *(s32*)(arg1 + 0x1C);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x20);
    *(s32*)(arg0 + 0x24) = *(s32*)(arg1 + 0x24);
    *(s32*)(arg0 + 0x28) = *(s32*)(arg1 + 0x28);
    return arg0_;
}
