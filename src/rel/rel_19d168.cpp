// REL unit .text 0x19D168..0x19D1E0: field group of the global meta object
// (bss 4AB48) under the data table at lbl_1_data_23188.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef long s32;

extern "C" void* lbl_1_bss_4AB48;
extern "C" char lbl_1_data_23188[];
extern "C" s32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, s32 count);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);

extern "C" void fn_1_19D168() {
    void* obj = lbl_1_bss_4AB48;
    s32 value = fn_80056B18(obj);
    fn_800566BC(obj, lbl_1_data_23188 + 0xA70, 1);
    fn_80056738(obj, lbl_1_data_23188 + 0xA74, lbl_1_data_23188 + 0xA78, lbl_1_data_23188 + 0xA7C, value);
}
