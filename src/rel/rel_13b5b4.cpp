// REL unit .text 0x13B5B4..0x13B630 (inside auto/tu_13b388): find a named entry
// in the table at +8 (count at +4); returns the pointer at entry+0x20.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_8003D81C(char* a, char* b);

char* fn_1_13B5B4(char* self, char* name);
}

char* fn_1_13B5B4(char* self, char* name) {
    int i = 0;
    int off = 0;
    while (i < *(int*)(self + 4)) {
        if (fn_8003D81C(*(char**)(self + off + 8), name) == 0)
            return *(char**)(self + off + 0x20);
        i++;
        off += 4;
    }
    return 0;
}
