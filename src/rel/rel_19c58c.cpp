// REL unit .text 0x19C58C..0x19C604: fills the field group of the global meta
// object (bss 4AB24) under the data table at lbl_1_data_23188.
// Names are placeholders: only offsets, symbols and callees are verified.

typedef long s32;

extern "C" void* lbl_1_bss_4AB24;
extern "C" char lbl_1_data_23188[];
extern "C" s32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* table, s32 count);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, s32 value);

extern "C" void fn_1_19C58C() {
    void* obj = lbl_1_bss_4AB24;
    char* d = lbl_1_data_23188;
    s32 value = fn_80056B18(obj);
    fn_800566BC(obj, d + 0x9B4, 4);
    fn_80056738(obj, d + 0x9D0, d + 0x9E0, d + 0x9F0, value);
}
