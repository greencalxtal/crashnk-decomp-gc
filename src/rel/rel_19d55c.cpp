// REL unit .text 0x19D55C..0x19D5D4: field group of the global meta object
// (bss 4AB50) under the data table at lbl_1_data_23188.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef long s32;

extern "C" void* lbl_1_bss_4AB50;
extern "C" char lbl_1_data_23188[];
extern "C" s32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, s32 count);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);

extern "C" void fn_1_19D55C() {
    void* obj = lbl_1_bss_4AB50;
    s32 value = fn_80056B18(obj);
    fn_800566BC(obj, lbl_1_data_23188 + 0xA94, 1);
    fn_80056738(obj, lbl_1_data_23188 + 0xA98, lbl_1_data_23188 + 0xA9C, lbl_1_data_23188 + 0xAA0, value);
}
