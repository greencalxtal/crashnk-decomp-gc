// REL unit .text 0x1E41E4..0x1E41F4: resets two words of the object to -1.
// Names are placeholders: only the offsets are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_1E41E4(void* self) {
    *(int*)((char*)self + 0x4C) = -1;
    *(int*)((char*)self + 0x50) = -1;
}
