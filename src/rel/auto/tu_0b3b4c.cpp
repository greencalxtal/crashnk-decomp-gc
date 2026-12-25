// main_rel unit .text 0xB3B4C-0xB58DC: item use (fn_1_B52BC) and the
// projectile/drop spawners it reaches through fn_1_B4F78. Type and member
// names are local placeholders; only offsets and call targets come from retail.

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

typedef Vec4 Vec3_F8784;

struct GlowSrc {
    u8 pad0[0x40];
    f32 size;       // 0x40
    u8 pad44[0xC];
    Vec4 color;     // 0x50
};

struct Glow {
    f32 size;
    f32 pad[3];
    Vec4 color;
};

struct Xform {
    u8 pad0[0x10];
    Vec4 axisB;     // 0x10
    Vec4 up;        // 0x20
    Vec4 axisC;     // 0x30
    u8 pad40[0x54];
    GlowSrc* glow;  // 0x94
};

struct XformRef {
    Xform* xform;
};

struct Car {
    u8 pad0[0x2C];
    XformRef* ref;  // 0x2C
    u8 pad30[0x3B0];
    s32 mode;       // 0x3E0
};

struct Ent;

// the item slot at Ent+0x80
struct Slot {
    s32 unk0;
    Ent* owner;     // 0x04
    s32 item;       // 0x08
    s32 count;      // 0x0C
    s32 startTime;  // 0x10
    s32 useTime;    // 0x14
};

struct Ent {
    u8 pad0[0x10];
    Vec3 pos;       // 0x10
    u8 pad1C[0x5C];
    Car* car;       // 0x78
    u8 pad7C[4];
    Slot* slot;     // 0x80
    u8 pad84[4];
    void* effects;  // 0x88
    u8 pad8C[4];
    s32 cnt90;      // 0x90
    s32 cnt94;      // 0x94
    s32 cnt98;      // 0x98
    u8 pad9C[4];
    s32 cntA0;      // 0xA0
    u8 padA4[0x38];
    s32 group;      // 0xDC
    u8 padE0[0x70];
    u8 flag150;     // 0x150
    u8 pad151[7];
    Ent* source;    // 0x158
};

struct Config {
    u8 pad0[0x200];
    f32 arcHeight;  // 0x200
    s32 arcTime;    // 0x204
    u8 pad208[0x48];
    f32 f250;       // 0x250
    s32 f254;       // 0x254
    u8 pad258[0x48];
    s32 dropCount;  // 0x2A0
    f32 dropStep;   // 0x2A4
};

struct Factory {
    void** vtable;
};

struct World {
    u8 pad0[0x30];
    Vec4 hit;       // 0x30
};

struct WorldRef {
    u8 pad0[0x74];
    World* world;   // 0x74
};

struct Mgr {
    u8 pad0[0x54];
    void* pool;     // 0x54
};

struct Holder {
    u8 pad0[0x2C];
    void** ref;     // 0x2C
};

struct Spawned {
    u8 pad0[0x70];
    Holder* holder; // 0x70
    u8 pad74[4];
    s32 f78;        // 0x78
};

struct Item {
    u8 pad0[0xE8];
    u8 flags[4];    // 0xE8
    u8 padEC[4];
    s32 id;         // 0xF0
};

struct Clock {
    u8 pad0[4];
    struct {
        u8 pad0[0xC];
        s32 time;   // 0x0C
    }* counter;     // 0x04
};

struct Node {
    Node* next;     // 0x00
    s32 unk4;
    struct Obj* object; // 0x08
};

// game object in the manager's list
struct Obj {
    u8 pad0[4];
    void** vtable;  // 0x04
    u8 type;        // 0x08
    u8 pad9[0x2F];
    u32 flags;      // 0x38
    s32 kind;       // 0x3C
    Ent* owner;     // 0x40
    u8 pad44[0x74];
    u8 flip;        // 0xB8
    u8 canFlip;     // 0xB9
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;       // 0x08
    u8 type;        // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Obj* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
extern Mgr* lbl_1_bss_730;
extern struct { u8 pad0[0x60]; u32 f60; }* lbl_1_bss_27C0;
extern Clock* lbl_1_bss_84C0;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_36990;
extern s32 lbl_1_bss_37DF4;
extern Config* lbl_1_bss_3ECE4;
extern WorldRef* lbl_1_bss_60E68;
extern f32 lbl_1_rodata_15078;  // 2.0
extern f32 lbl_1_rodata_15084;  // 1.0
extern f32 lbl_1_rodata_150B0;  // -20.0

Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
void fn_1_2D6E8(void* a, void* b);
void* fn_1_136A10(void* a, s32 b);
u8 fn_1_232BAC(void* world, Vec4* start, Vec4* end, s32 a, void* b);
u8 fn_1_5744C(void* self);
void fn_1_8B920(void* a, void* b);
void fn_1_AF5A4(Slot* self);
void fn_1_AF964(Slot* self);
void fn_1_B0230(Slot* self);
void fn_1_B0908(Slot* self);
void fn_1_B12D8(Slot* self);
void fn_1_B16A4(Slot* self);
void fn_1_B1B74(Slot* self);
void fn_1_B2074(Slot* self, Vec4* dir, s32 value, s32 flag);
void fn_1_B2D50(Slot* self, Vec4* dir, s32 value);
void fn_1_B58F0(Vec4* out, Slot* self);
void fn_1_B6EBC(void* self, f32 v);
void* fn_1_BB928(void* self, void* factory, Vec4* pos, Ent* owner);
void fn_1_C1010(void* effects, s32 id, u8 on, s32 time);
void fn_1_C1530(void* p, s32 a, s32 b);
u8 fn_1_C15BC(void* self, s32 bit);
u8 fn_1_C15FC(void* self, s32 bit);
void fn_1_D07F8(Item* self, const Vec4* a, const Vec4* b, s32 count, f32 t);
Item* fn_1_D7ACC(void* unused, Vec4* pos, Glow* glow, Ent* owner, s32 d);
Item* fn_1_D7B6C(void* unused, Vec4* pos, Glow* glow, Vec3* scale, Ent* owner, s32 e);
s32 fn_1_F8784(void* mesh, s32 index, Vec3_F8784* pos, s32* value);

s32 fn_1_B3B4C(Slot* self, Vec4* dir, s32 value);
s32 fn_1_B3D50(Slot* self, Vec4* dir, s32 value);
Item* fn_1_B41E4(Slot* self, Vec4* dir, s32 value);
Item* fn_1_B457C(Slot* self, Vec4* dir, s32 value);
Item* fn_1_B4914(Slot* self, Vec4* dir, s32 value);
s32 fn_1_B4CAC(Slot* self, Vec4* pos, Vec4* off, s32 mode);
s32 fn_1_B4F78(Slot* self, s32 index);
s32 fn_1_B52BC(Slot* self);
}

static inline Xform* GetXform(Ent* ent) { return ent->car->ref->xform; }

static inline void Scaled(Vec4& out, const Vec4& v, f32 s) {
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    out.w = v.w;
}

template <class T>
static inline void Add3(Vec4& out, const T& v) {
    out.x += v.x;
    out.y += v.y;
    out.z += v.z;
}

static inline void GetGlow(Glow& glow, Ent* ent) {
    GlowSrc* src = GetXform(ent)->glow;
    glow.size = src->size;
    glow.color = src->color;
}

extern "C" s32 fn_1_B3B4C(Slot* self, Vec4* dir, s32 value) {
    Vec4 pos;
    Glow glow;

    Scaled(pos, GetXform(self->owner)->up, lbl_1_rodata_15078);
    Add3(pos, self->owner->pos);
    fn_1_B4CAC(self, &pos, dir, value);

    Ent* ent = self->owner;
    GetGlow(glow, ent);
    Factory* f = (Factory*)fn_1_136A10(lbl_1_bss_730->pool, 1);
    Spawned* obj = (Spawned*)((void* (*)(Factory*, s32))f->vtable[7])(f, 0xD0);
    if (obj) {
        obj = (Spawned*)fn_1_BB928(obj, f, &pos, ent);
    }
    fn_1_8B920(*obj->holder->ref, &glow);
    obj->f78 = lbl_1_bss_3ECE4->f254;
    fn_1_B6EBC(obj, lbl_1_bss_3ECE4->f250);
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return 0;
}

// sweeps 20 units down from `from` and snaps it to the hit point
static inline void DropToGround(Vec4& from, const Vec4& up) {
    Vec4 to;
    Scaled(to, up, lbl_1_rodata_150B0);
    Add3(to, from);
    World* world = lbl_1_bss_60E68->world;
    if (fn_1_232BAC(world, &from, &to, 0, 0)) {
        from = world->hit;
    }
}

extern "C" s32 fn_1_B3D50(Slot* self, Vec4* dir, s32 value) {
    s32 count = lbl_1_bss_3ECE4->dropCount;
    f32 step = lbl_1_bss_3ECE4->dropStep;

    for (s32 i = 0; i < count; i++) {
        Vec4 start;
        Vec4 pos;
        Vec4 along;
        Glow glow;
        Vec3 scale;
        f32 dist = step * (f32)i;

        Ent* ent = self->owner;
        start.x = ent->pos.x;
        start.y = ent->pos.y;
        start.z = ent->pos.z;
        start.w = lbl_1_rodata_15084;
        Xform* x = GetXform(ent);
        Scaled(pos, x->up, lbl_1_rodata_15078);
        Add3(pos, ent->pos);
        Scaled(along, x->axisC, dist);
        Add3(pos, along);
        fn_1_B4CAC(self, &pos, dir, value);

        DropToGround(pos, GetXform(self->owner)->up);

        ent = self->owner;
        GetGlow(glow, ent);
        scale.x = lbl_1_rodata_15084;
        scale.y = lbl_1_rodata_15084;
        scale.z = lbl_1_rodata_15084;
        Item* item = fn_1_D7B6C(lbl_1_bss_36990, &start, &glow, &scale, ent, 0);
        if (item->flags[3] == 0) {
            item->id = lbl_1_bss_37DF4++;
        }
        item->flags[3] = 1;
        fn_1_D07F8(item, &pos, &GetXform(self->owner)->up,
                   lbl_1_bss_3ECE4->arcTime, lbl_1_bss_3ECE4->arcHeight);
    }
    return 0;
}

// one thrown item; `flag` selects which of the Item kind bytes is set
static inline Item* Throw(Slot* self, Vec4* dir, s32 value, s32 flag) {
    Vec4 base;
    Vec4 start;
    Vec4 pos;
    Vec4 again;
    Glow glow;

    fn_1_B58F0(&base, self);
    start.x = base.x;
    start.y = base.y;
    start.z = base.z;
    start.w = lbl_1_rodata_15084;
    Scaled(pos, GetXform(self->owner)->up, lbl_1_rodata_15078);
    fn_1_B58F0(&again, self);
    Add3(pos, again);
    fn_1_B4CAC(self, &pos, dir, value);

    DropToGround(pos, GetXform(self->owner)->up);

    Ent* ent = self->owner;
    GetGlow(glow, ent);
    Item* item = fn_1_D7ACC(lbl_1_bss_36990, &start, &glow, ent, 0);
    item->flags[flag] = 1;
    fn_1_D07F8(item, &pos, &GetXform(self->owner)->up,
               lbl_1_bss_3ECE4->arcTime, lbl_1_bss_3ECE4->arcHeight);
    return item;
}

extern "C" Item* fn_1_B41E4(Slot* self, Vec4* dir, s32 value) {
    return Throw(self, dir, value, 1);
}

extern "C" Item* fn_1_B457C(Slot* self, Vec4* dir, s32 value) {
    return Throw(self, dir, value, 2);
}

extern "C" Item* fn_1_B4914(Slot* self, Vec4* dir, s32 value) {
    return Throw(self, dir, value, 0);
}

extern "C" s32 fn_1_B4CAC(Slot* self, Vec4* pos, Vec4* off, s32 mode) {
    switch (mode) {
    case 0:
    case 3:
        Add3(*pos, *off);
        break;
    case 1: {
        // offset is in the owner's local frame
        Xform* x = GetXform(self->owner);
        Vec4 up, b, c;
        Scaled(up, x->up, off->z);
        Add3(*pos, up);
        Scaled(b, x->axisB, off->y);
        Add3(*pos, b);
        Scaled(c, x->axisC, off->x);
        Add3(*pos, c);
        break;
    }
    case 2:
        *pos = *off;
        break;
    }
    return 1;
}

static inline void SetW(Vec4& out, const Vec3_F8784& v) {
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    out.w = lbl_1_rodata_15084;
}

extern "C" s32 fn_1_B4F78(Slot* self, s32 index) {
    Vec3_F8784 p;
    s32 value;
    Vec4 dir;
    s32 type = fn_1_F8784((u8*)lbl_1_bss_3ECE4 + 0x49C, index - 1, &p, &value);

    switch (type) {
    case 0:
        SetW(dir, p);
        fn_1_B4914(self, &dir, value);
        break;
    case 1:
        SetW(dir, p);
        fn_1_B41E4(self, &dir, value);
        break;
    case 2:
        SetW(dir, p);
        fn_1_B2074(self, &dir, value, 0);
        break;
    case 3:
        SetW(dir, p);
        fn_1_B457C(self, &dir, value);
        break;
    case 4:
        SetW(dir, p);
        fn_1_B2D50(self, &dir, value);
        break;
    case 5:
        SetW(dir, p);
        fn_1_B3B4C(self, &dir, value);
        break;
    case 6:
        SetW(dir, p);
        fn_1_B3D50(self, &dir, value);
        break;
    case 7:
    case 24:
        fn_1_B1B74(self);
        break;
    case 8:
    case 25:
        fn_1_AF964(self);
        break;
    case 9:
    case 21:
        fn_1_B0908(self);
        break;
    case 10:
    case 22:
        SetW(dir, p);
        fn_1_B2074(self, &dir, value, 1);
        break;
    case 11:
        fn_1_B16A4(self);
        break;
    case 12:
    case 26:
        fn_1_AF5A4(self);
        break;
    }
    return 1;
}

extern "C" s32 fn_1_B52BC(Slot* self) {
    if (self->owner->car->mode == 0xB) {
        return 0;
    }
    if (fn_1_C15BC(self->owner->effects, 6) || fn_1_C15BC(self->owner->effects, 12) ||
        fn_1_C15BC(self->owner->effects, 11) || fn_1_C15BC(self->owner->effects, 14)) {
        return 0;
    }
    if (fn_1_C15BC(self->owner->effects, 10)) {
        return 0;
    }
    Ent* ent = self->owner;
    if (ent->cnt94 > 0 || ent->cntA0 > 0 || ent->flag150 != 0 || ent->cnt98 > 0 ||
        ent->cnt90 > 0 || ent->car->mode == 9) {
        return 0;
    }

    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 8, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Obj* o = it.cur.node->object;
        if (o->owner == self->owner) {
            if (o->kind == 4) {
                ((void (*)(Obj*))o->vtable[13])(o);
                return 1;
            }
            if (o->kind == 0xE && self->item == 0 && o->canFlip) {
                o->flip = !o->flip;
                return 1;
            }
        }
        it.next(mask, type);
    }

    void* effects = self->owner->effects;
    s32 now = lbl_1_bss_84C0->counter->time;
    s32 wait = fn_1_C15BC(effects, 9) ? 1000 : 3000;
    s32 reset = fn_1_C15BC(self->owner->effects, 9) ? 500 : 1000;
    if (self->startTime + wait > now) {
        if (self->startTime + reset < now) {
            self->startTime = 0;
        }
        return 0;
    }
    if (self->useTime + 400 > now) {
        return 0;
    }

    effects = self->owner->effects;
    switch (self->item) {
    case 2:
    case 19:
        fn_1_AF964(self);
        break;
    case 6:
    case 20:
        fn_1_AF5A4(self);
        break;
    case 1:
    case 18:
        fn_1_B1B74(self);
        break;
    case 5:
        fn_1_B16A4(self);
        break;
    case 3:
    case 15:
        fn_1_B0908(self);
        break;
    case 14:
        fn_1_B0230(self);
        self->count = 0;
        break;
    case 4:
    case 16:
        fn_1_B12D8(self);
        break;
    case 7:
        if (!fn_1_C15FC(effects, 0)) {
            return 0;
        }
        fn_1_C1530(effects, 0, 0);
        break;
    case 8:
        if (!fn_1_C15FC(effects, 2)) {
            return 0;
        }
        fn_1_C1530(effects, 2, 0);
        break;
    case 9:
        if (!fn_1_C15FC(effects, 4)) {
            return 0;
        }
        fn_1_C1530(effects, 4, 0);
        break;
    case 11: {
        // hits every other racer; the owner's side gets the timed effect
        it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type2 = it.type;
        u32 mask2 = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = (Ent*)it.cur.node->object;
            if (o->car->mode != 0xB) {
                Ent* owner = self->owner;
                if (o == owner || o->source == owner ||
                    (lbl_1_bss_27C0->f60 != 0 && owner->group == o->group &&
                     owner->group != 0)) {
                    void* target = o->effects;
                    fn_1_C1010(target, 3, fn_1_5744C(owner), 1);
                } else {
                    fn_1_C1530(o->effects, 3, 0);
                    o->slot->item = 0;
                    o->slot->count = 0;
                }
            }
            it.next(mask2, type2);
        }
        break;
    }
    case 12:
    case 17:
        if (!fn_1_C15FC(effects, 1)) {
            return 0;
        }
        fn_1_C1530(effects, 1, 0);
        break;
    case 13:
        if (!fn_1_C15FC(effects, 5)) {
            return 0;
        }
        fn_1_C1530(effects, 5, 0);
        break;
    }

    if (--self->count <= 0) {
        self->item = 0;
        self->count = 0;
    }
    self->useTime = lbl_1_bss_84C0->counter->time;
    return 1;
}
