// REL unit .text 0x2144E4..0x214508: read the next entry of a 12-byte-record
// table and store it back into the cursor at +0x10.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int lbl_1_data_307C8[][3];

extern "C" void fn_1_2144E4(int* self, int index) {
    self[4] = lbl_1_data_307C8[self[4]][index];
}
