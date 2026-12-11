// REL unit .text 0xC2F58..0xC30FC (weapons: orientation update and copy).
//
// fn_1_C2F58 adds the transformed offset to the position at +0xC..+0x14,
// rebuilds +0x20/+0x30..+0x3C from the 4 floats fn_1_62AC0 reads into the
// stack block (the matrix it also writes on the stack is dead), and submits
// both blocks to the stream. fn_1_C30B8 copies the orientation fields from
// one object to another.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c2f58.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

struct Orient {
    u8 pad0[0xC];
    f32 posX;      // 0x0C
    f32 posY;      // 0x10
    f32 posZ;      // 0x14
    u8 pad18[0x20 - 0x18];
    f32 unk20;     // 0x20
    u8 pad24[0x30 - 0x24];
    f32 unk30;     // 0x30
    f32 unk34;     // 0x34
    f32 unk38;     // 0x38
    f32 unk3C;     // 0x3C
};

struct Src {
    u8 pad0[0x10];
    f32 unk10;     // 0x10
    f32 unk14;     // 0x14
    f32 unk18;     // 0x18
    u8 pad1C[0x40 - 0x1C];
    f32 unk40;     // 0x40
    u8 pad44[0xC];
    f32 unk50;     // 0x50
    f32 unk54;     // 0x54
    f32 unk58;     // 0x58
    f32 unk5C;     // 0x5C
};

extern "C" {
extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_15388;
extern f32 lbl_1_rodata_1538C;
extern f32 lbl_1_rodata_15390;
extern f32 lbl_1_rodata_15394;

void fn_1_AE61C(f32* out, void* arg);
void fn_1_28A70(void* stream, f32* data, u32 len, f32 a, f32 b);
void fn_1_62AC0(void* stream, f32* out, u32 len, f32 a, f32 b);

void fn_1_C2F58(Orient* self, void* stream) {
    f32 offset[3];
    // fn_1_62AC0 fills the fourth lane of two 4-float groups (m[3], m[7]),
    // so the buffer must be 8 floats; retail reads back m[0..3].
    f32 m[8];

    fn_1_AE61C(offset, *(void**)((u8*)lbl_1_bss_28B0 + 0x17C));
    fn_1_28A70(stream, &self->posX, 0x10, lbl_1_rodata_15388,
               lbl_1_rodata_1538C);
    self->posX += offset[0];
    self->posY += offset[1];
    self->posZ += offset[2];
    fn_1_62AC0(stream, m, 8, lbl_1_rodata_15390, lbl_1_rodata_15394);
    self->unk20 = -m[3];
    self->unk30 = m[0];
    self->unk34 = m[1];
    self->unk38 = m[2];
    self->unk3C = lbl_1_rodata_15394;
}

void fn_1_C30B8(Orient* out, Src* in) {
    out->posX = in->unk10;
    out->posY = in->unk14;
    out->posZ = in->unk18;
    out->unk20 = in->unk40;
    out->unk30 = in->unk50;
    out->unk34 = in->unk54;
    out->unk38 = in->unk58;
    out->unk3C = in->unk5C;
}
}
