// main_rel unit .text 0x44FA8-0x45678
#include "global.h"

extern "C" {
extern char lbl_1_data_5BA8[];
extern char lbl_1_data_6118[];
extern char lbl_1_data_6124[];
extern s32 lbl_1_bss_EA04;
extern s32 lbl_1_bss_EA08;
void* fn_1_4B4AC(const char* a, s32 b);
void* fn_1_4C084(const char* msg);
s32 fn_8003D81C(const void* a, const void* b);
s32 fn_8007DEFC(void* v);
s32 fn_1_44A1C(s32 a);
s32 fn_1_44CD0(s32 a);
u8 fn_1_4B5BC(const char* a, s32 b);
void fn_1_4BC60(const char* a, s32 b);

s32 fn_1_44FA8(const char* option) {
    char* base = lbl_1_data_5BA8;
    void* value = fn_1_4B4AC(option, 0);
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4d0)) == 0) {
        return 1;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4d8)) == 0) {
        return 2;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4e0)) == 0) {
        return 3;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4e8)) == 0) {
        return 4;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4f0)) == 0) {
        return 5;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x4f8)) == 0) {
        return 6;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x500)) == 0) {
        return 7;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x508)) == 0) {
        return 8;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x50c)) == 0) {
        return 9;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x510)) == 0) {
        return 10;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x518)) == 0) {
        return 11;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x524)) == 0) {
        return 12;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x52c)) == 0) {
        return 13;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x534)) == 0) {
        return 14;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x540)) == 0) {
        return 15;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x548)) == 0) {
        return 16;
    }
    return 1;
}

s32 fn_1_4522C(const char* option) {
    char* base = lbl_1_data_5BA8;
    void* value = fn_1_4B4AC(option, 0);
    if (fn_8003D81C(value, fn_1_4C084(base + 0x554)) == 0) {
        return 1;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x558)) == 0) {
        return 2;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x560)) == 0) {
        return 3;
    }
    if (fn_8003D81C(value, fn_1_4C084(base + 0x568)) == 0) {
        return 4;
    }
    return 0;
}

s32 fn_1_45300(const char* option) {
    void* value = fn_1_4B4AC(option, 0);
    if (fn_8003D81C(value, fn_1_4C084(lbl_1_data_6118)) != 0) {
        return fn_8007DEFC(value);
    }
    return 0;
}

s32 fn_1_45364(void) {
    lbl_1_bss_EA04 = fn_1_44A1C(1);
    lbl_1_bss_EA08 = fn_1_44CD0(1);
    return 0;
}

s32 fn_1_453A4(void) {
    char* base = lbl_1_data_5BA8;
    u32 options1 = lbl_1_bss_EA04;
    fn_1_4BC60(base + 0x30c, (options1 >> 12) & 1);
    fn_1_4BC60(base + 0x31c, (options1 >> 4) & 1);
    fn_1_4BC60(base + 0x328, (options1 >> 3) & 1);
    fn_1_4BC60(base + 0x338, (options1 >> 1) & 1);
    fn_1_4BC60(base + 0x344, (options1 >> 2) & 1);
    fn_1_4BC60(base + 0x354, (options1 >> 13) & 1);
    fn_1_4BC60(base + 0x364, (options1 >> 17) & 1);
    fn_1_4BC60(base + 0x374, (options1 >> 16) & 1);
    fn_1_4BC60(base + 0x384, (options1 >> 15) & 1);
    fn_1_4BC60(base + 0x394, (options1 >> 18) & 1);
    fn_1_4BC60(base + 0x3a0, (options1 >> 19) & 1);
    fn_1_4BC60(base + 0x3b0, (options1 >> 9) & 1);
    fn_1_4BC60(base + 0x3c0, (options1 >> 8) & 1);
    fn_1_4BC60(base + 0x3cc, (options1 >> 7) & 1);
    fn_1_4BC60(base + 0x3dc, (options1 >> 14) & 1);
    u32 options2 = lbl_1_bss_EA08;
    fn_1_4BC60(base + 0x3ec, (options2 >> 12) & 1);
    fn_1_4BC60(base + 0x3f8, (options2 >> 4) & 1);
    fn_1_4BC60(base + 0x404, (options2 >> 3) & 1);
    fn_1_4BC60(base + 0x414, (options2 >> 1) & 1);
    fn_1_4BC60(base + 0x420, (options2 >> 6) & 1);
    fn_1_4BC60(base + 0x430, (options2 >> 2) & 1);
    fn_1_4BC60(base + 0x440, (options2 >> 17) & 1);
    fn_1_4BC60(base + 0x450, (options2 >> 16) & 1);
    fn_1_4BC60(base + 0x45c, (options2 >> 15) & 1);
    fn_1_4BC60(base + 0x46c, (options2 >> 18) & 1);
    fn_1_4BC60(base + 0x478, (options2 >> 20) & 1);
    fn_1_4BC60(base + 0x488, (options2 >> 19) & 1);
    fn_1_4BC60(base + 0x498, (options2 >> 8) & 1);
    fn_1_4BC60(base + 0x4a4, (options2 >> 7) & 1);
    fn_1_4BC60(base + 0x4b4, (options2 >> 5) & 1);
    fn_1_4BC60(base + 0x4c4, (options2 >> 11) & 1);
    return 0;
}

s32 fn_1_45560(void) {
    u32 flags = fn_1_44A1C(1);
    u8 on = (flags & 0x1F8000) && (flags & 0xFFE07FFF) && (flags & 0x1DC1FE);
    if (on == fn_1_4B5BC(lbl_1_data_6124, 0)) {
        return 0;
    }
    fn_1_4BC60(lbl_1_data_6124, on);
    return 1;
}

s32 fn_1_455F4(void) {
    u32 flags = fn_1_44CD0(1);
    u8 on = (flags & 0x1F8000) && (flags & 0xFFE07FFF);
    if (on == fn_1_4B5BC(lbl_1_data_6124, 0)) {
        return 0;
    }
    fn_1_4BC60(lbl_1_data_6124, on);
    return 1;
}
}
