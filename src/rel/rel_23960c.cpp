// REL unit .text 0x23960C..0x239654 (inside auto/tu_23960c): duplicate a
// string into a 5-aligned allocator block.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
unsigned strlen(const char* text);
char* fn_1_236CD0(unsigned size, int alignment);
char* strcpy(char* destination, const char* source);
}

extern "C" char* fn_1_23960C(const char* text) {
    char* copy = fn_1_236CD0(strlen(text) + 1, 5);
    strcpy(copy, text);
    return copy;
}
