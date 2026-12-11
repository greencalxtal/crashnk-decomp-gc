// REL unit .text 0x6C4B4..0x6C4C0: the object's payload area.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" char* fn_1_6C4B4(char* self) {
    return *(char**)self + 0x64;
}
