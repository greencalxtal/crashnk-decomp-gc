// REL unit .text 0x8AAF8..0x8AB2C (inside auto/tu_08a61c): three small
// accessors of a counted array.
//
// fn_1_8AAF8 returns whether the count at +0xC is zero, fn_1_8AB08
// decrements it and fn_1_8AB18 returns element [count] of the array at +0x10.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_08a61c.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_8AAF8(char* self);
void fn_1_8AB08(char* self);
int fn_1_8AB18(char* self);
}

int fn_1_8AAF8(char* self) {
    return *(int*)(self + 0xC) == 0;
}

void fn_1_8AB08(char* self) {
    (*(int*)(self + 0xC))--;
}

int fn_1_8AB18(char* self) {
    int n = *(int*)(self + 0xC);
    return *(int*)(self + 0x10 + n * 4);
}
