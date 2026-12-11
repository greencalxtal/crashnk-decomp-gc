// REL unit .text 0x9550..0x9568 (inside auto/tu_0094b0): append a value to a
// 16-entry queue and bump the count at +0x40.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Queue16 {
    int entries[16];
    int count;
};

extern "C" void fn_1_9550(Queue16* self, int value) {
    self->entries[self->count++] = value;
}
