// REL unit .text 0x2102B8..0x210314: lazily builds and returns pooled
// values through fn_80054328 over a string/data table. Same shape as rel_19bc50.cpp.

typedef unsigned int u32;

extern "C" {
u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_5D40C;
extern char lbl_1_data_2F010[];

u32 fn_1_2102B8() {
    char* base = lbl_1_data_2F010;
    if (lbl_1_bss_5D40C == 0)
        lbl_1_bss_5D40C = fn_80054328(base + 0x320, base + 0x3CC, base + 0x3E4, 6);
    return lbl_1_bss_5D40C;
}

}
