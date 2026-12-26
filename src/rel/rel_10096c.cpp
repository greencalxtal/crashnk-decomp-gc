// REL unit .text 0x10096C..0x101198 (HUD): the kart-marker element (property
// setter, depth comparator, per-frame update) and the constructor of the
// seven-icon element that follows it.
//
// Offsets, calls and arguments from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_10096c.s).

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
    u8 pad28[0x88 - 0x28];
    u8* state;      // 0x88
    u8 pad8C[0xB3 - 0x8C];
    u8 hidden;      // 0xB3
    u8 padB4[0xC0 - 0xB4];
    u8 hasTarget;   // 0xC0
    u8 padC1[3];
    s32 target;     // 0xC4
};

struct Kart {
    u8 pad00[8];
    Driver* driver; // 0x08
    u8 slot;        // 0x0C
    u8 pad0D[0x58 - 0x0D];
    Vec3 pos;       // 0x58
};

struct Node {
    Node* next;
    u8 pad04[4];
    Kart* kart;     // 0x08
};

struct KartData {
    u8 pad00[0x20];
    Vec3 up;        // 0x20
};

// Projected marker: screen position, then what to draw.
struct Entry {
    Vec3 pos;       // 0x00
    s32 team;       // 0x0C
    s32 id;         // 0x10
};

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_14254;
extern "C" u8* lbl_1_bss_28B0;
extern "C" char lbl_1_data_15608[]; // string pool, see the offsets below
extern "C" char lbl_1_data_15778[]; // vtable

extern "C" void fn_1_EA2F4(void* self, const char* name, const char* value);
extern "C" void fn_1_EA3EC(const char* value, void* field);
extern "C" void fn_1_EA444(const char* value, void* field);
extern "C" void fn_1_EA4AC(const char* value, void* field);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int sscanf(const char* s, const char* format, ...);
extern "C" Kart* fn_1_4EDC8(void* list, s32 idx);
extern "C" void fn_1_E340(Node** out, void* list);  // begin
extern "C" void fn_1_1F9D8(Node** out, void* list); // end
extern "C" KartData* fn_1_59F14(Kart* kart);
extern "C" void fn_1_E84B4(s32 player, Vec3* in, Vec3* out);
extern "C" void fn_8007B464(void* base, s32 count, s32 size,
                            int (*compare)(Entry**, Entry**));
extern "C" void fn_1_ED0E8(void* icon, Vec3* pos);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);
extern "C" s32 fn_1_E8AB0(void* mgr, s32 id);

extern "C" void fn_1_10096C(Markers* self, const char* name, const char* value) {
    char* names = lbl_1_data_15608;
    fn_1_EA2F4(self, name, value);
    if (strcmp(name, names + 0xCC) == 0) {          // "zOffset"
        fn_1_EA3EC(value, &self->zOffset);
    } else if (strcmp(name, names + 0xD4) == 0) {   // "maxDistance"
        fn_1_EA3EC(value, &self->maxDistance);
    } else if (strcmp(name, names + 0xE0) == 0) {   // "hotPoint"
        fn_1_EA444(value, self->hotPoint);
    } else if (strcmp(name, names + 0xEC) == 0 ||   // "size"
               strcmp(name, names + 0xF4) == 0) {   // "texture"
        for (int i = 0; i < 7; i++)
            self->icons[i]->set(name, value);
    } else if (strcmp(name, names + 0xFC) == 0) {   // "teamOnly"
        int on;
        if (sscanf(value, names + 0x108, &on) == 1) // "%d"
            self->teamOnly = on == 1;
    } else if (strcmp(name, names + 0x10C) == 0) {  // "leadOffset"
        fn_1_EA4AC(value, self->leadOffset);
    } else if (strncmp(name, names + 0x118, 4) == 0) { // "lead"
        for (int i = 0; i < 7; i++)
            self->leads[i]->set(name + 4, value);
    }
}

extern "C" int fn_1_100B3C(Entry** a, Entry** b) {
    Entry* second = *b;
    Entry* first = *a;
    f32 zb = second->pos.z;
    f32 za = first->pos.z;
    if (za > zb)
        return 1;
    if (za < zb)
        return -1;
    return 0;
}

extern "C" void fn_1_100B70(Markers* self) {
    void* list = lbl_1_bss_14254;
    Kart* own = fn_1_4EDC8(lbl_1_bss_12C5C, self->w1C);
    if (!list)
        return;

    Entry entries[7];
    Entry* order[7];
    s32 count = 0;
    Node* it;
    fn_1_E340(&it, list);
    for (;;) {
        Node* end;
        fn_1_1F9D8(&end, list);
        if (it == end)
            break;
        Node* node = it;
        it = node->next;
        Kart* kart = node->kart;
        if (kart == own)
            continue;
        Driver* driver = kart->driver;
        if (!driver || driver->hidden || (*(s32*)(driver->state + 4) & 0x10))
            continue;

        if (self->teamOnly && own) {
            Driver* mine = own->driver;
            if (!(mine->hasTarget && mine->target == kart->slot)) {
                if (*(s32*)(lbl_1_bss_28B0 + 0x18C) == 0 || mine->team != driver->team)
                    continue;
            }
            f32 dx = own->pos.x - kart->pos.x;
            f32 dy = own->pos.y - kart->pos.y;
            f32 dz = own->pos.z - kart->pos.z;
            if (sqrtf(dx * dx + dy * dy + dz * dz) > self->maxDistance)
                continue;
        }

        KartData* data = fn_1_59F14(kart);
        Vec3 pos;
        pos.x = data->up.x;
        pos.y = data->up.y;
        pos.z = data->up.z;
        pos.x *= self->zOffset;
        pos.y *= self->zOffset;
        pos.z *= self->zOffset;
        pos.x += kart->pos.x;
        pos.y += kart->pos.y;
        pos.z += kart->pos.z;
        Entry* e = &entries[count];
        fn_1_E84B4(self->w1C, &pos, &e->pos);
        count++;
        e->team = driver->team;
        e->id = kart->driver->id;
    }

    s32 i;
    for (i = 0; i < count; i++)
        order[i] = &entries[i];
    fn_8007B464(order, count, 4, fn_1_100B3C);

    for (i = 0; i < count; i++) {
        Entry* e = order[i];
        if (0.0f < e->pos.z && e->pos.z < 1.0f) {
            e->pos.x -= self->hotPoint[0];
            e->pos.y -= self->hotPoint[1];
            e->pos.z = 0.0f;
            fn_1_ED0E8(self->icons[i], &e->pos);
            self->icons[i]->setImage(fn_1_E82DC(lbl_1_bss_3AEC0, e->team, e->id));
            self->icons[i]->show(1);
            Vec3 lead;
            lead.x = e->pos.x - self->leadOffset[0];
            lead.y = e->pos.y - self->leadOffset[1];
            lead.z = e->pos.z - self->leadOffset[2];
            fn_1_ED0E8(self->leads[i], &lead);
            self->leads[i]->show(fn_1_E8AB0(lbl_1_bss_3AEC0, e->id));
        } else {
            self->icons[i]->show(0);
            self->leads[i]->show(0);
        }
    }
    for (; i < 7; i++) {
        self->icons[i]->show(0);
        self->leads[i]->show(0);
    }
}

struct Panel : HudElem {
    HudIcon* icons[7];  // 0x20
    f32 layout[9];      // 0x3C
};

extern "C" Panel* fn_1_101038(Panel* self, void* owner) {
    self->owner = owner;
    hudElemCtor(self);
    self->vt = lbl_1_data_15778;
    self->layout[0] = -15.0f;
    self->layout[1] = 3.0f;
    self->layout[2] = -40.0f;
    self->layout[3] = 40.0f;
    self->layout[4] = 1.5f;
    self->layout[5] = 0.5f;
    self->layout[6] = 410.0f;
    self->layout[7] = 50.0f;
    self->layout[8] = 560.0f;
    void* mgr = lbl_1_bss_3AEC0;
    for (int i = 0; i < 7; i++) {
        self->icons[i] = fn_1_E56D0(mgr, lbl_1_data_156C8);
        self->icons[i]->init(mgr);
        self->icons[i]->show(0);
    }
    return self;
}
