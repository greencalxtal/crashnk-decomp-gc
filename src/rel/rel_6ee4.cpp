// REL unit .text 0x6EE4..0x6F94 (inside auto/tu_006dd8): state query on the
// 0x60-byte record at the current index.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_71AC(char* self, const char* name);

extern "C" int fn_1_6EE4(char* self, const char* name) {
    int index = fn_1_71AC(self, name);
    if (index == -1) {
        return 0;
    }
    char* record = self + index * 0x60;
    switch (*(int*)(record + 0x54)) {
    case 3:
        *(int*)(record + 0x50) = 9;
        return *(int*)(record + 0x58);
    case 4:
        *(int*)(record + 0x50) = 9;
        return 0;
    default:
        return 0;
    }
}
