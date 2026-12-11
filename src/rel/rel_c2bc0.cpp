// REL unit .text 0xC2BC0..0xC2D58 (weapons: transform stream submit).
//
// fn_1_C2BC0 takes the position at +0x10, transforms it through the object at
// +0x50 of the global at lbl_1_bss_27C0, submits the delta with the two
// float parameters, then submits the 4-float block built from +0x40 by
// fn_1_C2CAC. fn_1_C2CAC copies the 3 floats at +0x10..+0x18 and the negated
// float at +0 into its output (the 4x4 matrix it also builds on the stack is
// dead: nothing reads it before the frame is released).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c2bc0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

struct Obj {
    u8 pad0[0x10];
    f32 pos[3];    // 0x10
    u8 pad1C[0x40 - 0x1C];
    f32 unk40;     // 0x40
    u8 pad44[0x10];
    f32 unk50;     // 0x50
    f32 unk54;     // 0x54
    f32 unk58;     // 0x58
    f32 unk5C;     // 0x5C
};

extern "C" {
extern void* lbl_1_bss_27C0;
extern f32 lbl_1_rodata_15368;
extern f32 lbl_1_rodata_1536C;
extern f32 lbl_1_rodata_15370;
extern f32 lbl_1_rodata_15374;

void fn_1_AE61C(f32* out, void* arg);
void fn_1_28194(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_2EDA4(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_C2CAC(f32* out, f32* in);

void fn_1_C2BC0(Obj* self, void* stream) {
    f32 p[4];
    f32 t[3];
    f32 q[4];

    p[0] = self->pos[0];
    p[1] = self->pos[1];
    p[2] = self->pos[2];
    fn_1_AE61C(t, *(void**)((u8*)lbl_1_bss_27C0 + 0x50));
    p[0] -= t[0];
    p[1] -= t[1];
    p[2] -= t[2];
    p[3] = 0.0f;
    fn_1_28194(stream, p, 0x10, lbl_1_rodata_15368, lbl_1_rodata_1536C);
    fn_1_C2CAC(q, &self->unk40);
    fn_1_2EDA4(stream, q, 8, lbl_1_rodata_15370, lbl_1_rodata_15374);
}

void fn_1_C2CAC(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}
}
