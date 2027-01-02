// REL unit .text 0xAAAC0..0xAAB3C (inside auto/tu_aa9d4): find the 0xCC-byte
// record whose name at +0x44 matches; returns its index or -1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int strcmp(const char* a, const char* b);

int fn_1_AAAC0(char* self, char* name);
}

int fn_1_AAAC0(char* self, char* name) {
    int off;
    int i = 0;
    off = 0;
    while (i < *(int*)(self + 8)) {
        if (strcmp(*(char**)(self + 0xC) + off + 0x44, name) == 0)
            return i;
        i++;
        off += 0xCC;
    }
    return -1;
}
