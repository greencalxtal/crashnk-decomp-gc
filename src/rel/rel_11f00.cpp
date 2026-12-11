// REL unit .text 0x11F00..0x11FB0 (inside auto/tu_011aa4): find the first set
// bit of the record's bitmap whose parallel value equals the argument, and
// clear it when its word index is in range.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_11F00(char* self, unsigned value) {
    char* desc = *(char**)(self + 0x1C);
    char* record = *(char**)(desc + 0x24);
    int count = *(int*)(record + 0x14);
    unsigned* bits = *(unsigned**)(record + 0x10);
    unsigned* values = *(unsigned**)(*(char**)(desc + 0x20) + 0x10);
    for (int i = 0; i < count; i++) {
        unsigned word = bits[i >> 5];
        if ((word & (1u << (i & 31))) == 0) {
            continue;
        }
        if (values[i] != value) {
            continue;
        }
        int limit = *(int*)(record + 0x8);
        if (limit == 0 || (i >> 5) < 0 || (i >> 5) >= limit) {
            break;
        }
        bits[i >> 5] = word & ~(1u << (i & 31));
        break;
    }
}
