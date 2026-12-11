// REL unit .text 0x2D83C..0x2D870 (inside auto/tu_02d7d0): element lookup
// with a flag guard.
//
// For element arg1 of the 0x20-byte array at self: when its +0x1C byte is
// set and its +0x2C pointer is non-null with bit 1 of +0x38 set, retail
// returns that pointer, else null.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_2D83C(char* self, int index);

int fn_1_2D83C(char* self, int index) {
    char* element = self + index * 0x20;
    if (*(unsigned char*)(element + 0x1C) != 0) {
        unsigned int* p = *(unsigned int**)(element + 0x2C);
        if (p != 0 && (p[0x38 / 4] & 2) != 0)
            return (int)p;
    }
    return 0;
}
