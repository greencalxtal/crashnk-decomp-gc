// REL unit .text 0x12048..0x12054: stores the constant 1 in the byte at +0x14
// (the fn_1_164F8 shape; src/rel/twins/store_one_u8_14.tpl).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_12048(char* self) {
    *(unsigned char*)(self + 0x14) = 1;
}
