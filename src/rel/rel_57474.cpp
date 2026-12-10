// REL unit .text 0x57474..0x57480 (inside auto/tu_0530b8): two-level getter
// through +0x7C and +0x18.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_57474(char* self);

void* fn_1_57474(char* self) {
    return *(void**)(*(char**)(self + 0x7C) + 0x18);
}
