// REL unit .text 0x2385C8..0x238660 (inside auto/tu_2384fc): empty check and
// a virtual reset.
//
// fn_1_2385C8 returns whether the word at +8 is zero. fn_1_2385D8, when the
// pending word at +0x20 is set, calls vtable +0xC with the +0x1C argument and
// sets the +8 error bit 2 when the result differs; then it clears +0x10/+0x14
// and calls vtable +0x14.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_2384fc.s; every call's
// arguments were traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_2385C8(char* self);
void fn_1_2385D8(char* self);
}

int fn_1_2385C8(char* self) {
    return *(int*)(self + 8) == 0;
}

void fn_1_2385D8(char* self) {
    if (*(int*)(self + 0x20) != 0) {
        void** vt = *(void***)self;
        int r = ((int (*)(void*, int))vt[3])(self, *(int*)(self + 0x1C));
        if (r != *(int*)(self + 0x20))
            *(int*)(self + 8) |= 2;
        *(int*)(self + 0x20) = 0;
    }
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x14) = 0;
    ((void (*)(void*))(*(void***)self)[5])(self);
}
