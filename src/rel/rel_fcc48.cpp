// REL unit .text 0xFCC48..0xFCEFC: constructor of the HUD icon column
// (property setter in rel_fcf5c.cpp).
#include "rel/hud_icons.h"

extern "C" u8 lbl_1_data_13500[]; // base vtable
extern "C" u8 lbl_1_data_14F40[]; // unit string table
extern "C" u8 lbl_1_data_150D4[]; // vtable
extern "C" Vec3 lbl_1_bss_3FE4C;
extern "C" const f32 lbl_1_rodata_15CD0; // 1.0f
extern "C" const f32 lbl_1_rodata_15CD4; // 32.0f
extern "C" const f32 lbl_1_rodata_15CD8; // 64.0f
extern "C" const f32 lbl_1_rodata_15CDC; // 512.0f
extern "C" const f32 lbl_1_rodata_15CE0;

extern "C" void fn_1_FCEFC();
extern "C" void fn_80007024(void* array, void (*ctor)(), void* dtor, s32 size, s32 count);
extern "C" void fn_1_EFA58(HudWidget* icon, s32 arg);
extern "C" void fn_1_EE03C(HudWidget* text, void* font);
extern "C" void* fn_1_F765C(const char* name);
extern "C" s32 sprintf(char* out, const char* fmt, ...);

#define STR(off) (strings + (off))

extern "C" HudIcons* fn_1_FCC48(HudIcons* self, s32 arg1) {
    const char* strings = (const char*)lbl_1_data_14F40;
    char number[16];
    f32 color[4];
    void* pool;
    void* font;
    s32 i;

    self->unk0 = arg1;
    self->vtable = lbl_1_data_13500;
    self->unk8 = 0;
    self->unk1C = 0;
    self->vtable = lbl_1_data_150D4;
    fn_80007024(self->iconPos, fn_1_FCEFC, 0, 0xC, 8);
    pool = lbl_1_bss_3AEC0;
    self->horizontal = 0;
    self->iconMoveTime = lbl_1_rodata_15CD0;
    self->iconArcHeight = lbl_1_rodata_15CD4;
    self->numberOffset = lbl_1_bss_3FE4C;
    self->iconSize[0] = lbl_1_rodata_15CD8;
    self->iconSize[1] = lbl_1_rodata_15CD8;
    self->iconInterval = lbl_1_rodata_15CD8;
    self->numEntries = 4;
    self->unk6C = 0;
    self->length = lbl_1_rodata_15CDC;
    for (i = 0; i < 8; i++) {
        self->entry[i] = -1;
        self->state[i] = 0;
    }
    self->icon = fn_1_E56D0(pool, STR(0xC0)); // Icon
    self->icon->attach(pool);
    color[0] = lbl_1_rodata_15CD0;
    color[1] = lbl_1_rodata_15CD0;
    color[2] = lbl_1_rodata_15CD0;
    color[3] = lbl_1_rodata_15CE0;
    self->icon->setColor(color);
    fn_1_EFA58(self->icon, 1);
    for (i = 7; i >= 0; i--) {
        self->movingIcon[i] = fn_1_E56D0(pool, STR(0xC8)); // MovingIcon
        self->movingIcon[i]->attach(pool);
        self->movingIcon[i]->setVisible(0);
        fn_1_EFA58(self->movingIcon[i], 0);
    }
    self->numEntries = 4;
    font = fn_1_F765C(STR(0xD4)); // Bane
    for (i = 0; i < 8; i++) {
        self->text[i] = fn_1_E56D0(pool, STR(0xDC)); // Text
        sprintf(number, STR(0xE4), i + 1);
        self->text[i]->attach(pool);
        fn_1_EE03C(self->text[i], font);
        fn_1_EDD8C(self->text[i], number);
        self->text[i]->setVisible(0);
    }
    return self;
}
