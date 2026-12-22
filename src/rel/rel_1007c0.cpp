// REL unit .text 0x1007C0..0x100910 (HUD): constructor of the kart-marker
// element (two rows of seven icons; methods in rel_10096c.cpp).

#include "rel/hud_icon.h"

typedef float f32;

extern "C" char lbl_1_data_157A0[];
extern "C" const f32 lbl_1_rodata_15DB8; // 0.0f
extern "C" const f32 lbl_1_rodata_15DBC; // 150.0f

extern "C" Markers* fn_1_1007C0(Markers* self, void* owner) {
    self->owner = owner;
    hudElemCtor(self);
    self->vt = lbl_1_data_157A0;
    f32 zero = lbl_1_rodata_15DB8;
    f32 dist = lbl_1_rodata_15DBC;
    self->hotPoint[0] = zero;
    self->hotPoint[1] = zero;
    self->leadOffset[0] = zero;
    self->leadOffset[1] = zero;
    self->leadOffset[2] = zero;
    self->zOffset = zero;
    self->teamOnly = 0;
    self->maxDistance = dist;
    void* mgr = lbl_1_bss_3AEC0;
    for (int i = 6; i >= 0; i--) {
        self->icons[i] = fn_1_E56D0(mgr, lbl_1_data_156C8);
        self->icons[i]->init(mgr);
        self->icons[i]->show(0);
        self->leads[i] = fn_1_E56D0(mgr, lbl_1_data_156C8);
        self->leads[i]->init(mgr);
        self->leads[i]->show(0);
    }
    return self;
}
