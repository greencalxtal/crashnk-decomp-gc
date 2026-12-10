// REL unit .text 0x258D0..0x258D8 (carved from auto/tu_0255cc).
//
// Word getter of the object at +0x14.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_258D0(void* self) {
    return *(void**)((char*)self + 0x14);
}
