// REL unit .text 0x26140..0x2614C: clears the word at +0x8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinWord8 {
    char pad[8];        // 0x00
    int word;           // 0x08
};

extern "C" void fn_1_26140(TwinWord8* self) {
    self->word = 0;
}
