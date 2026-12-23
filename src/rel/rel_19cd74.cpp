// REL unit .text 0x19CD74..0x19CDEC: field group of the global meta object
// (bss 4AB40) under the data table at lbl_1_data_23188.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef long s32;

extern "C" void* lbl_1_bss_4AB40;
extern "C" char lbl_1_data_23188[];
extern "C" s32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, s32 count);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);

extern "C" void fn_1_19CD74() {
    void* obj = lbl_1_bss_4AB40;
    s32 value = fn_80056B18(obj);
    fn_800566BC(obj, lbl_1_data_23188 + 0xA4C, 1);
    fn_80056738(obj, lbl_1_data_23188 + 0xA50, lbl_1_data_23188 + 0xA54, lbl_1_data_23188 + 0xA58, value);
}
