// main_rel unit .text 0x1E39E8-0x1E3FAC

#include "rel/vv_particle.h"

// Menu aspect helpers. Names are placeholders: offsets and call targets are
// verified from the retail code, the class layouts are not known.

struct Pair {
    u32 a, b;
};

// Object holding a table of pairs (+58) and one single pair (+5C).
struct PairOwner {
    u8 pad0[0x58];
    Pair* table;    // 0x58
    Pair single;    // 0x5C
};

struct PairKey {
    u8 pad0[0xC];
    u8 useTable;    // 0x0C
    u8 a;           // 0x0D
    u8 pad0E;
    u8 b;           // 0x0F
};

struct List {
    u8 pad0[8];
    s32 count;    // 0x08
    u8 pad0C[4];
    void** data;  // 0x10
};

struct Item {
    u8 pad0[8];
    void* target;      // 0x08
    PairOwner* owner;  // 0x0C
    void* child;       // 0x10
};

struct Vec3f {
    float x, y, z;
};

struct Bounds {
    u8 pad0[0x10];
    Vec3f max;    // 0x10
};

struct Msg {
    s32 a, b;
    u32 type;
    u32 unused;    // retail reserves the stack slot
};

struct Holder {
    u8 pad0[0x20];
    void* list;    // 0x20
};

// Self of fn_1_1E39E8 and fn_1_1E3DB0.
struct Aspect {
    u8 pad0[0x28];
    Holder* holder;    // 0x28
    Rt* child;         // 0x2C
};

// Self of fn_1_1E3BBC.
struct Changer {
    u8 pad0[8];
    void* target;      // 0x08
    PairOwner* owner;  // 0x0C
};

// Self of fn_1_1E3C4C, fn_1_1E3E1C and fn_1_1E3E94.
struct Group {
    u8 pad0[8];
    void* node;      // 0x08 (PairKey in fn_1_1E3C4C)
    void* parent;    // 0x0C
    Vec3f max;       // 0x10
    u8 pad1C[0x28 - 0x1C];
    List* children;  // 0x28
    List* items;     // 0x2C
};

struct PoolObj {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(u32 size);    // 0x1C
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void release(void* p);    // 0x2C
};

struct Sys {
    u8 pad0[0x54];
    void* pools;    // 0x54
};

extern "C" {
extern Sys* lbl_1_bss_730;
extern void* lbl_1_bss_558F0;
extern void* lbl_80242710;
extern u32 lbl_80242718;
extern u32 lbl_8024271C;
extern u32 lbl_80242724;
extern u32 lbl_80242728;
extern u32 lbl_80242864;
extern const float lbl_1_rodata_17360;

PoolObj* fn_1_136A10(void* pools, s32 index);
void fn_1_1E4080(void* self);
void fn_1_1E412C(void* self);
#ifdef PORT  // PowerPC passes a struct by address
void fn_1_1E423C(void* target, const Pair& value);
#else
void fn_1_1E423C(void* target, Pair value);
#endif
void fn_80058A2C(void* self);
void fn_80058A30(void* self);
u8 fn_8005A5AC(void* obj, void* meta);
void fn_8005B9F8(void* list, void* child);
void fn_8005BC74(s32* out, void* list, void* child, s32 start);
void fn_80112E94(void* parent, void* child);
void fn_80144B58(Vec3f* out, void* node);
void fn_8014F1B4(void* node, Msg* msg);
void fn_1_1E3E94(Group* self);
}

static inline s32 pairIndex(u8 a, u8 b) {
    if (a) return b == 0;
    return b ? 2 : 3;
}

static inline Pair* tablePair(PairOwner* owner, u8 a, u8 b) {
    return owner->table + pairIndex(a, b);
}

static inline Pair* pickPair(PairKey* key, PairOwner* owner) {
    if (key->useTable) return tablePair(owner, key->a, key->b);
    return &owner->single;
}

extern "C" void fn_1_1E39E8(Aspect* self, Rt* child) {
    if (self->holder) {
        s32 index;
        if (self->child) fn_8005BC74(&index, self->holder->list, self->child, 0);
        if (child) fn_8005B9F8(self->holder->list, child);
        if (child) child->rc = child->rc + 1;
        Rt* old = self->child;
        if (old) {
            old->rc = old->rc - 1;
            if ((old->rc & 0x7FFFFF) == 0) fn_800590E4(old);
        }
        self->child = child;
    }
}

extern "C" void fn_1_1E3A9C(PairOwner* self, u8 a, u8 b, u8 single, Pair* value) {
    if (!single) {
        *tablePair(self, a, b) = *value;
    } else {
        self->single = *value;
    }
}

extern "C" void fn_1_1E3B00(PairOwner* self) {
    fn_80058A2C(self);
    self->table = (Pair*)fn_1_136A10(lbl_1_bss_730->pools, 1)->alloc(0x20);
}

extern "C" void fn_1_1E3B5C(PairOwner* self) {
    fn_80058A30(self);
    fn_1_136A10(lbl_1_bss_730->pools, 1)->release(self->table);
    self->table = 0;
}

extern "C" void fn_1_1E3BBC(Changer* self, PairKey* key) {
    void* target = self->target;
    PairOwner* owner = self->owner;
    fn_1_1E423C(target, *pickPair(key, owner));
}

extern "C" void fn_1_1E3C4C(Group* self, void** event) {
    u32 type = (u32)event[2];
    if (type == lbl_8024271C || type == lbl_80242724 || type == lbl_80242864 || type == lbl_80242718) {
        fn_1_1E4080(self);
    } else if (type == lbl_80242728) {
        fn_1_1E412C(self);
    }
    for (s32 i = 0; i < self->items->count; i++) {
        void* node = self->node;
        PairKey* key = (PairKey*)(node && fn_8005A5AC(node, lbl_80242710) ? node : 0);
        Item* item = (Item*)self->items->data[i];
        // Retail reads key even when the cast failed (null).
        void* target = item->target;
        PairOwner* owner = item->owner;
        fn_1_1E423C(target, *pickPair(key, owner));
    }
}

extern "C" void fn_1_1E3DB0(Aspect* self, void* child) {
    if (fn_8005A5AC(child, lbl_1_bss_558F0)) {
        fn_8005B9F8(self->child, child);
    } else {
        fn_8005B9F8(self->holder, child);
    }
}

extern "C" void fn_1_1E3E1C(Group* self) {
    for (s32 i = 0; i < self->children->count; i++) {
        fn_80112E94(self->parent, ((Item*)self->children->data[i])->child);
    }
    fn_1_1E4080(self);
    fn_1_1E3E94(self);
}

extern "C" void fn_1_1E3E94(Group* self) {
    float x = lbl_1_rodata_17360;
    float y = x;
    float z = x;
    for (s32 i = 0; i < self->children->count; i++) {
        Vec3f size;
        fn_80144B58(&size, self->children->data[i]);
        if (x < size.x) x = size.x;
        if (y < size.y) y = size.y;
        if (z < size.z) z = size.z;
    }
    self->max.x = x;
    self->max.y = y;
    self->max.z = z;
    Bounds* bounds = (Bounds*)self->node;
    bounds->max.x = x;
    bounds->max.y = y;
    bounds->max.z = z;
    Msg msg;
    msg.a = 2;
    msg.b = 0;
    msg.type = lbl_80242728;
    fn_8014F1B4(self->node, &msg);
}
