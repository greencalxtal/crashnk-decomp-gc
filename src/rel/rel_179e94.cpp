// REL unit .text 0x179E94..0x179F34 (inside auto/tu_1798b0): range check and
// table lookup on the descriptor at +4, returning whether the entry's
// third byte is zero.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int lbl_1_data_1E2C0;

extern "C" int fn_1_179E94(char* self, int row, int col) {
    char* desc = *(char**)(self + 0x4);
    if (desc == 0) {
        return 0;
    }
    char* info = *(char**)(desc + 0xC);
    if (*(void**)info != (void*)lbl_1_data_1E2C0) {
        return 0;
    }
    unsigned width = *(unsigned*)(info + 0x8);
    if ((unsigned)col >= width) {
        return 1;
    }
    unsigned value = *(unsigned*)(*(char**)(desc + 0x10) + ((unsigned)row * width + (unsigned)col) * 4);
    return ((signed char)(value >> 16)) == 0;
}
