// REL unit .text 0x1DBA08..0x1DBBF8 (VV rendering: smoke generator setup).
//
// Fills an emitter description (defaults from fn_1_1DBBF8, then this class's
// overrides) and hands it to the generator. Field names are placeholders: only
// offsets and call targets are verified from retail.
#include "rel/vv_smoke_ref.h"

typedef float f32;

struct SmokeDesc {
    s32 count;        // 0x00
    f32 unk04;
    u8 unk08;
    u8 pad09[0x23];
    f32 unk2C[3];
    f32 unk38[3];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    u32 unk60;        // 0x60
    u32 unk64;
    u32 unk68;
    u8 unk6C;
    u8 unk6D;
    u8 pad6E[0xA];
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88[3];
    u8 pad94[0x24];
    f32 unkB8;
    f32 unkBC;
    f32 unkC0;
    u8 padC4[8];
};

struct SmokeSrc {
    u32 unk00;
    void* unk04;
    u32 unk08;
    u32 unk0C;
    Rt* unk10;
};

extern "C" {
extern f32 lbl_1_rodata_172D0;
extern f32 lbl_1_rodata_172D4;
extern f32 lbl_1_rodata_172D8;
extern f32 lbl_1_rodata_172DC;
extern f32 lbl_1_rodata_172E0;
extern f32 lbl_1_rodata_172E4;
extern f32 lbl_1_rodata_172E8;
extern f32 lbl_1_rodata_172EC;
extern f32 lbl_1_rodata_172F0;
extern u32 lbl_1_bss_54620;
void fn_1_1DBBF8(SmokeDesc* desc);
void fn_1_204EF8(void* self, SmokeDesc* desc);
void fn_1_2064B0(void* self, int value);
void fn_1_2064DC(void* self, int value);

int fn_1_1DBA08(u8* self, SmokeSrc* src) {
    SmokeDesc d;
    fn_1_1DBBF8(&d);
    d.count = 10;
    d.unk04 = lbl_1_rodata_172D4;
    d.unk08 = 0;
    d.unk44 = d.unk48 = lbl_1_rodata_172D8;
    d.unk58 = d.unk5C = lbl_1_rodata_172DC;
    d.unk4C = lbl_1_rodata_172D0;
    d.unk50 = lbl_1_rodata_172E0;
    d.unk54 = lbl_1_rodata_172E4;
    d.unk38[0] = d.unk38[1] = d.unk38[2] = lbl_1_rodata_172D4;
    d.unk2C[0] = d.unk2C[1] = d.unk2C[2] = lbl_1_rodata_172D0;
    d.unk78 = lbl_1_rodata_172E4;
    d.unk7C = lbl_1_rodata_172E8;
    d.unk80 = lbl_1_rodata_172EC;
    d.unk84 = lbl_1_rodata_172F0;
    if (src->unk0C) {
        d.unk60 = src->unk00;
        d.unk64 = src->unk0C;
        Rt* r = src->unk10;
        if (r) r->rc = r->rc + 1;
        Rt* old = *(Rt**)(self + 0x104);
        if (old) {
            old->rc = old->rc - 1;
            if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
        }
        *(Rt**)(self + 0x104) = r;
    } else {
        d.unk60 = src->unk00;
        d.unk68 = lbl_1_bss_54620;
        d.unk6C = 1;
        d.unk6D = 0;
    }
    d.unkB8 = lbl_1_rodata_172D4;
    d.unk88[0] = d.unk88[1] = d.unk88[2] = lbl_1_rodata_172DC;
    d.unkBC = d.unkC0 = lbl_1_rodata_172D4;
    fn_1_204EF8(self, &d);
    ((void (*)(void*, void*))(*(void***)self)[0x98 / 4])(self, src->unk04);
    *(u32*)(self + 0x118) = src->unk08;
    fn_1_2064B0(self, 0);
    self[0x120] = 1;
    fn_1_2064DC(self, 0);
    ((void (*)(void*))(*(void***)self)[0xB0 / 4])(self);
    return 1;
}
}
