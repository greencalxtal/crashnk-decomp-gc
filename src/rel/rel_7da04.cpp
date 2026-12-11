// REL unit .text 0x7DA04..0x7DA38 (inside auto/tu_07d86c): clear ten words
// (offsets 0x30 down to 0xC), copy +0x6C to +0x34 and clear the +0x74 byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_7DA04(char* self);

void fn_1_7DA04(char* self) {
    for (int i = 0; i < 10; i++)
        *(int*)(self + 0x30 - i * 4) = 0;
    *(int*)(self + 0x34) = *(int*)(self + 0x6C);
    *(char*)(self + 0x74) = 0;
}
