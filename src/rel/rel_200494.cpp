// REL unit .text 0x200494-0x20056C: fn_1_200494, the field setup of the
// vvFireSFX25 meta class (init argument of its getMetaObject).

typedef signed int s32;

extern "C" {
extern char lbl_1_data_2D030[];
extern void* lbl_1_bss_5B5BC;
extern void* lbl_1_bss_5A928;
extern char* lbl_802329D0;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_80056738(void* meta, const void* names, const void* slots, const void* offsets, s32 first);
void fn_8001F2FC(void* field, s32 value);
void* fn_800575B0(void* arg);
}

extern "C" void fn_1_200494(void) {
    char* data = lbl_1_data_2D030;
    void* meta = lbl_1_bss_5B5BC;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x2C, 2);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_1_bss_5A928 == 0)
        lbl_1_bss_5A928 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_1_bss_5A928;

    fn_8001F2FC(fn_80056674(meta, n + 1), 1);
    fn_80056738(meta, data + 0x50, data + 0x58, data + 0x60, n);
}
