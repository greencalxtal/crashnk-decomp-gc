// REL unit .text 0xBEB3C..0xBEB44: adjustor thunk, tail call with `this - 0x30`.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0beb3c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_BE7EC(void*, void*);

extern "C" void fn_1_BEB3C(char* self, void* a2) {
    fn_1_BE7EC(self - 48, a2);
}
