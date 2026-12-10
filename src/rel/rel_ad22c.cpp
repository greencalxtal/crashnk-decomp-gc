// REL unit .text 0xAD22C..0xAD258 (carved from auto/tu_0ad1b8).
//
// Clear five bytes 0x40 apart (0x21, 0x61, 0xA1, 0xE1, 0x121) and the byte
// at +0x20.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_AD22C(char* self) {
    for (int i = 0; i < 5; i++)
        self[0x21 + i * 0x40] = 0;
    self[0x20] = 0;
}
