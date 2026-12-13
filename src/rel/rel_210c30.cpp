// REL unit .text 0x210C30..0x210C8C: lazily builds and returns pooled
// values through fn_80054328 over a string/data table. Same shape as rel_19bc50.cpp.

typedef unsigned int u32;

extern "C" {
u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_5D438;
extern char lbl_1_data_2F010[];

u32 fn_1_210C30() {
    char* base = lbl_1_data_2F010;
    if (lbl_1_bss_5D438 == 0)
        lbl_1_bss_5D438 = fn_80054328(base + 0x320, base + 0x544, base + 0x568, 9);
    return lbl_1_bss_5D438;
}

}
