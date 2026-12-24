// main_rel unit .text 0x133FB4-0x1340A0
//
// fn_1_133FB4 and fn_1_13402C: parse a text value (arg 3) with sscanf into
// the 4 (resp. 3) words at arg 1; return 1 when the lookup (fn_8003D81C) gives
// 0, else 0. Formats are the rodata strings at lbl_1_data_17B20/17B14.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
s32 fn_8003D81C(void* a, void* b);
int sscanf(const char* s, const char* fmt, ...);
extern char lbl_1_data_17B14[];
extern char lbl_1_data_17B20[];
}

extern "C" s32 fn_1_133FB4(u8* out, void* a, void* b, const char* text) {
    s32 ok = 0;

    if (fn_8003D81C(a, b) == 0) {
        sscanf(text, lbl_1_data_17B20, out, out + 4, out + 8, out + 0xC);
        ok = 1;
    }
    return ok;
}

extern "C" s32 fn_1_13402C(u8* out, void* a, void* b, const char* text) {
    s32 ok = 0;

    if (fn_8003D81C(a, b) == 0) {
        sscanf(text, lbl_1_data_17B14, out, out + 4, out + 8);
        ok = 1;
    }
    return ok;
}
