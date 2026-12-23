// main_rel unit .text 0x1DBBF8-0x1DBD08

typedef float f32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
extern const f32 lbl_1_rodata_172D0; // 0.0f
extern const f32 lbl_1_rodata_172D4; // 0.1f
extern const f32 lbl_1_rodata_172E0; // pi
extern const f32 lbl_1_rodata_172E4; // 1.0f
}

struct Vec3f_1dbbf8 {
    f32 x, y, z;
};

struct Obj_1dbbf8 {
    s32 unk00;
    f32 unk04;
    u8 unk08;
    f32 unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    Vec3f_1dbbf8 unk2C;
    Vec3f_1dbbf8 unk38;
    f32 unk44, unk48, unk4C, unk50, unk54, unk58, unk5C;
    s32 unk60, unk64, unk68;
    u8 unk6C, unk6D, unk6E;
    s32 unk70;
    u8 unk74;
    f32 unk78;
    Vec3f_1dbbf8 unk7C;
    Vec3f_1dbbf8 unk88;
    Vec3f_1dbbf8 unk94;
    Vec3f_1dbbf8 unkA0;
    Vec3f_1dbbf8 unkAC;
    Vec3f_1dbbf8 unkB8;
    s32 unkC4;
    u8 unkC8;
};

static inline void Set_1dbbf8(Vec3f_1dbbf8& v, f32 x, f32 y, f32 z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

extern "C" void fn_1_1DBBF8(Obj_1dbbf8* self)
{
    self->unk0C = self->unk10 = lbl_1_rodata_172D0;
    self->unk1C = self->unk20 = lbl_1_rodata_172E4;
    self->unk18 = lbl_1_rodata_172D0;
    self->unk24 = lbl_1_rodata_172D0;
    self->unk28 = lbl_1_rodata_172E4;
    self->unk14 = lbl_1_rodata_172E4;
    self->unk60 = 0;
    self->unk64 = 0;
    self->unk68 = 0;
    self->unk6C = 1;
    self->unk6D = 1;
    self->unk6E = 0;
    self->unk00 = 10;
    self->unk04 = lbl_1_rodata_172D4;
    self->unk08 = 0;
    self->unk44 = self->unk48 = lbl_1_rodata_172D4;
    self->unk4C = lbl_1_rodata_172D0;
    self->unk50 = lbl_1_rodata_172E0;
    self->unk54 = lbl_1_rodata_172D0;
    Set_1dbbf8(self->unk38, lbl_1_rodata_172E4, lbl_1_rodata_172E4, lbl_1_rodata_172E4);
    Set_1dbbf8(self->unk88, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    Set_1dbbf8(self->unkAC, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    Set_1dbbf8(self->unkB8, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    Set_1dbbf8(self->unk94, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    Set_1dbbf8(self->unkA0, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    Set_1dbbf8(self->unk2C, lbl_1_rodata_172D0, lbl_1_rodata_172D0, lbl_1_rodata_172D0);
    self->unk70 = 0;
    self->unk58 = lbl_1_rodata_172D4;
    self->unk5C = lbl_1_rodata_172D4;
    self->unk74 = 0;
    self->unk78 = lbl_1_rodata_172D0;
    Set_1dbbf8(self->unk7C, lbl_1_rodata_172E4, lbl_1_rodata_172E4, lbl_1_rodata_172E4);
    self->unkC4 = 0;
    self->unkC8 = 1;
}
