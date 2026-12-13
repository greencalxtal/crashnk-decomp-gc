// REL unit .text 0x2110A0..0x2110FC: lazily builds and returns pooled
// values through fn_80054328 over a string/data table. Same shape as rel_19bc50.cpp.

typedef unsigned int u32;

extern "C" {
u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_5D474;
extern char lbl_1_data_2F010[];

u32 fn_1_2110A0() {
    char* base = lbl_1_data_2F010;
    if (lbl_1_bss_5D474 == 0)
        lbl_1_bss_5D474 = fn_80054328(base + 0x8D8, base + 0x898, base + 0x8B8, 8);
    return lbl_1_bss_5D474;
}

}
