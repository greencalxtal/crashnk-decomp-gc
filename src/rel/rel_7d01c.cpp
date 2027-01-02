// REL unit .text 0x7D01C..0x7D0D4 (inside auto/tu_07d01c): initialise the
// render state: copy the three floats, clear four 8-byte slots, clear four
// bytes, format the name and reset the counters.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_E9A8[];
void fn_1_13A368(char* destination, const char* format, int size);
}

extern "C" void fn_1_7D01C(char* self) {
    int i;
    *(float*)(self + 0x4) = *(float*)(self + 0x6C);
    *(float*)(self + 0x8) = *(float*)(self + 0x70);
    *(float*)(self + 0xC) = *(float*)(self + 0x74);
    for (i = 0; i < 4; i++) {
        *(unsigned char*)(self + 0x10 + i * 8) = 1;
        *(int*)(self + 0x14 + i * 8) = 0;
    }
    for (i = 0; i < 4; i++) {
        *(unsigned char*)(self + 0x30 + i) = 0;
    }
    fn_1_13A368(self + 0x34, lbl_1_data_E9A8, 0x20);
    *(unsigned char*)(self + 0x54) = 1;
    *(int*)(self + 0x58) = 0;
    *(int*)(self + 0x5C) = 0;
    *(int*)(self + 0x60) = 0;
    *(int*)(self + 0x64) = 0;
}
