// REL unit .text 0x66C74..0x66CB8 (inside auto/tu_066994): format an object
// into the shared 0x40-byte buffer and return it.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_bss_151DC[];
extern char lbl_1_data_CF40[];
void fn_1_13A2DC(char* buffer, int size, const char* format, ...);
}

extern "C" char* fn_1_66C74(char* object) {
    fn_1_13A2DC(lbl_1_bss_151DC, 0x40, lbl_1_data_CF40, object);
    return lbl_1_bss_151DC;
}
