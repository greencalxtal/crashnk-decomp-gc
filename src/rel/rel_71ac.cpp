// REL unit .text 0x71AC..0x7228 (inside auto/tu_0071ac): find a named entry
// in the 0xFA-slot table of 0x60-byte records.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int strcmp(const char* a, const char* b);

extern "C" int fn_1_71AC(char* table, const char* name) {
    for (int i = 0; i < 0xFA; i++) {
        char* entry = table + i * 0x60;
        if (*(int*)(entry + 0x50) != 9 && strcmp(entry + 8, name) == 0)
            return i;
    }
    return -1;
}
