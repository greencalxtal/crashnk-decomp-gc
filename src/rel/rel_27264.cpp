// REL unit .text 0x27264..0x272A8 (inside auto/tu_026ec8): chain a lookup,
// store the third argument at +0x10 of its result and refresh.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_2756C(void* self, void* a, void* b, int c);
void fn_1_272A8(void* self);

void fn_1_27264(void* self, void* a, void* b, int c);
}

void fn_1_27264(void* self, void* a, void* b, int c) {
    char* r = (char*)fn_1_2756C(self, a, b, c);
    *(int*)(r + 0x10) = c;
    fn_1_272A8(self);
}
