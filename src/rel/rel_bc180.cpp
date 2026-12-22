// REL unit .text 0xBC180..0xBC188: adjustor thunk, tail call with `this - 0x30`.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bc180.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_BC0BC(void*, void*);

extern "C" void fn_1_BC180(char* self, void* a2) {
    fn_1_BC0BC(self - 48, a2);
}
