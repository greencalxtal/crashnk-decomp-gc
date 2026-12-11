// REL unit .text 0x231290..0x2312F0 (inside auto/tu_2311a4): look up a key in
// the 0x10-byte record table at +0x68 (count at +0x6C); returns field +0xC.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
char* fn_1_231290(char* self, unsigned int key);
}

char* fn_1_231290(char* self, unsigned int key) {
    int n = *(int*)(self + 0x6C);
    int index = 0;
    int i = n;
    while (i > 0) {
        if (key == *(unsigned int*)(*(char**)(self + 0x68) + index * 0x10))
            goto found;
        index++;
        i--;
    }
    index = -1;
found:
    if (index == -1)
        return 0;
    return *(char**)(*(char**)(self + 0x68) + index * 0x10 + 0xC);
}
