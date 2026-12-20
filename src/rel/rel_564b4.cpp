// REL unit .text 0x564B4..0x57348 (12 functions; carved from auto/tu_0556f4).
//
// Kart-ish game object ("Ent": flags +0x38, kind +0x3C, owner +0x40, position
// +0x10..+0x18, state machine at +0x10 driven by fn_1_27E48). Type, member and
// helper names are local placeholders: only offsets and call targets are
// verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

struct Car {
    u8 pad0[0x3E0];
    s32 mode;               // 0x3E0
    u8 pad1[0x490 - 0x3E4];
    f32 speed;              // 0x490
};

struct Counter {
    u8 pad0[8];
    s32 step;               // 0x08
    s32 time;               // 0x0C
};

struct Clock {
    u8 pad0[4];
    Counter* counter;       // 0x04
};

struct Ent;

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    Ent* object;            // 0x08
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

struct Ent {
    u8 pad0[8];
    u8 type;                // 0x08
    u8 pad9;
    u16 index;              // 0x0A
    u8 padC[4];
    f32 x, y, z;            // 0x10
    u8 pad1C[0x1C];
    u32 flags;              // 0x38
    s32 kind;               // 0x3C
    Ent* owner;             // 0x40
    u8 pad44[0x2F];
    u8 flip;                // 0x73
    u8 pad74[4];
    Car* car;               // 0x78
    u8 pad7C[4];
    Counter* counter;       // 0x80
    u8 pad84[0x1C];
    s32 hits;               // 0xA0
    s32 hitTime;            // 0xA4
    s32 hitCount;           // 0xA8
    u8 hitLatch;            // 0xAC
    u8 padAD[3];
    Ent* target;            // 0xB0   (also +0xB8 u8 for kind 0xE)
    s32 targetIndex;        // 0xB4
    f32 targetDist;         // 0xB8
    u8 hasTarget;           // 0xBC
    u8 padBD[3];
    s32 scanTimer;          // 0xC0
    f32 targetDist2;        // 0xC4
    u8 hasTarget2;          // 0xC8
    u8 padC9[0xB];
    s32 team;               // 0xD4  (index into the tables below)
    u8 padD8[4];
    s32 group;              // 0xDC
    s32 cntE0;              // 0xE0
    s32 cntE4;              // 0xE4
    s32 cntE8;              // 0xE8
    s32 cntEC[8];           // 0xEC
    s32 cnt10C[8];          // 0x10C
    s32 sum;                // 0x12C
    s32 amount;             // 0x130
    s32 amountMax;          // 0x134
    u8 pad138[0x19];
    u8 active;              // 0x151
    u8 pad152[2];
    s32 handle;             // 0x154
    u8 pad158[8];
    Ent* link;              // 0x160
    s32 cooldown;           // 0x164
};

// the extra u8 layer around the comparisons is required: it is what makes
// mwcc materialise the boolean (subf/addic/subfe, cntlzw) before branching
static inline u8 Test(u8 value) { return value; }

// list and cur live in a base class, and the copy assignment is explicit
struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct IterRaw {
    List* volatile list;
    Node* cur;
    u32 mask;
    u8 type;
};

struct Iterator : ListIt {
    u32 mask;               // 0x08
    u8 type;                // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    // filter values are parameters: retail keeps them in registers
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
extern Clock* lbl_1_bss_84C0;
extern void* lbl_1_bss_967C;
extern s32 lbl_1_bss_36DB4;
extern struct { u8 pad[0x54]; s32 a; s32 b; }* lbl_1_bss_27C0;
extern void* lbl_1_bss_9A2C;
extern struct { u8 pad[0x28]; struct { u8 pad[0x1C]; f32 v; }* p; }* lbl_1_bss_1ED2C;
extern f32 lbl_1_rodata_14620;
extern f32 lbl_1_rodata_14670;
extern f32 lbl_1_rodata_14674;

Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
void fn_1_27E48(void* self, s32 state);
void fn_1_D94E0(s32 a, Ent* ent, s32 n);
void fn_1_DA288(s32 a, Ent* ent);
void fn_1_DA6D4(s32 a, s32 handle, s32 flag);
void fn_1_DA7A4(s32 a, Ent* ent, s32 handle, f32 lo, f32 hi);
void fn_1_57B2C(Ent* ent, s32 arg);
s32 fn_1_2D7F4(void* mgr, Ent* ent);
Ent* fn_1_2D7D0(void* mgr, s32 index);
void fn_1_2D890(void* mgr, Ent* ent, s32 index, s32 flag);
void fn_1_307C4(void* a, Ent* b, Ent* c);

void fn_1_564B4(Ent* self, s32 amount) {
    if (lbl_1_bss_27C0->a == 0 && lbl_1_bss_27C0->b == 5) {
        return;
    }
    s32 n = amount;
    if (self->amountMax < amount) {
        n = self->amountMax;
    }
    if (n == 0) {
        return;
    }
    self->amount -= n;
    self->amountMax -= n;
    fn_1_D94E0(lbl_1_bss_36DB4, self, n);
    if (self->group != 0) {
        Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (o != self && o->group == self->group) {
                o->amount -= n;
            }
            it.next(mask, type);
        }
    }
    fn_1_27E48(&self->x, 6);
}

void fn_1_56664(Ent* self) {
    if (self->active != 0) {
        fn_1_DA288(lbl_1_bss_36DB4, self);
        fn_1_57B2C(self, 0);
    }
}

void fn_1_566B8(Ent* self) {
    Counter* c = lbl_1_bss_84C0->counter;
    s32 now = c->time;
    s32 step = c->step;
    if (self->hits <= 0) {
        return;
    }
    if (self->hitTime < 0) {
        self->hitTime += step;
        if (self->hitTime <= 0) {
            return;
        }
        self->hitTime = 0;
        return;
    }
    u8 hit = 0;
    if (self->car->mode == 4 && self->car->speed > lbl_1_rodata_14620) {
        hit = 1;
    }
    if (hit) {
        if (self->hitLatch) {
            return;
        }
        self->hitCount++;
        self->hitLatch = 1;
        if (self->hitCount == 1) {
            self->hitTime = now;
            return;
        }
        if (self->hitCount <= 1) {
            return;
        }
        if (now - self->hitTime > 0xCE4) {
            self->hitTime = now;
            self->hitCount = 1;
            return;
        }
        if (self->hitCount <= 4) {
            return;
        }
        self->hits = 0;
    } else {
        self->hitLatch = 0;
    }
}

void fn_1_567B0(Ent* self) {
    self->link = 0;
    if (self->cooldown > 0) {
        self->cooldown -= lbl_1_bss_84C0->counter->step;
        if (self->cooldown < 0) {
            self->cooldown = 0;
        }
    }
    if (!(self->flags & 2)) {
        return;
    }
    void* mgr = lbl_1_bss_967C;
    if (*(u32*)((u8*)mgr + 0x12C) != 0) {
        Iterator it;
    it = fn_1_2D79C(mgr, 8, 255);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_2B4A0(it.list))) {
            Ent* o = it.cur.node->object;
            if (o->kind == 0xE && o->owner == self) {
                self->link = o;
                break;
            }
            it.next(mask, type);
        }
    }
    Ent* l = self->link;
    if (l != 0 && *(u8*)((u8*)l + 0xB8) != 0 && self->counter->step != 0) {
        *(u8*)((u8*)l + 0xB8) = 0;
        *(u8*)((u8*)self->link + 0xB9) = 0;
        self->link = 0;
    }
    s32 idx = fn_1_2D7F4(mgr, self);
    if (idx != -1) {
        Ent* e = fn_1_2D7D0(mgr, idx);
        l = self->link;
        if (l != 0 && *(u8*)((u8*)l + 0xB8) != 0) {
            if (e != l) {
                fn_1_2D890(mgr, l, idx, 0);
            }
        } else if (e != self) {
            fn_1_2D890(mgr, self, idx, 0);
        }
    }
}

void fn_1_569D8(Ent* self) {
    if (!(self->flags & 2)) {
        return;
    }
    u8 scan = 0;
    if (self->hasTarget || self->hasTarget2) {
        scan = 1;
    }
    self->scanTimer -= lbl_1_bss_84C0->counter->step;
    if (self->scanTimer <= 0) {
        scan = 1;
        self->scanTimer = 300;
    }
    if (!scan) {
        return;
    }
    void* mgr = lbl_1_bss_967C;
    f32 best = 100000.0f;
    Ent* found = 0;
    Iterator it;
    it = fn_1_2D79C(mgr, 8, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Ent* o = it.cur.node->object;
        if (o->kind == 3 && o->target == self) {
            f32 dx = o->x - self->x;
            f32 dy = o->y - self->y;
            f32 dz = o->z - self->z;
            f32 d = dz * dz + (dx * dx + dy * dy);
            if (d < best) {
                best = d;
                found = o;
            }
        }
        it.next(mask, type);
    }
    if (found != 0) {
        self->hasTarget = 1;
        self->targetIndex = found->index;
        self->targetDist = sqrtf(best);
    } else {
        self->hasTarget = 0;
    }
    best = 100000.0f;
    found = 0;
    it = fn_1_2D79C(mgr, 16, 255);
    type = it.type;
    mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Ent* o = it.cur.node->object;
        if (o->kind == 6 && *(Ent**)((u8*)o + 0xF4) == self) {
            f32 dx = o->x - self->x;
            f32 dy = o->y - self->y;
            f32 dz = o->z - self->z;
            f32 d = dz * dz + (dx * dx + dy * dy);
            if (d < best) {
                best = d;
                found = o;
            }
        }
        it.next(mask, type);
    }
    if (found != 0) {
        self->hasTarget2 = 1;
        self->targetDist2 = sqrtf(best);
    } else {
        self->hasTarget2 = 0;
    }
}

u32 fn_1_56EDC(Ent* self) {
    return self->handle != 0 ? 1 : 0;
}

void fn_1_56EEC(Ent* self, s32 handle) {
    self->handle = handle;
    fn_1_27E48(&self->x, 1);
}

void fn_1_56F18(Ent* self) {
    self->cntE4++;
    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Ent* o = it.cur.node->object;
        if (o->group == self->group) {
            o->cntE0++;
            o->cntEC[self->team]++;
        } else {
            o->cntE8++;
            o->cnt10C[self->team]++;
        }
        it.next(mask, type);
    }
    fn_1_DA6D4(lbl_1_bss_36DB4, self->handle, 1);
    self->handle = 0;
    fn_1_307C4(lbl_1_bss_9A2C, self, self);
    fn_1_27E48(&self->x, 2);
}

void fn_1_570C8(Ent* self) {
    fn_1_DA6D4(lbl_1_bss_36DB4, self->handle, 0);
    self->handle = 0;
}

void fn_1_57110(Ent* self) {
    if (self->handle != 0) {
        fn_1_DA7A4(lbl_1_bss_36DB4, self, self->handle, lbl_1_rodata_14620, lbl_1_rodata_14670);
        self->handle = 0;
        fn_1_27E48(&self->x, 3);
    }
}

void fn_1_57184(Ent* self) {
    f32 v = lbl_1_bss_1ED2C->p->v;
    if (self->flip != 0) {
        fn_1_DA7A4(lbl_1_bss_36DB4, self, self->handle, -v, v);
    } else {
        fn_1_DA7A4(lbl_1_bss_36DB4, self, self->handle, lbl_1_rodata_14674 - v, lbl_1_rodata_14674 + v);
    }
    self->handle = 0;
    fn_1_27E48(&self->x, 3);
}

void fn_1_57228(Ent* self, s32 add) {
    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Ent* o = it.cur.node->object;
        if (o->group == self->group) {
            o->sum += add;
        }
        it.next(mask, type);
    }
}
}
