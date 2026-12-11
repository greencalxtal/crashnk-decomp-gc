// REL unit .text 0x84000..0x84040 (inside auto/tu_083f34): test one bit of a
// bit array; returns 1 when the bit is clear.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_84000(char* self, int index);
}

int fn_1_84000(char* self, int index) {
    return (*(int*)(*(char**)(self + 4) + index / 32 * 4) & (1 << (index % 32))) == 0;
}
