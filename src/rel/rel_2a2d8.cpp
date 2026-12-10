// REL unit .text 0x2A2D8..0x2A2E4: clears the byte at +0xC.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinByte12 {
    char pad[12];       // 0x00
    char byte;          // 0x0C
};

extern "C" void fn_1_2A2D8(TwinByte12* self) {
    self->byte = 0;
}
