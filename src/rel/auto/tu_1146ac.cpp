// main_rel unit .text 0x1146AC-0x114980
// Constructor of the race standings HUD (see tu_114984.cpp).

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Vec2 {
    f32 x, y;
};

struct Alloc {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(s32 size);      // 0x1C
};

struct Slot {
    void* icon;         // 0x00
    void* portrait;     // 0x04
    void* score;        // 0x08
    void* name;         // 0x0C
    void* state;        // 0x10
    s32 rank;           // 0x14
    s32 value;          // 0x18
    s32 id;             // 0x1C
};

struct Standings {
    Alloc* mgr;         // 0x000
    void* vtable;       // 0x004
    u8 b8;              // 0x008
    u8 pad9[0x13];
    s32 x1C;            // 0x01C
    Slot slots[8];      // 0x020
    Vec2 offset[4];     // 0x120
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
    u8 pad0[0x184];
    s32 kind;           // 0x184
    u8 pad188[4];
    s32 mask;           // 0x18C
};

extern "C" void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
extern "C" void fn_1_114984(Slot* slot);
extern "C" void fn_1_114980();
extern "C" bool fn_1_115510(Standings* self);
extern "C" void* fn_1_EE5E8(void* self, void* mgr);
extern "C" void* fn_1_ED4FC(void* self, void* mgr);
extern "C" Race* lbl_1_bss_28B0;
extern "C" u8 lbl_1_data_13500[];
extern "C" u8 lbl_1_data_16D34[];

extern "C" Standings* fn_1_1146AC(Standings* self, Alloc* mgr) {
    s32 i;

    self->mgr = mgr;
    self->vtable = lbl_1_data_13500;
    self->b8 = 0;
    self->x1C = 0;
    self->vtable = lbl_1_data_16D34;
    fn_80007024(self->slots, (void*)fn_1_114984, 0, sizeof(Slot), 8);
    fn_80007024(self->pos, (void*)fn_1_114980, 0, sizeof(Vec2), 8);

    if (lbl_1_bss_28B0->kind == 0xF) {
        self->mode = 2;
    } else {
        self->mode = lbl_1_bss_28B0->mask == 0 ? 1 : 0;
    }
    if (fn_1_115510(self)) {
        self->count = 6;
    } else {
        self->count = 8;
    }

    for (i = 0; i < 8; i++) {
        self->slots[i].icon = 0;
        self->slots[i].portrait = 0;
        self->slots[i].state = 0;
        self->slots[i].name = 0;
        self->slots[i].score = 0;
    }

    for (i = 0; i < self->count; i++) {
        void* p = mgr->alloc(0x8C);
        if (p) {
            p = fn_1_EE5E8(p, mgr);
        }
        self->slots[i].icon = p;
        p = mgr->alloc(0x8C);
        if (p) {
            p = fn_1_EE5E8(p, mgr);
        }
        self->slots[i].portrait = p;
        switch (self->mode) {
        case 0:
            self->slots[i].state = 0;
            self->slots[i].name = 0;
            break;
        case 1:
            p = mgr->alloc(0x8C);
            if (p) {
                p = fn_1_EE5E8(p, mgr);
            }
            self->slots[i].name = p;
            self->slots[i].state = 0;
            break;
        case 2:
            p = mgr->alloc(0xA8);
            if (p) {
                p = fn_1_ED4FC(p, mgr);
            }
            self->slots[i].state = p;
            self->slots[i].name = 0;
            break;
        }
        p = mgr->alloc(0xA8);
        if (p) {
            p = fn_1_ED4FC(p, mgr);
        }
        self->slots[i].score = p;
    }

    self->lastCount = 0;
    self->centered = 0;
    return self;
}
