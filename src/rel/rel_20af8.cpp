// REL unit .text 0x20AF8..0x20B64: reset the four 0x170-byte sub-objects and
// clear the pending byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_20AF8(char* self) {
    for (int i = 0; i < 4; i++) {
        char* sub = self + 0x168 + i * 0x170;
        ((void (*)(void*, int))(*(void***)sub)[0x10 / 4])(sub, 1);
    }
    *(unsigned char*)(self + 0x7200) = 0;
}
