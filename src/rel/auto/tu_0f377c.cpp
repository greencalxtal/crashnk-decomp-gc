// main_rel unit .text 0xF377C-0xF38D4 (HUD): popup element constructor.
#include "rel/hud_popup.h"

extern "C" void fn_1_F38D4(void*);
extern "C" void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
extern "C" void* fn_1_E56D0(void* mgr, const char* name);
extern "C" char lbl_1_data_1453C[];
extern "C" const f32 lbl_1_rodata_15AB0;

extern "C" Popup* fn_1_F377C(Popup* self, void* mgr) {
    char* data = lbl_1_data_14350;
    fn_1_ED4FC(self, mgr);
    self->vtable = lbl_1_data_1453C;
    fn_80007024(self->items, (void*)fn_1_F38D4, 0, sizeof(PopupItem), 2);
    void* hud = lbl_1_bss_3AEC0;
    self->next = 0;
    self->distance = lbl_1_rodata_15AB0;
    self->target.x = lbl_1_rodata_15AB4;
    self->target.y = lbl_1_rodata_15AB4;
    self->target.z = lbl_1_rodata_15AB4;
    for (s32 i = 0; i < 2; i++) {
        self->items[i].text = (Elem*)fn_1_E56D0(hud, data + 0xEC);
        self->items[i].text->v10(hud);
        self->items[i].text->v0C(data + 0xF4, data + 0xFC);
        self->items[i].text->v0C(data + 0x108, data + 0x114);
        self->items[i].text->v0C(data + 0x124, data + 0x114);
        self->items[i].text->v2C(0);
    }
    return self;
}
