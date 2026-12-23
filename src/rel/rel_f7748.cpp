// REL unit .text 0xF7748..0xF8650.
//
// HUD weapon slot element: owns a count label (+0x88) and, for team play, a
// partner icon of the same class (+0x90). Class and field names are local
// placeholders; offsets and call targets are from retail.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Color {
    f32 r, g, b, a;
};

// vtable pointer at +4
struct Widget {
    void* pool; // 0x00
    virtual void v08();
    virtual void setProperty(const char* key, const char* value); // 0x0C
    virtual void load(void* arg);                                 // 0x10
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void update(); // 0x20
    virtual void v24();
    virtual void setColor(const Color* c); // 0x28
    virtual void setVisible(s32 on);       // 0x2C
};

struct Pool {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size); // 0x1C
};

struct Slot : Widget {
    u8 pad08[0x1C - 0x08];
    s32 player; // 0x1C
    u8 pad20[0x30 - 0x20];
    Vec3 pos; // 0x30
    u8 pad3C[0x78 - 0x3C];
    s32 item;     // 0x78
    s32 spin;     // 0x7C
    f32 timer;    // 0x80
    s32 sound;    // 0x84
    Widget* text; // 0x88
    u8 noBlink;   // 0x8C
    u8 pad8D[0x90 - 0x8D];
    Slot* partner;                // 0x90
    f32 startX, startY;           // 0x94
    f32 offsetX, offsetY;         // 0x9C
    f32 speed;                    // 0xA4
    s32 blinkCount;               // 0xA8
    s32 blinkDuration;            // 0xAC
    s32 blinkIndex;               // 0xB0
    s32 blinkTime;                // 0xB4
    u8 padB8;                     // 0xB8
    u8 arrived;                   // 0xB9
    u8 shaking;                   // 0xBA
    u8 padBB;                     // 0xBB
    f32 targetX, targetY;         // 0xBC
    f32 homeX, homeY;             // 0xC4
};

struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual f32 range(f32 lo, f32 hi); // 0x28
};

struct Glob730 {
    u8 pad0[0x98];
    Rng rng; // 0x98
};

struct ItemCfg {
    u32 x0;
    u32 flags; // 0x04
    u8 pad08[0x24 - 0x08];
    s32 item;  // 0x24
    s32 count; // 0x28
};

struct KartState {
    u8 pad0[0x88];
    ItemCfg* cfg; // 0x88
    u8 pad8C[0xBC - 0x8C];
    f32 time; // 0xBC
};

struct Player {
    u8 pad0[0x8];
    KartState* state; // 0x08
    u8 type;          // 0x0C
    u8 padD[0xC6C - 0xD];
    u8 hurry; // 0xC6C
    u8 padC6D[0xC70 - 0xC6D];
    s32 score; // 0xC70
};

struct Inventory {
    u32 x0;
    s32 item;  // 0x04
    s32 count; // 0x08
};

struct Driver {
    u8 pad0[0x40];
    Inventory* inv; // 0x40
};

struct Race {
    u8 pad0[0x194];
    s32 limit; // 0x194
};

struct Clock {
    u8 pad0[8];
    s32 frameMs; // 0x08
};

struct TimeMgr {
    u32 x0;
    Clock* clock; // 0x04
};

struct Hud;

extern "C" {
extern void* lbl_1_bss_12C5C;
extern TimeMgr* lbl_1_bss_84C0;
extern Glob730* lbl_1_bss_730;
extern Race* lbl_1_bss_28B0;
extern Hud* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_14818[];
extern char lbl_1_data_148D8[]; // "font"
extern char lbl_1_data_148E0[]; // "Bane"

void fn_1_EC91C(Slot* self, void* arg);
void fn_1_EED88(Slot* self, const char* key, const char* value);
Widget* fn_1_ED4FC(void* mem, void* pool);
int fn_8003D81C(const char* a, const char* b);
void fn_1_EA444(const char* value, f32* out2);
void fn_1_EA3EC(const char* value, f32* out);
void fn_1_EA394(const char* value, s32* out);
void fn_1_103308(void* mgr, s32 id);
s32 fn_1_1031B8(void* mgr, const char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
Player* fn_1_4EDC8(void* list, s32 index);
Driver* fn_1_4EDD8(void* list, s32 index);
void fn_1_ED15C(Slot* self, const f32* pos2);
void fn_1_ED0E8(Widget* w, const Vec3* pos);
s32 fn_1_59BB8(s32 type);
const f32* fn_1_E81D0(Hud* h, s32 kind, u8 alt, s32 idx);
void fn_1_EF790(Slot* self, const f32* rect);
void fn_1_13A2DC(char* dst, s32 size, const char* fmt, ...);
void fn_1_EDD8C(Widget* w, const char* text);

void fn_1_F7748(Slot* self, void* arg) {
    fn_1_EC91C(self, arg);
    if (self->text == 0) {
        void* pool = self->pool;
        void* mem = ((Pool*)pool)->alloc(0xA8);
        if (mem != 0) {
            mem = fn_1_ED4FC(mem, pool);
        }
        self->text = (Widget*)mem;
        self->text->load(arg);
        self->text->setProperty(lbl_1_data_148D8, lbl_1_data_148E0);
        self->text->setVisible(0);
    }
    if (self->partner != 0) {
        self->partner->load(arg);
    }
}

void fn_1_F7834(Slot* self, const char* key, const char* value) {
    char* strings = lbl_1_data_14818;
    fn_1_EED88(self, key, value);
    if (self->partner != 0) {
        f32 start[2];
        f32 offset[2];
        if (fn_8003D81C(key, strings + 0xD0) == 0) { // "teamstartpos"
            fn_1_EA444(value, start);
            self->startX = start[0];
            self->startY = start[1];
        } else if (fn_8003D81C(key, strings + 0xE0) == 0) { // "teamoffset"
            fn_1_EA444(value, offset);
            self->offsetX = offset[0];
            self->offsetY = offset[1];
        } else if (fn_8003D81C(key, strings + 0xEC) == 0) { // "teamspeed"
            fn_1_EA3EC(value, &self->speed);
        } else if (fn_8003D81C(key, strings + 0xF8) == 0) { // "fadeBlinksCount"
            fn_1_EA394(value, &self->blinkCount);
        } else if (fn_8003D81C(key, strings + 0x108) == 0) { // "fadeBlinksDuration"
            fn_1_EA394(value, &self->blinkDuration);
        } else {
            self->partner->setProperty(key, value);
        }
    }
}

void fn_1_F7974(Slot* self) {
    self->item = 0;
    self->spin = 0;
    self->blinkIndex = self->blinkCount;
    self->blinkTime = self->blinkDuration;
    self->setVisible(0);
    if (self->sound != -1) {
        fn_1_103308(lbl_1_bss_43CDC, self->sound);
        self->sound = -1;
    }
}

// Moves a partner icon towards its target; once there, shakes around home.
void fn_1_F79F0(Slot* self) {
    f32 dx = self->targetX - self->pos.x;
    f32 dy = self->targetY - self->pos.y;
    f32 dist = sqrtf(dx * dx + dy * dy);
    f32 inv = 1.0f / dist;
    dx *= inv;
    dy *= inv;
    Player* player = fn_1_4EDC8(lbl_1_bss_12C5C, self->player);

    static f32 sMoveSpeed = 1000.0f;
    f32 step = 0.001f * (f32)lbl_1_bss_84C0->clock->frameMs *
               (sMoveSpeed * (1.0f - player->state->time / 0.2f));
    if (step >= dist) {
        fn_1_ED15C(self, &self->targetX);
        f32 rx = lbl_1_bss_730->rng.range(-1.0f, 1.0f);
        f32 ry = lbl_1_bss_730->rng.range(-1.0f, 1.0f);
        static f32 sShake = 20.0f;
        self->targetX = self->homeX;
        self->targetY = self->homeY;
        f32 amount = (1.0f - player->state->time / 0.2f) * sShake;
        self->targetX += amount * rx;
        self->targetY += amount * ry;
    } else {
        Vec3 p = self->pos;
        p.x += dx * step;
        p.y += dy * step;
        fn_1_ED0E8(self, &p);
    }

    if (player->state->time <= 0.04f) {
        f32 s = player->state->time / 0.04f;
        Color c;
        c.r = s;
        c.g = s;
        c.b = s;
        c.a = s;
        self->setColor(&c);
    }
}

// Per-frame update.
void fn_1_F7D14(Slot* self) {
    char* strings = lbl_1_data_14818;
    Player* player = fn_1_4EDC8(lbl_1_bss_12C5C, self->player);
    if (player != 0) {
        Driver* driver = fn_1_4EDD8(lbl_1_bss_12C5C, self->player);
        f32 dt = 0.001f * (f32)(u32)lbl_1_bss_84C0->clock->frameMs;
        if (self->shaking) {
            fn_1_F79F0(self);
        }

        if (self->partner != 0) {
            if (player->state->cfg->flags & 0x200) {
                Color grey;
                grey.a = 1.0f;
                grey.r = 0.3f;
                grey.g = 0.3f;
                grey.b = 0.3f;
                self->setColor(&grey);
                if (!self->partner->arrived) {
                    f32 dy = self->partner->pos.y - self->offsetY - self->pos.y;
                    f32 dx = self->partner->pos.x - self->offsetX - self->pos.x;
                    f32 dist = sqrtf(dx * dx + dy * dy);
                    f32 inv = 1.0f / dist;
                    dx *= inv;
                    dy *= inv;
                    self->partner->setVisible(1);
                    self->partner->shaking = 0;
                    Color white;
                    white.r = 1.0f;
                    white.g = 1.0f;
                    white.b = 1.0f;
                    white.a = 1.0f;
                    self->partner->setColor(&white);
                    f32 step = self->speed * dt;
                    if (dist < step) {
                        Vec3 p;
                        p.x = self->pos.x + self->offsetX;
                        p.y = self->pos.y + self->offsetY;
                        p.z = 0.0f;
                        fn_1_ED0E8(self->partner, &p);
                        self->partner->arrived = 1;
                    } else {
                        Vec3 p = self->partner->pos;
                        p.x -= dx * step;
                        p.y -= dy * step;
                        p.z -= 0.0f;
                        fn_1_ED0E8(self->partner, &p);
                    }
                } else if (player->state->time < 0.2f && !self->partner->shaking) {
                    self->partner->shaking = 1;
                    self->partner->homeX = self->partner->pos.x;
                    self->partner->homeY = self->partner->pos.y;
                    self->partner->targetX = self->partner->homeX;
                    self->partner->targetY = self->partner->homeY;
                }
            } else {
                Color white;
                white.r = 1.0f;
                white.g = 1.0f;
                white.b = 1.0f;
                white.a = 1.0f;
                self->setColor(&white);
                Vec3 p;
                p.x = self->startX;
                p.y = self->startY;
                p.z = 0.0f;
                fn_1_ED0E8(self->partner, &p);
                self->partner->setVisible(0);
                self->partner->shaking = 0;
                self->partner->arrived = 0;
            }
            self->partner->update();
        }

        s32 item;
        s32 count;
        if (self->partner != 0) {
            ItemCfg* cfg = player->state->cfg;
            if (cfg->flags & 0x200) {
                item = cfg->item;
                count = cfg->count;
            } else {
                item = driver->inv->item;
                count = driver->inv->count;
            }
        } else if (player->state->cfg->flags & 0x200) {
            item = driver->inv->item;
            count = driver->inv->count;
        } else {
            item = 0;
            count = 0;
        }

        if (player->hurry && self->timer > 0.0f && self->timer < 2.0f) {
            if (player->state->cfg->flags & 0x200) {
                if (self->timer < 0.5f) {
                    self->timer = -1.0f;
                }
            } else if (self->timer < 2.0f) {
                self->timer = -1.0f;
            }
        }

        self->timer -= dt;
        if (self->timer < 0.0f && !(player->state->cfg->flags & 0x800)) {
            u8 alt = lbl_1_bss_28B0->limit <= player->score;
            s32 idx = fn_1_59BB8(player->type);
            fn_1_EF790(self, fn_1_E81D0(lbl_1_bss_3AEC0, item, alt, idx));
            if (item == 0xF || (u32)(item - 0x10) <= 3 || item == 0x14) {
                char buf[0x10];
                fn_1_13A2DC(buf, 0x10, strings + 0x11C, count); // "%d"
                fn_1_EDD8C(self->text, buf);
                self->text->setVisible(1);
                fn_1_ED0E8(self->text, &self->pos);
            } else {
                self->text->setVisible(0);
            }
            void* mgr = lbl_1_bss_43CDC;
            if (self->sound != -1) {
                fn_1_103308(mgr, self->sound);
                self->sound = -1;
                fn_1_1031B8(mgr, strings + 0x120, 0, 0, 0, 0.0f, 1.0f); // "hud:weapon_chosen"
            }
        } else if (dt > 0.0f) {
            self->spin++;
            if (self->spin >= 0x15) {
                self->spin = 1;
            }
            fn_1_EF790(self, fn_1_E81D0(lbl_1_bss_3AEC0, self->spin, 0, 1));
        }

        if (item != self->item) {
            if (item == 0) {
                self->text->setVisible(0);
                self->setVisible(0);
                if (self->blinkCount > 0 && !self->noBlink) {
                    self->blinkTime = self->blinkDuration * 2;
                    self->blinkIndex = 0;
                }
                self->timer = 0.0f;
            } else {
                self->spin = 1;
                fn_1_EF790(self, fn_1_E81D0(lbl_1_bss_3AEC0, self->spin, 0, 1));
                self->setVisible(1);
                if ((u32)(self->spin - 0xF) <= 4 || self->spin == 0x14) {
                    char buf[0x10];
                    fn_1_13A2DC(buf, 0x10, strings + 0x11C, 3);
                    fn_1_EDD8C(self->text, buf);
                    self->text->setVisible(1);
                    fn_1_ED0E8(self->text, &self->pos);
                } else {
                    self->text->setVisible(0);
                }
                self->timer = (player->state->cfg->flags & 0x200) ? 1.0f : 3.0f;
                if (self->sound == -1) {
                    self->sound = fn_1_1031B8(lbl_1_bss_43CDC, strings + 0x134, 0, 0, 0, 0.0f,
                                              1.0f); // "hud:weapon_ticking"
                }
                self->blinkIndex = -1;
            }
            self->item = item;
        } else if (item == 0 && self->blinkIndex >= 0) {
            self->blinkTime -= lbl_1_bss_84C0->clock->frameMs;
            while (self->blinkTime < 0) {
                self->blinkTime += self->blinkDuration * 2;
                self->blinkIndex++;
            }
            if (self->blinkIndex < self->blinkCount) {
                self->setVisible(self->blinkTime < self->blinkDuration);
            } else {
                self->blinkIndex = -1;
                self->setVisible(0);
            }
        }
    } else {
        self->setVisible(0);
    }
}
} // extern "C"
