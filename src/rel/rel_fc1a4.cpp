// REL unit .text 0xFC1A4..0xFC2A8: constructor of the HUD place indicator
// (methods in rel_fc308.cpp).
#include "rel/hud_place.h"

extern "C" u8 lbl_1_data_14E70[]; // "Text"
extern "C" u8 lbl_1_data_14F08[]; // vtable
extern "C" const f32 lbl_1_rodata_15CB0; // 0.0f
extern "C" const f32 lbl_1_rodata_15CB4; // 0.001f
extern "C" const f32 lbl_1_rodata_15CB8; // 1.0f
extern "C" const f32 lbl_1_rodata_15CBC; // 10.0f

extern "C" void fn_1_EFBC4(HudPlace* self, void* mgr);
extern "C" void fn_1_E9D88(void* fonts);

extern "C" HudPlace* fn_1_FC1A4(HudPlace* self, void* mgr) {
    void* pool;

    fn_1_EFBC4(self, mgr);
    self->vtable = lbl_1_data_14F08;
    self->speed[0] = lbl_1_rodata_15CB0;
    self->speed[1] = lbl_1_rodata_15CB4;
    self->speed[2] = lbl_1_rodata_15CB0;
    self->angle[0] = lbl_1_rodata_15CB0;
    self->angle[1] = lbl_1_rodata_15CB0;
    self->angle[2] = lbl_1_rodata_15CB0;
    self->target[0] = lbl_1_rodata_15CB0;
    self->target[1] = lbl_1_rodata_15CB8;
    self->target[2] = lbl_1_rodata_15CB0;
    self->fast[0] = lbl_1_rodata_15CB0;
    self->fast[1] = lbl_1_rodata_15CBC;
    self->fast[2] = lbl_1_rodata_15CB0;
    self->place = -1;
    self->lettersOffset.x = lbl_1_rodata_15CB0;
    self->lettersOffset.y = lbl_1_rodata_15CB0;
    self->lettersOffset.z = lbl_1_rodata_15CB0;
    self->spinning[0] = 0;
    self->spinning[1] = 0;
    self->spinning[2] = 0;
    pool = lbl_1_bss_3AEC0;
    fn_1_E9D88(lbl_1_bss_3B46C);
    self->text = fn_1_E56D0(pool, (char*)lbl_1_data_14E70);
    self->text->attach(pool);
    return self;
}
