// REL unit .text 0x1DB8EC..0x1DB994 (VV rendering: vvCarSmoke meta fields).
typedef unsigned char u8;
typedef signed short s16;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_54288;
extern char lbl_1_data_284F8[];
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);

void fn_1_X001DB8EC() {
    void* m = lbl_1_bss_54288;
    char* str = lbl_1_data_284F8;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xC, 2);
    u8* f = fn_80056674(m, idx);
    *(s16*)(f + 0x14) = 4;
    f[0x26] = 0;
    fn_80056674(m, idx + 1)[0x26] = 0;
    fn_80056738(m, str + 0x2C, str + 0x34, str + 0x3C, idx);
}
}
