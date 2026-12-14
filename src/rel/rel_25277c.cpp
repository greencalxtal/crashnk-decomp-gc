// REL unit .text 0x25277C..0x2528A4: fn_1_25277C frees the
// string at +0 through fn_1_236D24 when non-null (and
// zeroes it), then stores arg1 at +4; fn_1_2527CC frees
// +0 the same way, stores fn_1_23960C(arg1) at +0, and
// stores the rolling hash of arg1 modulo
// lbl_1_bss_6688C at +4.

typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern u32 lbl_1_bss_6688C;
extern s8 lbl_1_bss_66890;

extern "C" {
void fn_1_25277C(void* arg0, void* arg1);
void fn_1_2527CC(void* arg0, const s8* arg1);
void fn_1_236D24(void* p);
char* fn_1_23960C(const char* text);
}

extern "C" void fn_1_25277C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 0) != 0) {
        fn_1_236D24(*(void**)(arg0 + 0));
        *(void**)(arg0 + 0) = 0;
    }
    *(void**)(arg0 + 4) = arg1;
}

extern "C" void fn_1_2527CC(void* arg0_, const s8* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(void**)(arg0 + 0) != 0) {
        fn_1_236D24(*(void**)(arg0 + 0));
    }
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
}
