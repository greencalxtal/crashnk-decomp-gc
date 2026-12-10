// REL unit .text 0x1CD960..0x1CD96C: clears the word at +0x20.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinWord20 {
    char pad[0x20];     // 0x00
    int word;           // 0x20
};

extern "C" void fn_1_1CD960(TwinWord20* self) {
    self->word = 0;
}
