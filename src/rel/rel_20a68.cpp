// REL unit .text 0x20A68..0x20A74 (inside auto/tu_0209b8): set the byte at
// +0x7200.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_20A68(char* self);

void fn_1_20A68(char* self) {
    *(char*)(self + 0x7200) = 1;
}
