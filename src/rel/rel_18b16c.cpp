// REL unit .text 0x18B16C-0x18B1E4 (fn_1_18B16C): reads the metaobject count,
// registers a two-entry name table and four-field record with fn_80056738.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments; register
// allocation differs.

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_4A0A4;
extern u8 lbl_1_data_20160[];
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, const char* name, s32 count);
extern void fn_80056738(void* object, void* a, void* b, void* c, s32 value);
}

extern "C" void fn_1_18B16C(void) {
    void* meta = lbl_1_bss_4A0A4;
    u8* base = lbl_1_data_20160;
    s32 count = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(base + 0x5A4), 2);
    fn_80056738(meta, base + 0x5AC, base + 0x5B4, base + 0x5BC, count);
}
