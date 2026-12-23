// Same shape as fn_1_191680, on the table of lbl_1_bss_4A1D0 (data offsets 0xB44..0xB58).
// REL unit .text 0x19238C..0x192458 (carved from auto/tu_19238c).

// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern void* lbl_1_bss_4A1D0;
extern void* lbl_1_bss_4A1D8;
extern void* lbl_802329D0;
extern char lbl_1_data_20160[];
int fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int count);
void* fn_80056674(void* meta, int index);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_1_19238C(void) {
    void* meta = lbl_1_bss_4A1D0;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, lbl_1_data_20160 + 0xB44, 1);
    char* entry = (char*)fn_80056674(meta, index);
    if (lbl_1_bss_4A1D8 == 0) {
        lbl_1_bss_4A1D8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)(entry + 0x38) = lbl_1_bss_4A1D8;
    entry[0x34] = 1;
    fn_80056738(meta, lbl_1_data_20160 + 0xB50, lbl_1_data_20160 + 0xB54,
                lbl_1_data_20160 + 0xB58, (void*)index);
}
