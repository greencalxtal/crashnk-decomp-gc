// Registers one child in the meta table of lbl_1_bss_4A1B8 (fn_1_191680): finds
// the entry, caches its field lookup in lbl_1_bss_4A1C0, then stores it.
// REL unit .text 0x191680..0x19174C (carved from auto/tu_191680).

// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_4A1B8;
extern void* lbl_1_bss_4A1C0;
extern void* lbl_802329D0;
extern char lbl_1_data_20160[];
int fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int count);
void* fn_80056674(void* meta, int index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_1_191680(void) {
    void* meta = lbl_1_bss_4A1B8;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, lbl_1_data_20160 + 0xAD4, 1);
    char* entry = (char*)fn_80056674(meta, index);
    if (lbl_1_bss_4A1C0 == 0) {
        lbl_1_bss_4A1C0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)(entry + 0x38) = lbl_1_bss_4A1C0;
    entry[0x34] = 1;
    fn_80056738(meta, lbl_1_data_20160 + 0xAE4, lbl_1_data_20160 + 0xAE8,
                lbl_1_data_20160 + 0xAEC, (void*)index);
}
