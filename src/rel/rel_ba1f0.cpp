// REL unit .text 0xBA1F0..0xBA1F8: adjustor thunk, tail call with `this - 0x30`.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ba1f0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_B9F50(void*, void*);

extern "C" void fn_1_BA1F0(char* self, void* a2) {
    fn_1_B9F50(self - 48, a2);
}
