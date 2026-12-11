// REL unit .text 0x214288..0x2142D0 (inside auto/tu_2140bc): if flag bit 1 of
// +8 is set, release the resource with mode 2 and clear the bit.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_2144E4(char* self, int mode);

void fn_1_214288(char* self);
}

void fn_1_214288(char* self) {
    if ((*(unsigned int*)(self + 8) & 2) != 0) {
        fn_1_2144E4(self, 2);
        *(unsigned int*)(self + 8) &= ~2u;
    }
}
