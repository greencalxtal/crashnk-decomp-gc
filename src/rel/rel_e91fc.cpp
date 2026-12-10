// REL unit .text 0xE91FC..0xE9208: loads the pointer at +0x20, then its word
// at +0x8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinInner8 {
    char pad[8];        // 0x00
    void* word;         // 0x08
};

struct TwinOuter20 {
    char pad[0x20];     // 0x00
    TwinInner8* inner;  // 0x20
};

extern "C" void* fn_1_E91FC(TwinOuter20* self) {
    return self->inner->word;
}
