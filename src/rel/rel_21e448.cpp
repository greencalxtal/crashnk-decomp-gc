// REL unit .text 0x21E448..0x21E4D8: fn_1_21E448, meta field registration of
// the class built by fn_1_21E2A8.

typedef long s32;

extern "C" {
extern void* lbl_1_bss_5E584;
extern char lbl_1_data_31308[];
extern const float lbl_1_rodata_17898;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_8003A1D4(void* field, float value);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 base);
}

#pragma opt_propagation off
extern "C" void fn_1_21E448() {
    char* data = lbl_1_data_31308;
    void** slot = &lbl_1_bss_5E584;
    void* meta = *slot;
    s32 base = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x490, 3);
    fn_8003A1D4(fn_80056674(meta, base + 2), lbl_1_rodata_17898);
    fn_80056738(meta, data + 0x4C0, data + 0x4CC, data + 0x4D8, base);
}
