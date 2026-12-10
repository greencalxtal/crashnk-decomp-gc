// REL unit .text 0x1E1724..0x1E172C: returns the first word of the object.
// Names are placeholders: only the offsets are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_1E1724(void* self) {
    return *(void**)self;
}
