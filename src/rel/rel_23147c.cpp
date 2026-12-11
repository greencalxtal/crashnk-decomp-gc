// REL unit .text 0x23147C..0x231510 (inside auto/tu_2311a4): look up a key in
// the 0x10-byte record table at +0x68 and return the word at
// (record+8 + index) of the +0x64 table.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
char* fn_1_23147C(char* self, unsigned int key, int index);
}

char* fn_1_23147C(char* self, unsigned int key, int index) {
    int n = *(int*)(self + 0x6C);
    int found = 0;
    int off = 0;
    int i = n;
    while (i > 0) {
        if (*(unsigned int*)(*(char**)(self + 0x68) + off) == key)
            goto found_it;
        found++;
        off += 0x10;
        i--;
    }
    found = -1;
found_it:
    if (found == -1)
        return 0;
    char* rec = *(char**)(self + 0x68) + found * 0x10;
    if (index < 0 || index >= *(int*)(rec + 0xC))
        return 0;
    char* table = *(char**)(*(char**)(self + 0x64) + 0x10);
    return *(char**)(*(char**)(table + 0x28) + (index + *(int*)(rec + 8)) * 4);
}
