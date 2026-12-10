// REL unit .text 0xEBC4..0xEBD0 (inside auto/tu_00e768): constant 0x5DC0C
// (0x60000 - 0x23F4) built with lis+subi in retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_EBC4();

int fn_1_EBC4() {
    return 0x5DC0C;
}
