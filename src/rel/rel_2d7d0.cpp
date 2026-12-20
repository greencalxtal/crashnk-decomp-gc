// REL unit .text 0x2D7D0..0x2D83C (carved from auto/tu_02d7d0): two
// helpers over the 0x20-byte element array also used by rel_2d83c.
//
// fn_1_2D7D0: for element index of the array at self, when its +0x1C byte
// is set, returns the word at +0x28, else 0.
//
// fn_1_2D7F4: scans the first 8 elements for one whose +0x1C byte is set
// and whose +0x2C word equals the given value; returns its index, or -1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {

int fn_1_2D7D0(char* self, int index) {
    char* element = self + index * 0x20;
    if (*(unsigned char*)(element + 0x1C) != 0)
        return *(int*)(element + 0x28);
    return 0;
}

int fn_1_2D7F4(char* self, unsigned int value) {
    char* element;
    for (int i = 0; i < 8; i++) {
        element = self + i * 0x20;
        if (*(unsigned char*)(element + 0x1C) != 0 &&
            *(unsigned int*)(element + 0x2C) == value)
            return i;
    }
    return -1;
}

} // extern "C"
