// REL unit .text 0x2528AC..0x252A18: fn_1_2528AC releases
// a string-handle triple ({char* at +0, hash at +4, flag
// byte at +8}): frees +0 through fn_1_236D24 when
// non-null, and when arg1 (s16) > 0 frees the triple
// through fn_1_236F64(arg0,0xC,0x1A); returns arg0.
// fn_1_252910 stores 0 at +0, arg1 at +4, (arg2==1) byte
// at +8. fn_1_252930 duplicates arg1 into +0, stores its
// rolling hash at +4 and (arg2==1) at +8, returns arg0.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

extern u32 lbl_1_bss_6688C;
extern s8 lbl_1_bss_66890;

extern "C" {
void* fn_1_2528AC(void* arg0, s16 arg1);
void fn_1_252910(void* arg0, void* arg1, s32 arg2);
void* fn_1_252930(void* arg0, const s8* arg1, s32 arg2);
void fn_1_236D24(void* p);
void fn_1_236F64(void* p, u32 size, int align);
char* fn_1_23960C(const char* text);
}

extern "C" void* fn_1_2528AC(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        if (*(void**)(arg0 + 0) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0));
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, 0xC, 0x1A);
        }
    }
    return arg0_;
}

extern "C" void fn_1_252910(void* arg0_, void* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = 0;
    *(void**)(arg0 + 4) = arg1;
    *(u8*)(arg0 + 8) = arg2 == 1 ? 1 : 0;
}

extern "C" void* fn_1_252930(void* arg0_, const s8* arg1, s32 arg2) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = fn_1_23960C((const char*)arg1);
    if (lbl_1_bss_66890 == 0) {
        lbl_1_bss_66890 = 1;
        lbl_1_bss_6688C = 0x7FFFFFFF;
    }
    const s8* str = arg1;
    u32 h = 0;
    for (; *str != 0; str++) {
        h = h * 16 + (u32)(s32)*str;
        u32 top = h & 0xF0000000u;
        if (top != 0) {
            h ^= top >> 24;
        }
        h &= ~top;
    }
    *(u32*)(arg0 + 4) = h % lbl_1_bss_6688C;
    *(u8*)(arg0 + 8) = arg2 == 1 ? 1 : 0;
    return arg0_;
}
