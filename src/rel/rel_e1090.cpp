// REL unit .text 0xE1090..0xE11C8 (weapons: stream transform submit).
//
// fn_1_E1090 runs the base fn_1_E08C0(self), submits the vector at self+0x10
// through fn_1_6C33C, copies the four floats at self+0x1C (fn_1_E110C) and
// submits them through fn_1_6C3A8, then calls fn_1_6C4C0 on the stream at
// self+0x34.
// fn_1_E110C copies four floats from in to out (retail's double negation of
// the w component is a no-op).
// fn_1_E1180 sends mode 2 with fn_1_6C160(stream, 2, 0), calls fn_1_6C0D8 and
// returns the byte at stream+0x1C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e1090.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_E08C0(void* self, void*);
void fn_1_6C33C(void* stream, f32* vec);
void fn_1_6C3A8(void* stream, f32* vec);
void fn_1_6C4C0(void* stream);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_6C0D8(void* stream);

void fn_1_E110C(f32* out, f32* in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

void fn_1_E1090(void* self, void* a2) {
    f32 vec[3];
    f32 quat[4];

    fn_1_E08C0(self, a2);
    vec[0] = *(f32*)((char*)self + 0x10);
    vec[1] = *(f32*)((char*)self + 0x14);
    vec[2] = *(f32*)((char*)self + 0x18);
    fn_1_6C33C(*(void**)((char*)self + 0x34), vec);
    fn_1_E110C(quat, (f32*)((char*)self + 0x1C));
    fn_1_6C3A8(*(void**)((char*)self + 0x34), quat);
    fn_1_6C4C0(*(void**)((char*)self + 0x34));
}

u8 fn_1_E1180(void* self) {
    void* stream = *(void**)((char*)self + 0x34);
    fn_1_6C160(stream, 2, 0);
    fn_1_6C0D8(stream);
    return *(u8*)((char*)stream + 0x1C);
}
}
