// REL unit .text 0x12FCCC..0x12FCDC (inside auto/tu_12fa98): set the byte at
// +0x690 of the object at self+4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_12FCCC(char* self);

void fn_1_12FCCC(char* self) {
    *(char*)(*(char**)(self + 4) + 0x690) = 1;
}
