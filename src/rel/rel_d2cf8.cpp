// REL unit .text 0x0xD2CF8..0xD2D08 (weapons: adjustor thunks).
//
// Each thunk tail calls its target with `this - 0x30`; GC/2.7 emits a full
// call frame instead of retail's `b` (see docs/EQUIVALENT.md).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_d2cf8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_D29E4(void*, void*);
void fn_1_D29B4(void*);

void fn_1_D2CF8(char* self, void* a2) {
    fn_1_D29E4(self - 48, a2);
}
void fn_1_D2D00(char* self) {
    fn_1_D29B4(self - 48);
}
}
