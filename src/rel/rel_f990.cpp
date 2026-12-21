// REL unit .text 0xF990..0xF9F4: if the byte at offset 0x15 of the first
// argument is nonzero, calls the variadic fn_1_13A2DC with the second and
// third arguments and the address of "grace" (lbl_1_data_2024); otherwise
// the same call with "glap" (lbl_1_data_202C). Retail stores 0x15 as a
// byte (lbz), so the test is on an unsigned char.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char lbl_1_data_2024;
extern "C" char lbl_1_data_202C;
extern "C" void fn_1_13A2DC(void* a, void* b, ...);

extern "C" void fn_1_F990(void* a, void* b, void* c) {
    if (*((unsigned char*)a + 0x15) != 0) {
        fn_1_13A2DC(b, c, &lbl_1_data_2024);
        return;
    }
    fn_1_13A2DC(b, c, &lbl_1_data_202C);
}
