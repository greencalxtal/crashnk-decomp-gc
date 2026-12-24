// REL unit .text 0x57614..0x57B2C (8 functions): player object. Reset at
// the start position, team score, type tests, respawn timers and the
// "finished" flag.
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

struct List;
struct Ent;

struct Node {
    Node* next;   // 0x00
    s32 unk4;
    Ent* object;  // 0x08
};

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);  // end of list

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 v[4];
} __attribute__((aligned(16)));

struct Rot {
    f32 v[8];  // the size retail reserves; same buffer as in tu_02c544.cpp
} __attribute__((aligned(16)));

struct Drv {
    u8 pad0[8];
    f32 x, y, z;  // 0x08
    u8 pad14[4];
    s32 slots;    // 0x18

    void setPos(f32 px, f32 py, f32 pz) { x = px; y = py; z = pz; }
};

struct Ent {
    void* alloc;           // 0x00
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void place(Vec4* pos, Rot* rot);  // 0x28

    u8 type;               // 0x08
    u8 pad9[7];
    Vec3 pos;              // 0x10
    u8 pad1C[0x1C];
    u32 flags;             // 0x38
    u8 pad3C[0x3C];
    void* car;             // 0x78
    Drv* drv;              // 0x7C
    void* f80;             // 0x80
    u8 pad84[4];
    void* effects;         // 0x88
    s32 f8C;               // 0x8C
    s32 f90;               // 0x90
    s32 f94;               // 0x94
    s32 f98;               // 0x98
    s32 f9C;               // 0x9C
    s32 fA0;               // 0xA0
    u8 padA4[0xC];
    s32 fB0;               // 0xB0
    u8 padB4[0x18];
    s32 fCC;               // 0xCC
    u8 padD0[8];
    s32 slot;              // 0xD8
    s32 team;              // 0xDC
    s32 fE0;               // 0xE0
    s32 fE4;               // 0xE4
    s32 fE8;               // 0xE8
    s32 fEC[8];            // 0xEC
    s32 f10C[8];           // 0x10C
    s32 f12C;              // 0x12C
    s32 score;             // 0x130
    s32 ownScore;          // 0x134
    u8 f138;               // 0x138
    u8 f139;               // 0x139
    u8 f13A;               // 0x13A
    u8 f13B;               // 0x13B
    s32 f13C;              // 0x13C
    s32 timer140;          // 0x140
    u8 f144;               // 0x144
    s32 f148;              // 0x148
    s32 f14C;              // 0x14C
    u8 finished;           // 0x150
    u8 f151;               // 0x151
    s32 f154;              // 0x154
    u8 pad158[0x10];
    f32 f168;              // 0x168
};

struct Game {
    u8 pad0[0x54];
    s32 kind;  // 0x54
    s32 mode;  // 0x58
};

struct Session {
    u8 pad0[0x60];
    s32 f60;   // 0x60
    u8 pad64[0x130];
    u8 f194;   // 0x194
};

// Same list iterator as rel_564b4.cpp.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;  // 0x08
    u8 type;   // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Ent* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
extern Game* lbl_1_bss_27C0;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_9A2C;
extern Session* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_22108;
extern const f32 lbl_1_rodata_14620;  // 0.0f

void* memset(void*, int, unsigned long);
void fn_1_27E48(void* machine, s32 state);
Iterator fn_1_2D79C(void* manager, s32 a, u8 b);
void fn_1_309A0(void* a, Ent* b);
s32 fn_1_59B08(s32 type);
void fn_1_82618(void* self, s32 idx);
void fn_1_944E4(void* car, s32 on);
void fn_1_9F060(void* mgr, s32 slot, s32 team, Vec4* pos, Rot* rot);
void fn_1_9F190(void* mgr, Drv* drv);
s32 fn_1_9FAF8(void* mgr, Drv* drv, s32 a);
void fn_1_B58DC(void* self);
void fn_1_C16DC(void* effects);
void fn_1_57AD4(Ent* self, u8 finished);
void fn_1_57B2C(Ent* self, u8 v);
}

// Modes that start every player from the last slot.
static inline u8 startsLast() {
    u8 result = 0;
    switch (lbl_1_bss_27C0->kind) {
    case 0:
        switch (lbl_1_bss_27C0->mode) {
        case 1:
        case 2:
            result = 1;
            break;
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        result = 1;
        break;
    }
    return result;
}

extern "C" {
void fn_1_57614(Ent* self, void* arg) {
    if (arg != 0 && startsLast()) {
        self->slot = self->drv->slots - 1;
    }
    Rot rot;
    Vec4 pos;
    fn_1_9F060(lbl_1_bss_22108, self->slot, self->team, &pos, &rot);
    self->place(&pos, &rot);
    fn_1_9F190(lbl_1_bss_22108, self->drv);
    fn_1_C16DC(self->effects);
    fn_1_B58DC(self->f80);
    self->fCC = 0;
    self->score = 0;
    self->ownScore = 0;
    self->f138 = 0;
    self->f139 = 0;
    self->f13A = 0;
    self->f8C = 0;
    self->f90 = 0;
    self->fA0 = 0;
    self->f94 = 0;
    self->f98 = 0;
    self->timer140 = 0;
    self->f144 = 0;
    self->fB0 = 0;
    self->f9C = 0;
    self->f154 = 0;
    self->f12C = 0;
    self->fE0 = 0;
    self->fE4 = 0;
    self->fE8 = 0;
    memset(self->fEC, 0, sizeof(self->fEC));
    memset(self->f10C, 0, sizeof(self->f10C));
    fn_1_57AD4(self, 0);
    fn_1_57B2C(self, 0);
    self->f168 = lbl_1_rodata_14620;
}

void fn_1_577C0(Ent* self) {
    if (self->team != 0) {
        Iterator it;
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (o != self && o->team == self->team) {
                o->score++;
            }
            it.next(mask, type);
        }
    }
    self->score++;
    self->ownScore++;
    fn_1_309A0(lbl_1_bss_9A2C, self);
    fn_1_27E48(&self->pos, 5);
}

s32 fn_1_5792C(Ent* self) {
    switch (self->type) {
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
        return 1;
    }
    return 0;
}

s32 fn_1_57954(Ent* self) {
    return fn_1_59B08(self->type) == 4;
}

void fn_1_57984(Ent* self, u8 on, s32 time) {
    if (self->timer140 > 0) {
        return;
    }
    self->f13B = on;
    if (on) {
        self->f148 = time;
        self->f13C = time;
    }
}

void fn_1_579A8(Ent* self, s32 idx) {
    if (lbl_1_bss_1ED2C->f60 != -1 || lbl_1_bss_1ED2C->f194) {
        return;
    }
    if (self->timer140 == 0) {
        self->f14C = idx;
        self->timer140 = 2500;
    } else if (self->timer140 == -1) {
        fn_1_82618(lbl_1_bss_1ED2C, idx);
    }
}

void fn_1_57A18(Ent* self, const Vec3* p) {
    Vec3 v;
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    self->pos = v;
    Vec3 w;
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    if (self->drv != 0) {
        self->drv->setPos(w.x, w.y, w.z);
        fn_1_9FAF8(lbl_1_bss_22108, self->drv, 0);
    }
    if (self->timer140 == 0) {
        self->timer140 = 1750;
        self->f144 = 1;
    }
}

void fn_1_57AD4(Ent* self, u8 finished) {
    if (self->finished != finished) {
        self->finished = finished;
        if (self->finished) {
            fn_1_944E4(self->car, 1);
        } else {
            fn_1_944E4(self->car, 0);
        }
    }
}
}
