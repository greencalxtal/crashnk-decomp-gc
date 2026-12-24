// main_rel unit .text 0xF3938-0xF3F90 (HUD): popup element update, properties
// and spawn.
#include "rel/hud_popup.h"
#include "fake_tgmath.h"

extern "C" u8 fn_1_7FF2C(void* menu, s32 field, s32 index);
extern "C" s32 fn_1_83708(void* menu, s32 mode);
extern "C" void fn_800AD840(Vec3* out, Vec3* from, Vec3* to, f32 t);
extern "C" void fn_1_EA3EC(const char* value, f32* out);
extern "C" void fn_1_EA52C(const char* value, Vec3* out);
extern "C" void* fn_1_E8238(void* mgr, const char* name, s32 player);
extern "C" void fn_1_E84B4(s32 player, Vec3* in, Vec3* out);
extern "C" char lbl_1_data_14480[];
extern "C" char lbl_1_data_144EC[];
extern "C" char lbl_1_data_144F8[];
extern "C" const f32 lbl_1_rodata_15AB8;
extern "C" const f32 lbl_1_rodata_15ABC;
extern "C" const f32 lbl_1_rodata_15AC0;
extern "C" const f32 lbl_1_rodata_15AC4;
extern "C" const f32 lbl_1_rodata_15AD0;
extern "C" const f32 lbl_1_rodata_15AD4;

// Shows the record time to beat (m, s, hundredths) and hides both popups.
extern "C" void fn_1_F3938(Popup* self) {
    u8 buf[0x32];
    void* menu = lbl_1_bss_1ED2C;
    s32 track = S32AT(lbl_1_bss_28B0, 0x17C);
    s32 mode;
    if (fn_1_7FF2C(menu, track, 5)) {
        mode = 5;
    } else if (fn_1_7FF2C(menu, track, 4)) {
        mode = 5;
    } else if (fn_1_7FF2C(menu, track, 3)) {
        mode = 4;
    } else {
        mode = 3;
    }
    f32 t = lbl_1_rodata_15AB8 * (f32)fn_1_83708(menu, mode);
    f32 sec = lbl_1_rodata_15ABC;
    if (t < sec) {
        sec = t;
    }
    s32 whole = (s32)sec;
    s32 min = (s32)(sec / lbl_1_rodata_15AC0);
    s32 cs = (s32)(lbl_1_rodata_15AC4 * (sec - (f32)whole));
    s32 s = (s32)(sec - lbl_1_rodata_15AC0 * (f32)min);
    fn_1_13A2DC(buf, 0x32, lbl_1_data_14480, min, s, cs);
    fn_1_EDD8C(self, buf);
    self->next = 0;
    for (s32 i = 0; i < 2; i++) {
        self->items[i].text->v2C(0);
    }
}

// Flies each visible popup towards the target, then hides it.
extern "C" void fn_1_F3B10(Popup* self) {
    f32 dt = lbl_1_rodata_15AB8 * (f32)S32AT(PAT(lbl_1_bss_84C0, 4), 8);
    for (s32 i = 0; i < 2; i++) {
        PopupItem* item = &self->items[i];
        if (U8AT(item->text, 0x44) != 0) {
            if (item->t >= lbl_1_rodata_15AD0) {
                item->text->v2C(0);
            } else {
                item->t = item->speed * dt + item->t;
                item->t = item->t < lbl_1_rodata_15AD0 ? item->t : lbl_1_rodata_15AD0;
                Vec3 out;
                fn_800AD840(&out, &item->pos, &self->target, item->t);
                fn_1_ED0E8(item->text, &out);
            }
        }
    }
}

extern "C" void fn_1_F3C30(Popup* self, const char* name, const char* value) {
    char* data = lbl_1_data_14350;
    if (fn_8003D81C(name, data + 0x140) == 0) {
        fn_1_EA3EC(value, &self->distance);
    } else if (fn_8003D81C(name, data + 0x150) == 0) {
        fn_1_EA52C(value, &self->target);
    } else if (fn_8003D81C(name, data + 0x164) == 0) {
        for (s32 i = 0; i < 2; i++) {
            self->items[i].text->v0C(data + 0xF4, value);
        }
    } else if (fn_8003D81C(name, data + 0x174) == 0) {
        for (s32 i = 0; i < 2; i++) {
            self->items[i].text->v0C(data + 0x108, value);
        }
    } else if (fn_8003D81C(name, data + 0x188) == 0) {
        for (s32 i = 0; i < 2; i++) {
            self->items[i].text->v0C(data + 0x124, value);
        }
    } else {
        fn_1_ED9DC(self, name, value);
    }
}

// Spawns a "+value" popup over the kart of the popup element's player.
extern "C" void fn_1_F3DB8(s32 value) {
    u8 buf[8];
    Popup* self = (Popup*)fn_1_E8238(lbl_1_bss_3AEC0, lbl_1_data_144EC, 0);
    PopupItem* item = &self->items[self->next];
    self->next = (self->next + 1) % 2;
    fn_1_13A2DC(buf, 6, lbl_1_data_144F8, value);
    fn_1_EDD8C(item->text, buf);
    char* kart = (char*)fn_1_4EDC8(lbl_1_bss_12C5C, self->player);
    Vec3 pos;
    pos.x = F32AT(kart, 0x58);
    pos.y = F32AT(kart, 0x5C);
    pos.z = F32AT(kart, 0x60);
    pos.z += lbl_1_rodata_15AD4;
    fn_1_E84B4(self->player, &pos, &pos);
    pos.z = lbl_1_rodata_15AB4;
    item->pos.x = pos.x;
    item->pos.y = pos.y;
    item->pos.z = pos.z;
    fn_1_ED0E8(item->text, &pos);
    item->text->v2C(1);
    item->t = lbl_1_rodata_15AB4;
    f32 dy = item->pos.y - self->target.y;
    f32 dx = item->pos.x - self->target.x;
    f32 dz = item->pos.z - self->target.z;
    f32 d = dx * dx + dy * dy + dz * dz;
    if (d > lbl_1_rodata_15AB4) {
        d = sqrtf(d);
    }
    item->speed = self->distance / d;
}
