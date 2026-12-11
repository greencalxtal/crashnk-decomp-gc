// REL unit .text 0x6C754..0x6C7DC: flush a delta into the two-pair record
// and notify the owner's 0x14 slot.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_6C754(char* self, char* record, int delta) {
    if (*(unsigned char*)(record + 0x1C) != 0)
        return;
    for (int i = 0; i < 2; i++) {
        int* pair = (int*)(record + 8) + i;
        *pair -= delta;
        if (*pair <= 0) {
            pair[2] = -*pair;
            *pair = 0;
        }
    }
    ((void (*)(void*, void*, int, int, int))(*(void***)self)[0x14 / 4])(
        self, record, 0, *(unsigned char*)(record + 0x1D),
        *(unsigned char*)(record + 0x1E));
}
