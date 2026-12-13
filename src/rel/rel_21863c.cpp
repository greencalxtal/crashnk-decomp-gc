// REL unit .text 0x21863C..0x2186F4: lazily builds and returns pooled
// values through fn_80054328 over a string/data table. Same shape as rel_19bc50.cpp.

typedef unsigned int u32;

extern "C" {
u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_5D8F0;
extern u32 lbl_1_bss_5D8F4;
extern char lbl_1_data_30AB8[];

u32 fn_1_21863C() {
    char* base = lbl_1_data_30AB8;
    if (lbl_1_bss_5D8F0 == 0)
        lbl_1_bss_5D8F0 = fn_80054328(base + 0x6C, base + 0x4C, base + 0x5C, 4);
    return lbl_1_bss_5D8F0;
}

u32 fn_1_218698() {
    char* base = lbl_1_data_30AB8;
    if (lbl_1_bss_5D8F4 == 0)
        lbl_1_bss_5D8F4 = fn_80054328(base + 0xAC, base + 0x9C, base + 0xA4, 2);
    return lbl_1_bss_5D8F4;
}

}
