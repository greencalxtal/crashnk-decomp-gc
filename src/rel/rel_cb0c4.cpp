// REL unit .text 0xCB0C4..0xCB200 (weapons: transform read and destructor,
// carved from auto/tu_0cad14; fn_1_CAD14/fn_1_CAF38/fn_1_CB200 stay auto).
//
// fn_1_CB0C4 writes {in[4], in[5], in[6], -in[0]} to out (dead input copies on
// the frame are dropped). fn_1_CB170 is the destructor: vtable 11B58 at
// +4/+0x30, then vtable B2F0, fn_1_AE80C(+0x30, 0), fn_1_169CFC(self, 0) and
// the conditional delete.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cad14.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct SelfC {
    u8 pad0[4];
    void* f4;      // 0x04
    u8 pad8[0x30 - 0x08];
    void* f30;     // 0x30
};

extern "C" {
extern char lbl_1_data_11B58[];
extern char lbl_1_data_B2F0[];

void fn_1_AE80C(void* p, s32 a);
void fn_1_169CFC(void* self, s32 a);
void fn_80006E00(void* self);

void fn_1_CB0C4(f32* out, f32* in) {
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = -in[0];
}

void* fn_1_CB170(SelfC* self, s16 count) {
    if (self != 0) {
        self->f4 = lbl_1_data_11B58;
        self->f30 = lbl_1_data_11B58 + 0x10;
        if (self != 0) {
            self->f4 = lbl_1_data_B2F0;
            self->f30 = lbl_1_data_B2F0 + 0x10;
            fn_1_AE80C(&self->f30, 0);
            fn_1_169CFC(self, 0);
        }
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}
}
