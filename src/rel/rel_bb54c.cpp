// REL unit .text 0xBB54C..0xBB554: adjustor thunk, tail call with `this - 0x30`.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bb54c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_BB380(void*, void*);

extern "C" void fn_1_BB54C(char* self, void* a2) {
    fn_1_BB380(self - 48, a2);
}
