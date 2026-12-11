// REL unit .text 0xDD11C..0xDD23C (weapons: two small vector copies, carved
// from auto/tu_0dc708; fn_1_DC770 and fn_1_DD23C stay in the auto unit).
//
// fn_1_DD11C copies the 4-float block at in to out (retail negates the fourth
// lane twice, so the result is a plain copy) and fn_1_DD190 writes
// {in[4], in[5], in[6], -in[0]}. Both leave dead copies of the input on the
// frame, never passed anywhere.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dc708.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

extern "C" {
void fn_1_DD11C(f32* out, f32* in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

void fn_1_DD190(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}
}
