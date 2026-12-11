// REL unit .text 0x6C43C..0x6C468: set or clear the object's second flag.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_6C43C(char* self, unsigned char set) {
    char* object = *(char**)self;
    if (set) {
        *(unsigned*)(object + 0x24) |= 2;
    } else {
        *(unsigned*)(object + 0x24) &= ~2u;
    }
}
