// REL unit .text 0xC3564..0xC37F8 (weapons): quaternion slerp helpers.
// Carved whole from auto/tu_0c3564.cpp.
//
// The vectors here are 8-float blocks whose quaternion components live at
// +0x00, +0x10, +0x14 and +0x18 (the layout fn_1_C34B8 also takes: it reads
// in[0] and in[4..7]). fn_1_C3564 slerps `in` towards `out` at t and copies the
// four blended components back into out[0] and out[4..7]. fn_1_C35D8 is the
// slerp itself: dot product, shortest-path sign flip, linear fallback below
// 1e-7 from unit length, otherwise acos/sin weights with the optional
// half-turn adjustment `adjust` (the caller passes 0). The retail calls go to
// the DOL's fn_80082188 (an acos wrapper) and sin, both declared with their
// double ABI and narrowed with frsp where retail does.
//
// One deliberate difference: retail's last store writes an uninitialised f31
// to out[7] (the register is saved/restored and never assigned - a source bug
// reading an unset local). We write 0.0f there instead; every other field and
// call is reproduced.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0c3564.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;
typedef signed long s32;

extern "C" {
double fn_80082188(double);
double sin(double);

void fn_1_C35D8(f32* out, const f32* a, const f32* b, s32 adjust, f32 t);

void fn_1_C3564(f32* out, const f32* in, f32 t) {
    f32 tmp[8];
    fn_1_C35D8(tmp, out, in, 0, t);
    out[0] = tmp[0];
    out[4] = tmp[4];
    out[5] = tmp[5];
    out[6] = tmp[6];
    out[7] = tmp[7];
}

void fn_1_C35D8(f32* out, const f32* a, const f32* b, s32 adjust, f32 t) {
    f32 dot = a[0] * b[0] + a[4] * b[4] + a[5] * b[5] + a[6] * b[6];
    bool flip = false;
    if (dot < 0.0f) {
        dot = -dot;
        flip = true;
    }
    f32 s0, s1;
    if (1.0f - dot < 1e-7f) {
        s0 = 1.0f - t;
        s1 = t;
    } else {
        f32 angle = (f32)fn_80082188(dot);
        f32 sinA = (f32)sin(angle);
        f32 t2 = t * (3.1415927f * (f32)adjust + angle);
        s0 = (f32)sin(angle - t2) / sinA;
        s1 = (f32)sin(t2) / sinA;
    }
    if (flip) s1 = -s1;
    out[0] = s0 * a[0] + s1 * b[0];
    out[4] = s0 * a[4] + s1 * b[4];
    out[5] = s0 * a[5] + s1 * b[5];
    out[6] = s0 * a[6] + s1 * b[6];
    out[7] = 0.0f;  // retail stores an uninitialised f31 here
}

}  // extern "C"
