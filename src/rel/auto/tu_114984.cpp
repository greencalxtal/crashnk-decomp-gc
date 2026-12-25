// main_rel unit .text 0x114984-0x115770
// Race standings HUD: one row per racer (icon, portrait, score and a
// mode-dependent name or state element), sorted by score.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

struct Vec2 {
    f32 x, y;
    Vec2() {}
    Vec2(f32 ax, f32 ay) : x(ax), y(ay) {}
    Vec2(const Vec2& o) : x(o.x), y(o.y) {}
};

inline Vec2 operator+(const Vec2& a, const Vec2& b) { return Vec2(a.x + b.x, a.y + b.y); }
inline Vec2 operator-(const Vec2& a, const Vec2& b) { return Vec2(a.x - b.x, a.y - b.y); }
inline Vec2 operator*(const Vec2& a, f32 s) { return Vec2(a.x * s, a.y * s); }

struct Elem {
    void* mgr;          // vptr at +4
    virtual void v08();
    virtual void set(const char* name, const char* value);  // 0x0C
    virtual void update(void* arg);                         // 0x10
    virtual void draw();                                    // 0x14
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void release();                                 // 0x24
    virtual void setImage(void* image);                     // 0x28
    virtual void setVisible(s32 on);                        // 0x2C
};

struct Slot {
    Elem* icon;         // 0x00
    Elem* portrait;     // 0x04
    Elem* score;        // 0x08
    Elem* name;         // 0x0C
    Elem* state;        // 0x10
    s32 rank;           // 0x14
    s32 value;          // 0x18
    s32 id;             // 0x1C
};

struct Standings {
    void* mgr;          // 0x000
    void* vtable;       // 0x004
    u8 pad8[0x18];
    Slot slots[8];      // 0x020
    Vec2 iconOffset;    // 0x120
    Vec2 portraitOffset; // 0x128
    Vec2 scoreOffset;   // 0x130
    Vec2 extraOffset;   // 0x138
    Vec2 pos[8];        // 0x140
    s32 count;          // 0x180
    s32 mode;           // 0x184
    s32 lastCount;      // 0x188
    Vec2 startPos;      // 0x18C
    Vec2 endPos;        // 0x194
    Vec2 step;          // 0x19C
    u8 centered;        // 0x1A4
};

struct Race {
    u8 pad0[0x18C];
    s32 mask;           // 0x18C
};

struct Game {
    u8 pad0[0x4A4];
    s32 racers;         // 0x4A4
};

struct CharInfo {
    u8 pad0[8];
    u16 charId;         // 0x08
};

struct Racer {
    u8 pad0[8];
    CharInfo* info;     // 0x08
    u8 team;            // 0x0C
};

extern "C" void fn_80006E00(void* p);
extern "C" void fn_8007B464(void* base, s32 count, s32 size, ...);
extern "C" int sprintf(char*, const char*, ...);
extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned long strlen(const char*);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" void fn_1_EA2F4(void* self, const char* name, const char* value);
extern "C" u8 fn_1_EA444(const char* value, f32* out2);
extern "C" void fn_1_ED15C(Elem* self, const Vec2* pos);
extern "C" void fn_1_EDD8C(void* text, const void* str);
extern "C" void fn_1_EF790(void* self, void* image);
extern "C" void* fn_1_E81C0(void* game, s32 idx);
extern "C" void* fn_1_E82DC(void* game, s32 team, s32 id);
extern "C" s32 fn_1_E894C(void* game, s32 id);
extern "C" s32 fn_1_E8994(void* game, s32 id);
extern "C" Racer* fn_1_E8CD8(void* game, s32 i);
extern "C" s32 fn_1_F1FB0(s32 id);
extern "C" Race* lbl_1_bss_28B0;
extern "C" Game* lbl_1_bss_3AEC0;
extern "C" u8 lbl_1_data_13500[];
extern "C" char lbl_1_data_16BD8[];
extern "C" u8 lbl_1_data_16D24[];
extern "C" f32 lbl_1_data_16D30;
extern "C" u8 lbl_1_data_16D34[];

extern "C" bool fn_1_115510(Standings* self);
extern "C" void fn_1_11552C(Standings* self, Slot* slot, s32 rank);
extern "C" void fn_1_115670(Standings* self, const Vec2* start, const Vec2* end);
extern "C" s32 fn_1_1154DC(Slot** a, Slot** b);

extern "C" void fn_1_114984(Slot* slot) {
    slot->icon = 0;
    slot->portrait = 0;
    slot->score = 0;
    slot->name = 0;
    slot->state = 0;
    slot->rank = -1;
    slot->value = 0;
    slot->id = 0;
}

extern "C" Standings* fn_1_1149B0(Standings* self, short flags) {
    if (self) {
        self->vtable = lbl_1_data_16D34;
        for (s32 i = 0; i < 8; i++) {
            if (self->slots[i].icon) {
                self->slots[i].icon->release();
            }
            if (self->slots[i].portrait) {
                self->slots[i].portrait->release();
            }
            if (self->slots[i].score) {
                self->slots[i].score->release();
            }
            if (self->slots[i].name) {
                self->slots[i].name->release();
            }
            if (self->slots[i].state) {
                self->slots[i].state->release();
            }
        }
        if (self) {
            self->vtable = lbl_1_data_13500;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_114AC4(Standings* self, const char* name, const char* value) {
    const char* str = lbl_1_data_16BD8;
    s32 i;

    fn_1_EA2F4(self, name, value);
    if (strcmp(name, str + 0xC0) == 0) {
        fn_1_EA444(value, &self->startPos.x);
    } else if (strcmp(name, str + 0xCC) == 0) {
        fn_1_EA444(value, &self->step.x);
    } else if (strcmp(name, str + 0xD8) == 0) {
        fn_1_EA444(value, &self->endPos.x);
    } else if (strcmp(name, str + 0xE0) == 0) {
        fn_1_EA444(value, &self->iconOffset.x);
    } else if (strcmp(name, str + 0xEC) == 0) {
        fn_1_EA444(value, &self->portraitOffset.x);
    } else if (strcmp(name, str + 0xF8) == 0) {
        fn_1_EA444(value, &self->scoreOffset.x);
    } else if (strcmp(name, str + 0x104) == 0) {
        fn_1_EA444(value, &self->extraOffset.x);
    } else if (strcmp(name, str + 0x10C) == 0) {
        s32 n;
        if (sscanf(value, str + 0x114, &n) == 1) {
            self->centered = n == 1;
        }
    } else if (strlen(name) > 5) {
        if (strncmp(name, str + 0x118, 5) == 0) {
            for (i = 0; i < self->count; i++) {
                self->slots[i].icon->set(name + 5, value);
            }
        } else if (strncmp(name, str + 0x120, 5) == 0) {
            for (i = 0; i < self->count; i++) {
                self->slots[i].portrait->set(name + 5, value);
            }
        } else if (strncmp(name, str + 0x128, 8) == 0) {
            for (i = 0; i < self->count; i++) {
                self->slots[i].score->set(name + 8, value);
            }
        } else if (strncmp(name, str + 0x134, 9) == 0) {
            if (self->mode == 1) {
                for (i = 0; i < self->count; i++) {
                    self->slots[i].name->set(name + 9, value);
                }
            }
        } else if (strncmp(name, str + 0x140, 8) == 0) {
            if (self->mode == 2) {
                for (i = 0; i < self->count; i++) {
                    self->slots[i].state->set(name + 8, value);
                }
            }
        }
    }
}

extern "C" void fn_1_114E3C(Standings* self, void* arg) {
    for (s32 i = 0; i < self->count; i++) {
        self->slots[i].icon->update(arg);
        self->slots[i].portrait->update(arg);
        switch (self->mode) {
        case 0:
            break;
        case 1:
            self->slots[i].name->update(arg);
            break;
        case 2:
            self->slots[i].state->update(arg);
            break;
        }
        self->slots[i].score->update(arg);
    }
}

extern "C" void fn_1_114F30(Standings* self) {
    for (s32 i = 0; i < self->count; i++) {
        self->slots[i].icon->draw();
        self->slots[i].portrait->draw();
        switch (self->mode) {
        case 0:
            break;
        case 1:
            self->slots[i].name->draw();
            break;
        case 2:
            self->slots[i].state->draw();
            break;
        }
        self->slots[i].score->draw();
        fn_1_EDD8C(self->slots[i].score, lbl_1_data_16D24);
    }
}

extern "C" void fn_1_115020(Standings* self) {
    Game* game = lbl_1_bss_3AEC0;
    const char* str = lbl_1_data_16BD8;
    Race* race = lbl_1_bss_28B0;
    Slot* sorted[8];
    s32 i;

    if (self->lastCount != game->racers) {
        if (fn_1_115510(self)) {
            s32 n = 0;
            for (i = 1; i <= 5; i++) {
                if (race->mask & (1 << i)) {
                    self->slots[n].id = i;
                    n++;
                }
            }
            self->count = n;
        } else {
            self->count = game->racers;
        }
        for (i = 0; i < 8; i++) {
            if (self->slots[i].icon) {
                self->slots[i].icon->setVisible(i < self->count);
            }
            if (self->slots[i].portrait) {
                self->slots[i].portrait->setVisible(i < self->count);
            }
            if (self->slots[i].state) {
                self->slots[i].state->setVisible(i < self->count);
            }
            if (self->slots[i].name) {
                self->slots[i].name->setVisible(i < self->count);
            }
            if (self->slots[i].score) {
                self->slots[i].score->setVisible(i < self->count);
            }
        }
        for (i = 0; i < self->count; i++) {
            if (fn_1_115510(self)) {
                self->slots[i].portrait->setImage(fn_1_E82DC(game, self->slots[i].id, -1));
            } else {
                self->slots[i].id = fn_1_E8CD8(game, i)->info->charId;
                self->slots[i].portrait->setImage(fn_1_E82DC(game, 0, self->slots[i].id));
                if (self->mode == 1) {
                    void* image = fn_1_E81C0(game, fn_1_E8CD8(game, i)->team - 1);
                    fn_1_EF790(self->slots[i].name, image);
                }
            }
        }
        Vec2 end = self->endPos;
        Vec2 start = self->startPos;
        fn_1_115670(self, &start, &end);
    }

    for (i = 0; i < self->count; i++) {
        s32 value;
        if (fn_1_115510(self)) {
            value = fn_1_E8994(game, self->slots[i].id);
        } else {
            value = fn_1_E894C(game, self->slots[i].id);
        }
        if (value != self->slots[i].value) {
            char buf[16];
            sprintf(buf, str + 0x114, value);
            fn_1_EDD8C(self->slots[i].score, buf);
            self->slots[i].value = value;
        }
        if (self->mode == 2) {
            switch (fn_1_F1FB0(self->slots[i].id)) {
            case 1:
                fn_1_EDD8C(self->slots[i].state, str + 0x150);
                self->slots[i].state->setVisible(1);
                break;
            case 0:
                self->slots[i].state->setVisible(0);
                break;
            case 2:
                fn_1_EDD8C(self->slots[i].state, str + 0x154);
                self->slots[i].state->setVisible(1);
                break;
            }
        }
    }

    for (i = 0; i < self->count; i++) {
        sorted[i] = &self->slots[i];
    }
    fn_8007B464(sorted, self->count, 4, fn_1_1154DC);
    for (i = 0; i < self->count; i++) {
        if (i != sorted[i]->rank || self->lastCount != game->racers) {
            fn_1_11552C(self, sorted[i], i);
        }
    }
    self->lastCount = game->racers;
}

// Sort comparator: higher value first.
extern "C" s32 fn_1_1154DC(Slot** a, Slot** b) {
    if ((*a)->value < (*b)->value) {
        return 1;
    }
    return (*a)->value > (*b)->value ? -1 : 0;
}

extern "C" bool fn_1_115510(Standings* self) {
    return lbl_1_bss_28B0->mask != 0;
}

extern "C" void fn_1_11552C(Standings* self, Slot* slot, s32 rank) {
    {
        Vec2 p = self->pos[rank] + self->iconOffset;
        fn_1_ED15C(slot->icon, &p);
    }
    {
        Vec2 p = self->pos[rank] + self->portraitOffset;
        fn_1_ED15C(slot->portrait, &p);
    }
    {
        Vec2 p = self->pos[rank] + self->scoreOffset;
        fn_1_ED15C(slot->score, &p);
    }
    switch (self->mode) {
    case 0:
        break;
    case 1: {
        Vec2 p = self->pos[rank] + self->extraOffset;
        fn_1_ED15C(slot->name, &p);
        break;
    }
    case 2: {
        Vec2 p = self->pos[rank] + self->extraOffset;
        fn_1_ED15C(slot->state, &p);
        break;
    }
    }
    slot->rank = rank;
}

extern "C" void fn_1_115670(Standings* self, const Vec2* start, const Vec2* end) {
    if (self->centered) {
        Vec2 size = self->step * (f32)(self->count - 1);
        Vec2 span = *end - *start;
        Vec2 slack = span - size;
        Vec2 first = *start + slack * lbl_1_data_16D30;
        self->pos[0].x = first.x;
        self->pos[0].y = first.y;
    } else {
        self->pos[0].x = start->x;
        self->pos[0].y = start->y;
    }
    for (s32 i = 1; i < self->count; i++) {
        self->pos[i].x = self->pos[i - 1].x + self->step.x;
        self->pos[i].y = self->pos[i - 1].y + self->step.y;
    }
}
