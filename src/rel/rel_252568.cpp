// REL unit .text 0x252568..0x2526B8: fn_1_252568 stamps
// vtable lbl_1_data_3CF0 then lbl_1_data_35400 at +0,
// arg1 at +0xC, 0x550 at +8; fn_1_252590 replaces bytes
// <0x21 in the fn_1_23960C(arg1) string with 0x80;
// fn_1_2525DC replaces 0x80 bytes in the arg1 (r4) string
// with 0x20; fn_1_252604 is the rolling-hash compare
// (fn_1_2526B8 shape) returning hash != computed;
// fn_1_25269C returns the +4 words unequal.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern char lbl_1_data_35400[];
extern char lbl_1_data_3CF0[];
extern u32 lbl_1_bss_6688C;
extern s8 lbl_1_bss_66890;

struct HashObj {
    char pad0[4];
    u32 hash;
};

extern "C" {
void fn_1_252568(void* arg0, void* arg1);
char* fn_1_252590(void* arg0, void* arg1);
void fn_1_2525DC(void* arg0, u8* arg1);
s32 fn_1_252604(HashObj* self, const s8* str);
s32 fn_1_25269C(void* arg0, void* arg1);
char* fn_1_23960C(const char* text);
}

extern "C" void fn_1_252568(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_35400;
    *(void**)(arg0 + 0xC) = arg1;
    *(void**)(arg0 + 8) = (void*)0x550;
}

extern "C" char* fn_1_252590(void* arg0, void* arg1) {
    (void)arg0;
    char* str = (char*)fn_1_23960C((const char*)arg1);
    for (u8* p = (u8*)str; *p != 0; p++) {
        if (*p < 0x21) {
            *p = 0x80;
        }
    }
    return str;
}

extern "C" void fn_1_2525DC(void* arg0, u8* arg1) {
    (void)arg0;
    for (u8* p = arg1; (s8)*p != 0; p++) {
        if (*p == 0x80) {
            *p = 0x20;
        }
    }
}

extern "C" s32 fn_1_252604(HashObj* self, const s8* str) {
    if (lbl_1_bss_66890 == 0) {
        lbl_1_bss_66890 = 1;
        lbl_1_bss_6688C = 0x7FFFFFFF;
    }
    u32 h = 0;
    for (; *str != 0; str++) {
        h = h * 16 + (u32)(s32)*str;
        u32 top = h & 0xF0000000u;
        if (top != 0) {
            h ^= top >> 24;
        }
        h &= ~top;
    }
    return self->hash != h % lbl_1_bss_6688C;
}

extern "C" s32 fn_1_25269C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    return *(u32*)(arg1 + 4) != *(u32*)(arg0 + 4);
}
