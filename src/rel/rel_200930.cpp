// REL unit .text 0x200930-0x200AEC: fn_1_200930, the field setup of the
// vvFireSFX2 meta class (init argument of its getMetaObject).

typedef signed int s32;

extern "C" {
extern char lbl_1_data_2D030[];
extern void* lbl_1_bss_5B5C8;
extern void* lbl_1_bss_5A584;
extern void* lbl_1_bss_5BD9C;
extern char* lbl_802329D0;
extern const float lbl_1_rodata_175A0;
extern const float lbl_1_rodata_175A4;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, const void* names, const void* slots, const void* offsets, s32 first);
void fn_8001F2FC(void* field, s32 value);
void fn_8003A1D4(void* f, float v);
void* fn_800575B0(void* arg);
}

extern "C" void fn_1_200930(void) {
    char* data = lbl_1_data_2D030;
    void* meta = lbl_1_bss_5B5C8;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x80, 8);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_1_bss_5A584 == 0)
        lbl_1_bss_5A584 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_1_bss_5A584;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_1_bss_5BD9C == 0)
        lbl_1_bss_5BD9C = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_1_bss_5BD9C;

    f = (char*)fn_80056674(meta, n + 3);
    fn_8003A1D4(f, lbl_1_rodata_175A0);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 4);
    fn_8003A1D4(f, lbl_1_rodata_175A4);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 5);
    fn_8003A1D4(f, lbl_1_rodata_175A4);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 6);
    fn_8001F2FC(f, 1);
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 7);
    fn_8001F2FC(f, 1);
    f[0x26] = 0;

    fn_80056738(meta, data + 0xFC, data + 0x11C, data + 0x13C, n);
}
