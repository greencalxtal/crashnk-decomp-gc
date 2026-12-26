// REL unit .text 0x1011F4..0x1018CC (HUD): property setter and per-frame
// update of the seven-icon element built by fn_1_101038 (rel_10096c.cpp):
// markers along the bottom of the screen for the karts behind the player.

#include "rel/hud_icon.h"
#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Driver {
    u8 pad00[8];
    u16 id;         // 0x08
    u8 pad0A[0x24 - 0x0A];
    s32 team;       // 0x24
};

struct Kart {
    u8 pad00[8];
    Driver* driver; // 0x08
    u8 pad0C[0x58 - 0x0C];
    Vec3 pos;       // 0x58
};

struct Node {
    Node* next;
    u8 pad04[4];
    Kart* kart;     // 0x08
};

struct Panel : HudElem {
    HudIcon* icons[7]; // 0x20
    f32 minBack;       // 0x3C
    f32 maxBack;       // 0x40
    f32 minLeft;       // 0x44
    f32 maxLeft;       // 0x48
    f32 maxScale;      // 0x4C
    f32 minScale;      // 0x50
    f32 yPos;          // 0x54
    f32 minX;          // 0x58
    f32 maxX;          // 0x5C
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_14254;
extern "C" u8* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_4AD4;
extern "C" f32 lbl_1_bss_42BDC; // added to the distance behind
extern "C" signed char lbl_1_bss_42BE0; // its init guard
extern "C" char lbl_1_data_15608[]; // string pool, see the offsets below

extern "C" void fn_1_EA2F4(void* self, const char* name, const char* value);
extern "C" void fn_1_EA3EC(const char* value, void* field);
extern "C" int fn_8003D81C(const char* a, const char* b); // strcmp
extern "C" Kart* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_E340(Node** out, void* list);  // begin
extern "C" void fn_1_1F9D8(Node** out, void* list); // end
extern "C" void* fn_1_13E8C(void* self, s32 i);
extern "C" void* fn_1_147AC(void* self, const s32* table, s32 count);
extern "C" void fn_1_1B864(const void* self, Vec3* pos, Vec3* forward, Vec3* up);
extern "C" void fn_800AD76C(Vec3* v, Vec3* b);
extern "C" void fn_1_E84B4(s32 player, Vec3* in, Vec3* out);
extern "C" void fn_1_ED0E8(void* icon, Vec3* pos);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);

extern "C" void fn_1_1011F4(Panel* self, const char* name, const char* value) {
    char* names = lbl_1_data_15608;
    fn_1_EA2F4(self, name, value);
    if (fn_8003D81C(name, names + 0xEC) == 0 ||   // "size"
        fn_8003D81C(name, names + 0xF4) == 0) {   // "texture"
        for (int i = 0; i < 7; i++)
            self->icons[i]->set(name, value);
    } else if (fn_8003D81C(name, names + 0x120) == 0) { // "minback"
        fn_1_EA3EC(value, &self->minBack);
    } else if (fn_8003D81C(name, names + 0x128) == 0) { // "maxback"
        fn_1_EA3EC(value, &self->maxBack);
    } else if (fn_8003D81C(name, names + 0x130) == 0) { // "minleft"
        fn_1_EA3EC(value, &self->minLeft);
    } else if (fn_8003D81C(name, names + 0x138) == 0) { // "maxleft"
        fn_1_EA3EC(value, &self->maxLeft);
    } else if (fn_8003D81C(name, names + 0x140) == 0) { // "minscale"
        fn_1_EA3EC(value, &self->minScale);
    } else if (fn_8003D81C(name, names + 0x14C) == 0) { // "maxscale"
        fn_1_EA3EC(value, &self->maxScale);
    } else if (fn_8003D81C(name, names + 0x158) == 0) { // "ypos"
        fn_1_EA3EC(value, &self->yPos);
    } else if (fn_8003D81C(name, names + 0x158) == 0) { // "ypos" again in retail
        fn_1_EA3EC(value, &self->yPos);
    } else if (fn_8003D81C(name, names + 0x160) == 0) { // "minx"
        fn_1_EA3EC(value, &self->minX);
    } else if (fn_8003D81C(name, names + 0x168) == 0) { // "maxx"
        fn_1_EA3EC(value, &self->maxX);
    }
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" void fn_1_101400(Panel* self) {
    void* list = lbl_1_bss_14254;
    Kart* own = fn_1_4EDC8(lbl_1_bss_12C5C, self->w1C);
    Node* it = 0;
    if (!list || !own || *(s32*)(lbl_1_bss_28B0 + 0x24C) != 6)
        return;

    s32 kind = 1;
    void* camera = fn_1_147AC(fn_1_13E8C(lbl_1_bss_4AD4, self->w1C), &kind, 1);
    if (!camera)
        return;

    Vec3 eye, forward, up;
    fn_1_1B864(camera, &eye, &forward, &up);
    Vec3 side;
    side.x = forward.x;
    side.y = forward.y;
    side.z = forward.z;
    fn_800AD76C(&side, &up);
    if (!lbl_1_bss_42BE0) {
        lbl_1_bss_42BE0 = 1;
        lbl_1_bss_42BDC = 10.0f;
    }

    s32 count = 0;
    Node* first;
    fn_1_E340(&first, list);
    it = first;
    for (;;) {
        Node* end;
        fn_1_1F9D8(&end, list);
        if (it == end)
            break;
        Kart* kart = it->kart;
        if (kart != own && kart->driver) {
            Vec3 pos;
            pos.x = kart->pos.x;
            pos.y = kart->pos.y;
            pos.z = kart->pos.z;
            Vec3 d;
            d.x = eye.x - pos.x;
            d.y = eye.y - pos.y;
            d.z = eye.z - pos.z;
            f32 back = -(forward.x * d.x + forward.y * d.y + forward.z * d.z);
            f32 lateral = side.x * d.x + side.y * d.y + side.z * d.z;

            Vec3 screen;
            if (back < 0.0f) {
                // Project the kart mirrored in front of the camera.
                f32 dist = lbl_1_bss_42BDC + sqrtf(-back);
                Vec3 mirrored = forward;
                mirrored.x *= dist;
                mirrored.y *= dist;
                mirrored.z *= dist;
                mirrored.x += pos.x;
                mirrored.y += pos.y;
                mirrored.z += pos.z;
                fn_1_E84B4(self->w1C, &mirrored, &screen);
            }

            if (back < 0.0f && back < self->maxBack && back > self->minBack &&
                lateral < self->maxLeft && lateral > self->minLeft && 0.0f < screen.z &&
                screen.z < 1.0f) {
                Vec3 out;
                out.x = MAX(MIN(screen.x, self->maxX), self->minX);
                out.y = self->yPos;
                out.z = 0.0f;
                fn_1_ED0E8(self->icons[count], &out);
                self->icons[count]->show(1);
                Driver* driver = kart->driver;
                self->icons[count]->setImage(
                    fn_1_E82DC(lbl_1_bss_3AEC0, driver->team, driver->id));
            } else {
                self->icons[count]->show(0);
            }
            count++;
        }
        it = it->next;
    }
    for (; count < 7; count++)
        self->icons[count]->show(0);
}
