// REL unit .text 0xCAEC4..0xCAF38 (weapons: 4-float copy, carved from
// auto/tu_0cad14; fn_1_CAD14 and the rest stay in the auto unit).
//
// fn_1_CAEC4 copies the 4-float block at in to out (retail negates the fourth
// lane twice, so the result is a plain copy) and leaves dead copies of the
// input on the frame, never passed anywhere.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cad14.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

extern "C" {
void fn_1_CAEC4(f32* out, f32* in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}
}
