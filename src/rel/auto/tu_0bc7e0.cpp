// main_rel unit .text 0xBC7E0..0xBD5D8: a homing weapon object (vtable pair
// lbl_1_data_113A0): constructor, destructor, homing update (fn_1_BC9B8),
// per-frame update (fn_1_BCEF8), one-shot claim and hit handler.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Vec4 { f32 x, y, z, w; };
struct Scene {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void detach();    // vtable +0x30
};
struct Xform {
    u8 pad0[0x30];
    f32 f30, f34, f38;    // 0x30
    u8 pad3C[4];
    f32 f40;              // 0x40
    u8 pad44[0x50 - 0x44];
    f32 f50, f54, f58, f5C;
};
struct Inner {
    u8 pad0[0x10];
    Vec4 axis;            // 0x10
    u8 pad20[0x94 - 0x20];
    Xform* tr;            // 0x94
};
struct Sub70 { Inner* f0; };
struct Holder70 { u8 pad0[0x2C]; Sub70* f2C; };
struct Info78 {
    u8 pad0[0x2C];
    Sub70* f2C;
    u8 pad30[0x3E0 - 0x30];
    s32 f3E0;             // 0x3E0
};
struct Info7C { u8 pad0[0x18]; s32 f18; };

struct Object {
    void* p0;
    void** vt;            // 0x04
    u8 type;              // 0x08
    u8 pad9[7];
    f32 x, y, z;          // 0x10
    u8 pad1C[0x38 - 0x1C];
    u32 flags;            // 0x38
    u8 pad3C[0x78 - 0x3C];
    Info78* p78;          // 0x78
    Info7C* p7C;          // 0x7C
    u8 pad80[0x88 - 0x80];
    void* p88;            // 0x88
    u8 pad8C[0x98 - 0x8C];
    s32 f98;              // 0x98
    u8 pad9C[0xD0 - 0x9C];
    s32 fD0;              // 0xD0
    u8 padD4[0x158 - 0xD4];
    Object* p158;         // 0x158
};

struct Self {
    void* p0;
    void** vt;            // 0x04
    u8 pad8[0x10 - 8];
    f32 x, y, z;          // 0x10
    u8 pad1C[0x30 - 0x1C];
    void* vt30;           // 0x30
    u8 pad34[0x3C - 0x34];
    s32 f3C;              // 0x3C
    Object* p40;          // 0x40
    u8 b44;               // 0x44
    u8 b45;               // 0x45
    u8 pad46[0x50 - 0x46];
    f32 f50;              // 0x50
    u8 pad54[0x60 - 0x54];
    f32 f60, f64, f68, f6C;
    Holder70* p70;        // 0x70
    s32 f74;              // 0x74
    u8 pad78[0x80 - 0x78];
    f32 f80, f84, f88;    // 0x80
    u8 pad8C[0x94 - 0x8C];
    u8 b94;               // 0x94
    u8 pad95[0xA0 - 0x95];
    Vec4 aim;             // 0xA0
    u8 padB0[0xF0 - 0xB0];
    Object* target;       // 0xF0
    u8 padF4[4];
    s32 fF8;              // 0xF8
    s32 fFC;              // 0xFC
    u8 b100;              // 0x100
    u8 pad101[3];
    s32 f104;             // 0x104
};

struct Node {
    Node* next;
    s32 unk4;
    Object* object;
};
struct List;
struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* list;
    NodeRef cur;
    ListIt() : list(0), cur(0) {}
};

struct Iterator : ListIt {
    u32 mask;
    u8 type;

    Iterator() : mask(0xFFFFFFFF), type(0xFF) {}

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Object* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

struct World {
    u8 pad0[0x150];
    f32 f150, f154;
    u8 pad158[0x184 - 0x158];
    f32 f184;             // 0x184
    u8 pad188[0x198 - 0x188];
    s32 f198;             // 0x198
    u8 pad19C[4];
    s32 f1A0;             // 0x1A0
    u8 pad1A4[0x1C0 - 0x1A4];
    f32 f1C0, f1C4;       // 0x1C0
};
struct Time { u8 pad0[8]; s32 delta; s32 now; };
struct Counter { u8 pad0[4]; Time* time; };

extern "C" {
extern char lbl_1_data_11398[];
extern char lbl_1_data_113A0[];
extern void* lbl_1_bss_60E68;
extern void* lbl_1_bss_967C;
extern World* lbl_1_bss_3ECE4;
extern Counter* lbl_1_bss_84C0;
extern f32 lbl_1_rodata_152A8;
extern f32 lbl_1_rodata_152AC;
extern f32 lbl_1_rodata_152B0;
extern f32 lbl_1_rodata_152B4;
extern f32 lbl_1_rodata_152B8;
extern f32 lbl_1_rodata_152BC;
extern f32 lbl_1_rodata_152C0;

void fn_1_2D79C(Iterator* out, void* manager, s32 a, s32 b);
void* fn_1_B7CD4(void* self, void* a, s32 kind, void* pos, s32 r7, s32 r8,
                 void* owner, f32 f1, f32 f2);
s32 fn_1_231B68(void* mgr, const char* name, void* pos, f32* block, f32 f1,
                f32 f2);
void* fn_1_9D60C(void* a, s32 b, void* c);
void fn_1_230F80(void* mgr, s32 obj);
void fn_1_B7D4C(void* self, s32 a);
void fn_80006E00(void* p);
void fn_1_B6EBC(void* self, f32 v);
void fn_1_B6EC4(void* self, f32* dir);
void fn_1_BD5E0(void* p, void* v);
s32 fn_1_B8784(void* self);
u8 fn_1_B79AC(void* self);
u8 fn_1_C15BC(void* self, s32 bit);
void fn_1_C1604(void* effects, s32 id, s32 v);
void fn_1_C1530(void* p, s32 a, s32 b);
}

static inline void setAim(Self* self, f32 x, f32 y, f32 z) {
    self->aim.x = x;
    self->aim.y = y;
    self->aim.z = z;
    self->aim.w = lbl_1_rodata_152B8;
}

extern "C" void* fn_1_BC7E0(Self* self, void* pool, void* pos, Object* owner) {
    fn_1_B7CD4(self, pool, 0x28, pos, 5, 8, owner, lbl_1_rodata_152A8,
               lbl_1_rodata_152AC);
    self->vt = (void**)lbl_1_data_113A0;
    self->vt30 = lbl_1_data_113A0 + 0x10;
    self->target = 0;
    self->fF8 = 0;
    self->fFC = 0;
    self->b100 = 0;
    self->f104 = 0;
    f32 block[3];
    block[0] = lbl_1_rodata_152B0;
    block[1] = lbl_1_rodata_152B0;
    block[2] = lbl_1_rodata_152B0;
    self->f74 = fn_1_231B68(lbl_1_bss_60E68, lbl_1_data_11398, pos, block,
                            lbl_1_rodata_152B4, lbl_1_rodata_152B8);
    self->p70 = (Holder70*)fn_1_9D60C(self->p0, self->f74, self);
    Xform* t = owner->p78->f2C->f0->tr;
    self->f50 = t->f40;
    self->f60 = t->f50;
    self->f64 = t->f54;
    self->f68 = t->f58;
    self->f6C = t->f5C;
    return self;
}

extern "C" void* fn_1_BC91C(Self* self, s16 count) {
    if (self != 0) {
        self->vt = (void**)lbl_1_data_113A0;
        self->vt30 = lbl_1_data_113A0 + 0x10;
        ((Scene*)self->p70)->detach();
        fn_1_230F80(lbl_1_bss_60E68, self->f74);
        self->f74 = 0;
        fn_1_B7D4C(self, 0);
        if (count > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" s32 fn_1_BC9B8(Self* self) {
    if (self->b100 != 0) {
        setAim(self, self->x, self->y, self->z);
        return 1;
    }
    Object* target = self->target;
    if (target != 0) {
        u8 found = 0;
        f32 dx = target->x - self->x;
        f32 dy = target->y - self->y;
        f32 dz = target->z - self->z;
        Inner* in;
        if (dx * dx + dy * dy + dz * dz < lbl_1_rodata_152BC &&
            (in = self->p70->f2C->f0,
             in->axis.z * self->f88 +
                     (in->axis.x * self->f80 + in->axis.y * self->f84) <
                 lbl_1_rodata_152B0)) {
            fn_1_B6EC4(self, &in->axis.x);
            fn_1_BD5E0(self, 0);
            found = 1;
            self->aim = self->p70->f2C->f0->axis;
            self->aim.x *= lbl_1_rodata_152C0;
            self->aim.y *= lbl_1_rodata_152C0;
            self->aim.z *= lbl_1_rodata_152C0;
            self->aim.x += self->x;
            self->aim.y += self->y;
            self->aim.z += self->z;
            self->f104 = lbl_1_bss_3ECE4->f1A0;
        } else if (self->b44 != 0) {
            f32 range = lbl_1_bss_3ECE4->f1C0 * lbl_1_bss_3ECE4->f1C0;
            s32 now = lbl_1_bss_84C0->time->now;
            Iterator it;
            fn_1_2D79C(&it, lbl_1_bss_967C, 4, 255);
            u8 type = it.type;
            u32 mask = it.mask;
            for (; !Test(!(it.cur != fn_1_2B4A0(it.list))); it.next(mask, type)) {
                Object* o = it.cur.node->object;
                if (o == self->target || o == self->p40 || o->fD0 + 10000 > now)
                    continue;
                Xform* a = o->p78->f2C->f0->tr;
                Inner* b = self->p70->f2C->f0;
                f32 ox = a->f30 - b->tr->f30;
                f32 oy = a->f34 - b->tr->f34;
                f32 oz = a->f38 - b->tr->f38;
                if (oz * oz + (ox * ox + oy * oy) > range)
                    continue;
                if (b->axis.z * oz + (b->axis.x * ox + b->axis.y * oy) >=
                    lbl_1_bss_3ECE4->f1C4) {
                    setAim(self, o->x, o->y, o->z);
                    found = 1;
                    break;
                }
            }
        }
        if (!found) {
            target = self->target;
            setAim(self, target->x, target->y, target->z);
        }
    }
    return fn_1_B8784(self);
}

extern "C" u8 fn_1_BCEF8(Self* self) {
    if (self->f104 == 0) {
        self->target = 0;
        Iterator it;
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        for (; !Test(!(it.cur != fn_1_2B4A0(it.list))); it.next(mask, type)) {
            Object* o = it.cur.node->object;
            if (o->p7C->f18 == 1) {
                self->target = o;
                break;
            }
        }
        if (self->target == 0 || self->target == self->p40)
            self->f104 = lbl_1_bss_3ECE4->f1A0;
    }
    if (self->fFC > 0) {
        self->fFC -= lbl_1_bss_84C0->time->delta;
        if (self->fFC <= 0) {
            if (self->b100 != 0)
                self->f104 = lbl_1_bss_3ECE4->f1A0;
            self->fFC = 0;
            self->fF8 = 0;
            if (self->b44 != 0)
                fn_1_B6EBC(self, lbl_1_bss_3ECE4->f154);
            else
                fn_1_B6EBC(self, lbl_1_bss_3ECE4->f150);
        }
    }
    if (self->f104 == 0 && self->fFC == 0 && self->b100 != 0)
        self->f104 = lbl_1_bss_3ECE4->f1A0;
    if (self->f104 > 0) {
        self->f104 -= lbl_1_bss_84C0->time->delta;
        if (self->f104 <= 0)
            return 1;
        fn_1_B6EBC(self, lbl_1_rodata_152B0);
    }
    if (fn_1_B79AC(self) && self->f104 == 0)
        self->f104 = lbl_1_bss_3ECE4->f1A0;

    f32 px = self->x;
    f32 py = self->y;
    f32 pz = self->z;
    s32 now = lbl_1_bss_84C0->time->now;
    Iterator it;
    fn_1_2D79C(&it, lbl_1_bss_967C, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    for (; !Test(!(it.cur != fn_1_2B4A0(it.list))); it.next(mask, type)) {
        Object* o = it.cur.node->object;
        if (o->fD0 + 5000 > now)
            continue;
        f32 dx = o->x - px;
        f32 dy = o->y - py;
        f32 dz = o->z - pz;
        f32 r = lbl_1_bss_3ECE4->f184;
        if (dz * dz + (dx * dx + dy * dy) < r * r) {
            ((void (*)(Self*, Object*))self->vt[0x38 / 4])(self, o);
            break;
        }
    }
    return self->b45;
}

static inline u8 claim(Self* self) {
    if (self->b94 != 0)
        return 0;
    self->b94 = 1;
    return 1;
}

extern "C" s32 fn_1_BD3E0(Self* self) {
    if (claim(self))
        return 1;
    return 0;
}

extern "C" void fn_1_BD414(Self* self, Object* other) {
    if (self->f104 != 0 || self->b100 != 0)
        return;
    Object* owner = self->p40;
    if (other == owner)
        return;
    if (other != 0 && other->p78 != 0 && other->p78->f3E0 == 0xB)
        return;
    if (owner != 0 && owner->p158 == other) {
        other->fD0 = lbl_1_bss_84C0->time->now;
        fn_1_C1530(other->p88, 0x14, 0);
        return;
    }
    if (other == self->target)
        self->b100 = 1;
    if (self->fFC != 0)
        return;
    if (fn_1_C15BC(other->p88, 2) || fn_1_C15BC(other->p88, 0x13)) {
        other->fD0 = lbl_1_bss_84C0->time->now;
    } else if (fn_1_C15BC(other->p88, 0)) {
        fn_1_C1604(other->p88, 0, 0);
        other->fD0 = lbl_1_bss_84C0->time->now;
    } else {
        ((void (*)(Object*, Object*, s32, u8))other->vt[0x2C / 4])(
            other, self->p40, self->f3C, self->b44);
        other->f98 = lbl_1_bss_3ECE4->f198;
        other->fD0 = lbl_1_bss_84C0->time->now;
        if (other == self->target)
            self->f104 = lbl_1_bss_3ECE4->f1A0;
    }
}
