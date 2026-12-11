// REL unit .text 0xD25C8..0xD2674 (weapons: transform read, carved from
// auto/tu_0d2144; the rest stays in the auto unit).
//
// fn_1_D25C8 writes {in[4], in[5], in[6], -in[0]} to out and leaves dead
// copies of the input on the frame, never passed anywhere.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d2144.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

extern "C" {
void fn_1_D25C8(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}
}
