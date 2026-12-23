// REL unit .text 0x1F7E54..0x1F7EFC: field registration of vvSSSoftSprite2Array.

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;

extern "C" {
extern void* lbl_1_bss_59E38;
extern char lbl_1_data_2BEF8[];
extern u32 lbl_80233B44;
s32 fn_80056B18(void* meta, void* names);
void fn_800566BC(void* meta, void* names, s32 count);
u8* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 base);
void fn_8006D7D4();

#pragma opt_propagation off
void fn_1_1F7E54() {
    char* d = lbl_1_data_2BEF8;
    void* meta = lbl_1_bss_59E38;
    s32 base = fn_80056B18(meta, d);
    fn_800566BC(meta, d + 0x1DC, 2);
    u8* f = fn_80056674(meta, base + 1);
    if (lbl_80233B44 == 0) fn_8006D7D4();    // fills lbl_80233B44
    *(u32*)(f + 0x3C) = lbl_80233B44;
    fn_80056738(meta, d + 0x200, d + 0x208, d + 0x210, base);
}
}
