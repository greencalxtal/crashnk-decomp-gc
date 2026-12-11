// REL unit .text 0xEC54..0xECD8 (inside auto/tu_00e768): report the type (size
// and address) of one of the three boot objects selected by mode.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_EC54(char* self, int mode, int* size, int* address);
}

int fn_1_EC54(char* self, int mode, int* size, int* address) {
    switch (mode) {
    case 0:
        *size = 12;
        *address = (int)(self + 0x11944);
        return 1;
    case 1:
        *size = 0x11940;
        *address = (int)(self + 4);
        return 1;
    case 2:
        *size = 0x4C2C0;
        *address = *(int*)(self + 0x1195C);
        return 1;
    default:
        return 0;
    }
}
