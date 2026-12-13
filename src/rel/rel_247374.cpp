// REL unit .text 0x247374..0x247B5C region (through
// fn_1_247B5C): fn_1_247374 serializes the geometric
// primitive (BEGIN_PRIMITIVE pair, fn_1_24C418, GEOMETRY,
// CONVEX flag ==0x400, fn_1_24C39C, END_PRIMITIVE);
// fn_1_247518 parses it (fn_1_24C69C, GEOMETRY resolve via
// fn_1_254E00, CONVEX gate >=0x8C, fn_1_2919C0 camera build
// with the 68C00 default floats overwritten by arg0 fields,
// fn_1_24C62C); fn_1_2477B4 warns on large/concave geometry;
// fn_1_2479C4 frees the solver struct sub-objects;
// fn_1_247B5C zeroes/defaults the solver struct. Arguments
// checked against the retail registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern s32 lbl_1_bss_66474;
extern char lbl_1_bss_68C00[];
extern char lbl_1_rodata_18454[];
extern char lbl_1_rodata_18530[];
extern char lbl_1_rodata_186A8[];
extern char lbl_1_rodata_186BC[];
extern float lbl_1_rodata_18550;
extern char lbl_1_rodata_18554[];
extern char lbl_1_rodata_1856C[];
extern char lbl_1_rodata_18580[];
extern char lbl_1_rodata_18594[];
extern float lbl_1_rodata_185C0;
extern float lbl_1_rodata_185C4;
extern float lbl_1_rodata_185C8;
extern float lbl_1_rodata_185E0;
extern float lbl_1_rodata_185E8;
extern float lbl_1_rodata_186A4;
extern char lbl_1_rodata_186CC[];
extern char lbl_1_rodata_186D8[];
extern char lbl_1_rodata_186E0[];
extern char lbl_1_rodata_186F0[];
extern float lbl_1_rodata_18720[];
extern char lbl_1_rodata_18724[];
extern float lbl_1_rodata_18738;
extern char lbl_1_rodata_1873C[];
extern char lbl_1_rodata_18778[];
extern float lbl_1_rodata_187B0;
extern char lbl_1_rodata_187B4[];
extern float lbl_1_rodata_187F4;
extern char lbl_1_rodata_187F8[];
extern float lbl_1_rodata_1884C;
extern float lbl_1_rodata_18850;

extern "C" {
void fn_1_247374(void* arg0, void* arg1);
void fn_1_247518(void* arg0, void* arg1);
s32 fn_1_2477B4(void* arg0, void* arg1);
s32* fn_1_2479C4(s32* arg0, s16 arg1);
s32* fn_1_247B5C(s32* arg0);
void fn_1_252930(void* out, const char* str, int n, ...);
void* fn_1_2561E8(void* self, void* str);
void fn_1_2528AC(void* str, int n);
void fn_1_256A7C(void* self, int n);
void fn_1_256DA8(void* self, void* val);
void fn_1_256AE4(void* self, s32 val);
void fn_1_24C418(void* arg0, void* arg1, s32 depth);
void fn_1_24C39C(void* arg0, void* arg1);
void fn_1_255FD4(void* a, void* b);
void fn_1_2417E0(void* a, void* b);
void fn_1_24C69C(void* a, void* b);
void fn_1_25585C(void* a, void* b);
void* fn_1_253268(void* a, void* b);
void* fn_1_254E00(void* a, void* b);
void fn_1_2417DC(void* msg);
void fn_1_2557A8(void* a, u8* out);
void fn_1_255EA8(void* a, f32* out);
void* fn_1_2919C0(void* self, void* cs, void* a, void* b, s32 zero,
                  f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7,
                  f32 f8, f32 f9, f32 f10, f32 f11, f32 f12);
void fn_1_24C62C(void* a, void* b, void* c);
void fn_1_23FA88(void* list, void* a, void* b);
s32 fn_1_2418B4(void* a, void* b);
u8 fn_1_23FA04(void* list);
void fn_1_23F88C(void* list, void* msg);
u8 fn_1_2BA824(void* a, f32 v);
u8 fn_1_2B8118(void* a, void* b, int one, int zero);
void fn_1_247D70(void* self, ...);
void fn_1_247E40(void* self);
void fn_1_247DAC(void* a, int zero);
void fn_1_247EC0(void* a, int zero);
void fn_1_236D24(void* p);
void fn_80006E00(void* arg0);
}

extern "C" void fn_1_247374(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    u32 buf38[3];
    u32 buf2C[3];
    fn_1_252930(buf38, lbl_1_rodata_186BC, 0);
    fn_1_252930(buf2C, lbl_1_rodata_186A8, 0);
    void* p = fn_1_2561E8(arg1, buf38);
    p = fn_1_2561E8(p, buf2C);
    fn_1_256DA8(p, *(void**)(arg0 + 0x14));
    fn_1_2528AC(buf2C, -1);
    fn_1_2528AC(buf38, -1);
    fn_1_256A7C(arg1, 0);
    s32 temp_r5 = *(s32*)((char*)arg1 + 0x78);
    *(s32*)((char*)arg1 + 0x78) = temp_r5 + 1;
    fn_1_24C418(arg0_, arg1, temp_r5);
    u32 buf20[3];
    fn_1_252930(buf20, lbl_1_rodata_186CC, 0);
    p = fn_1_2561E8(arg1, buf20);
    fn_1_256DA8(p, *(void**)(*(char**)(arg0 + 0x154) + 0x14));
    fn_1_2528AC(buf20, -1);
    fn_1_256A7C(arg1, 0);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_186D8, 0);
    void* temp_r5_2 = *(void**)(arg0 + 0x150);
    s32 temp_r30 = *(s32*)((char*)temp_r5_2 + 0x14);
    p = fn_1_2561E8(arg1, buf14);
    fn_1_256AE4(p, temp_r30 == 0x400);
    fn_1_2528AC(buf14, -1);
    fn_1_256A7C(arg1, 0);
    fn_1_24C39C(arg0_, arg1);
    *(s32*)((char*)arg1 + 0x78) = *(s32*)((char*)arg1 + 0x78) - 1;
    u32 buf8[3];
    fn_1_252930(buf8, lbl_1_rodata_186E0, 1);
    fn_1_2561E8(arg1, buf8);
    fn_1_2528AC(buf8, -1);
    fn_1_256A7C(arg1, 0);
}

extern "C" void fn_1_247518(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_255FD4(arg1, arg0 + 0x18);
    fn_1_2417E0(arg0_, arg0 + 0x18);
    fn_1_24C69C(arg0_, arg1);
    u32 buf2C[3];
    fn_1_252930(buf2C, lbl_1_rodata_186CC, 0);
    fn_1_25585C(arg1, buf2C);
    fn_1_2528AC(buf2C, -1);
    fn_1_255FD4(arg1, arg0 + 0x18);
    *(void**)(arg0 + 0x154) = fn_1_254E00(
        *(void**)(*(char**)(*(char**)(*(char**)(arg0 + 0xF4) + 0xF0) + 0xF0) +
                  0xF0),
        arg0 + 0x18);
    if (*(void**)(arg0 + 0x154) == 0) {
        fn_1_2417DC(lbl_1_rodata_186F0);
    }
    s32 var_r5 = 0x400;
    if (*(s32*)((char*)arg1 + 8) >= 0x8C) {
        u32 buf20[3];
        fn_1_252930(buf20, lbl_1_rodata_186D8, 0);
        fn_1_25585C(arg1, buf20);
        fn_1_2528AC(buf20, -1);
        u8 flag10;
        fn_1_2557A8(arg1, &flag10);
        var_r5 = flag10 != 0 ? 0x400 : 4;
    }
    char cs[0x58];
    *(u8*)(cs + 0x54) = 1;
    *(s32*)(cs + 0x40 - 0x40) = 0;
    *(s32*)(cs + 4) = 0;
    {
        f32* src = (f32*)lbl_1_bss_68C00;
        *(f32*)(cs + 0x10) = src[0];
        *(f32*)(cs + 0x14) = src[1];
        *(f32*)(cs + 0x18) = src[2];
        *(f32*)(cs + 0x1C) = src[3];
        *(f32*)(cs + 0x20) = src[4];
        *(f32*)(cs + 0x24) = src[5];
        *(f32*)(cs + 0x28) = src[6];
        *(f32*)(cs + 0x2C) = src[7];
        *(f32*)(cs + 0x30) = src[8];
        *(f32*)(cs + 0x34) = src[9];
        *(f32*)(cs + 0x38) = src[10];
        *(f32*)(cs + 0x3C) = src[11];
    }
    *(f32*)(cs + 0x50) = lbl_1_rodata_18720[0];
    *(u8*)(cs + 0x54) = var_r5 == 0x400;
    *(void**)(cs + 4) = *(void**)(*(char**)(arg0 + 0x154) + 0xF4);
    *(f32*)(cs + 0x10) = *(f32*)(arg0 + 0x100);
    *(f32*)(cs + 0x14) = *(f32*)(arg0 + 0x104);
    *(f32*)(cs + 0x18) = *(f32*)(arg0 + 0x108);
    *(f32*)(cs + 0x1C) = *(f32*)(arg0 + 0x10C);
    *(f32*)(cs + 0x20) = *(f32*)(arg0 + 0x110);
    *(f32*)(cs + 0x24) = *(f32*)(arg0 + 0x114);
    *(f32*)(cs + 0x28) = *(f32*)(arg0 + 0x118);
    *(f32*)(cs + 0x2C) = *(f32*)(arg0 + 0x11C);
    *(f32*)(cs + 0x30) = *(f32*)(arg0 + 0x120);
    *(f32*)(cs + 0x34) = *(f32*)(arg0 + 0x124);
    *(f32*)(cs + 0x38) = *(f32*)(arg0 + 0x128);
    *(f32*)(cs + 0x3C) = *(f32*)(arg0 + 0x12C);
    *(f32*)(cs + 0x50) = *(f32*)(arg0 + 0xF8);
    {
        f32* src = (f32*)lbl_1_bss_68C00;
        *(void**)(arg0 + 0x150) = fn_1_2919C0(
            *(void**)(*(char**)(arg0 + 0xF4) + 0x100), cs,
            lbl_1_rodata_18720, lbl_1_bss_68C00, 0,
            src[11], src[10], src[9], src[8], src[7], src[6], src[5],
            src[4], src[3], src[2], src[1], src[0]);
    }
    char* temp150 = *(char**)(arg0 + 0x150);
    *(void**)(temp150 + 0x54) = *(void**)(arg0 + 0x140);
    fn_1_24C62C(arg0_, arg1, temp150);
    u32 buf14[3];
    fn_1_252930(buf14, lbl_1_rodata_186E0, 0);
    fn_1_25585C(arg1, buf14);
    fn_1_2528AC(buf14, -1);
}

extern "C" s32 fn_1_2477B4(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FA88(arg1, lbl_1_rodata_18724, *(void**)(arg0 + 0x14));
    char* obj150 = *(char**)(arg0 + 0x150);
    void* temp_r28 = *(void**)(obj150 + 0x1E0);
    f32 d0 = *(f32*)(obj150 + 0x30) - *(f32*)(obj150 + 0x20);
    f32 d1 = *(f32*)(obj150 + 0x34) - *(f32*)(obj150 + 0x24);
    f32 d2 = *(f32*)(obj150 + 0x38) - *(f32*)(obj150 + 0x28);
    if (*(s32*)(obj150 + 0x14) == 0x400) {
        if (d0 >= lbl_1_rodata_18738 || d1 >= lbl_1_rodata_18738 ||
            d2 >= lbl_1_rodata_18738) {
            fn_1_23F88C(arg1, lbl_1_rodata_1873C);
            fn_1_23F88C(arg1, lbl_1_rodata_18778);
        }
    } else {
        u8 temp_r29 = fn_1_2BA824(temp_r28, lbl_1_rodata_187B0);
        char buf[0xA0];
        fn_1_247B5C((s32*)buf);
        *(s32*)(buf + 0x10) = 0;
        *(s32*)(buf + 0x14) = 0;
        *(s32*)(buf + 0x20) = 0;
        fn_1_247D70(buf + 0x28);
        fn_1_247E40(buf + 0x34);
        *(s32*)(buf + 0x44) = 0;
        *(s32*)(buf + 0x50) = 0;
        fn_1_247D70(buf + 0x58);
        *(s32*)(buf + 0x70) = 0;
        *(u8*)(buf + 0x74) = 0;
        *(u8*)(buf + 0x75) = 0;
        *(s32*)(buf + 0) = 0;
        *(u8*)(buf + 0x68) = 0;
        *(s32*)(buf + 0x64) = -1;
        *(s32*)(buf + 0x6C) = -1;
        *(s32*)(buf + 0x78) = 0;
        *(s32*)(buf + 0x7C) = 0;
        *(s32*)(buf + 0x80) = 0;
        *(s32*)(buf + 0x84) = 0;
        *(s32*)(buf + 0x88) = 0;
        *(s32*)(buf + 0x8C) = 0;
        *(s32*)(buf + 0x90) = 0;
        *(s32*)(buf + 0x94) = 0;
        u8 temp_r29_2 = fn_1_2B8118(temp_r28, (s32*)buf, 1, 0);
        if (temp_r29 != 0 && temp_r29_2 != 0) {
            fn_1_23F88C(arg1, lbl_1_rodata_187B4);
        }
        if (temp_r29_2 == 0) {
            char* obj150b = *(char**)(arg0 + 0x150);
            if (*(f32*)(obj150b + 0x134) > lbl_1_rodata_187F4 &&
                (*(u8*)(*(char**)(obj150b + 0x18) + 0x18) & 0x20) == 0) {
                fn_1_23F88C(arg1, lbl_1_rodata_187F8);
            }
        }
        fn_1_2479C4((s32*)buf, -1);
    }
    return fn_1_23FA04(arg1) == 0;
}

extern "C" s32* fn_1_2479C4(s32* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        if ((arg0 + 0x58) != 0 && (arg0 + 0x58) != 0 && (arg0 + 0x58) != 0) {
            fn_1_247DAC(arg0 + 0x58, 0);
        }
        if ((arg0 + 0x4C) != 0 && (arg0 + 0x4C) != 0 && (arg0 + 0x4C) != 0 &&
            (arg0 + 0x4C) != 0 && *(void**)(arg0 + 0x54) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x54));
        }
        if ((arg0 + 0x40) != 0 && (arg0 + 0x40) != 0 && (arg0 + 0x40) != 0 &&
            (arg0 + 0x40) != 0 && *(void**)(arg0 + 0x48) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x48));
        }
        if ((arg0 + 0x34) != 0 && (arg0 + 0x34) != 0 && (arg0 + 0x34) != 0) {
            fn_1_247EC0(arg0 + 0x34, 0);
        }
        if ((arg0 + 0x28) != 0 && (arg0 + 0x28) != 0 && (arg0 + 0x28) != 0) {
            fn_1_247DAC(arg0 + 0x28, 0);
        }
        if ((arg0 + 0x1C) != 0 && (arg0 + 0x1C) != 0 &&
            *(void**)(arg0 + 0x24) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x24));
        }
        if ((arg0 + 0x10) != 0 && (arg0 + 0x10) != 0 && (arg0 + 0x10) != 0 &&
            (arg0 + 0x10) != 0 && *(void**)(arg0 + 0x18) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x18));
        }
        if ((arg0 + 4) != 0 && (arg0 + 4) != 0 && (arg0 + 4) != 0 &&
            (arg0 + 4) != 0 && *(void**)(arg0 + 0xC) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0xC));
        }
        if (arg1 > 0) {
            fn_80006E00(arg0_);
        }
    }
    return arg0_;
}

extern "C" s32* fn_1_247B5C(s32* arg0_) {
    char* arg0 = (char*)arg0_;
    *(s32*)(arg0 + 0x04) = 0;
    *(s32*)(arg0 + 0x08) = 0;
    *(s32*)(arg0 + 0x0C) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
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
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    *(f32*)(arg0 + 0x98) = lbl_1_rodata_187B0;
    *(f32*)(arg0 + 0x9C) = lbl_1_rodata_1884C;
    *(f32*)(arg0 + 0xA0) = lbl_1_rodata_18850;
    *(s32*)(arg0 + 0x08) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    fn_1_247D70(arg0 + 0x28, &lbl_1_rodata_18850, &lbl_1_rodata_1884C,
                &lbl_1_rodata_187B0, lbl_1_rodata_1884C, lbl_1_rodata_187B0);
    fn_1_247E40(arg0 + 0x34);
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x50) = 0;
    fn_1_247D70(arg0 + 0x58);
    *(s32*)(arg0 + 0x70) = 0;
    *(u8*)(arg0 + 0x74) = 0;
    *(u8*)(arg0 + 0x75) = 0;
    *(s32*)(arg0 + 0x00) = 0;
    *(u8*)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0x64) = -1;
    *(s32*)(arg0 + 0x6C) = -1;
    *(s32*)(arg0 + 0x78) = 0;
    *(s32*)(arg0 + 0x7C) = 0;
    *(s32*)(arg0 + 0x80) = 0;
    *(s32*)(arg0 + 0x84) = 0;
    *(s32*)(arg0 + 0x88) = 0;
    *(s32*)(arg0 + 0x8C) = 0;
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0x94) = 0;
    return arg0_;
}
