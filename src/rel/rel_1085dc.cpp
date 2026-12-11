// REL unit .text 0x1085DC..0x108620 (inside auto/tu_10829c): release the
// handle at +4 and clear the low flag bit at +8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_213E08(void* handle);

extern "C" void fn_1_1085DC(char* self) {
    if (*(void**)(self + 0x4) != 0) {
        fn_1_213E08(*(void**)(self + 0x4));
        *(unsigned*)(self + 0x8) &= ~1u;
    }
}
