// REL unit .text 0x50884..0x51534 (front end): per-kart HUD widget conditions
// and update callbacks. `self` carries the kart (+4) and its descriptor (+8);
// `entry` is the widget record. Offsets, calls and arguments from the retail
// disassembly; the lazy-initialised tunables keep their retail bss labels.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

struct Self {
    u8 pad0[4];
    void* kart;    // 0x04
    void* desc;    // 0x08
    u8 padC[0x90];
    s32 ms;        // 0x9C
};

union Value {
    s32 i;
    f32 f;
};

struct Entry {
    u8 pad0[4];
    void* kart;    // 0x04
    void* widget;  // 0x08
    u32 state;     // 0x0C
    f32 pos[3];    // 0x10
    u8 pad1C[0xC];
    Value value;   // 0x28
};

struct Item {
    u8 pad0[0xC];
    u8 type;       // 0x0C
    u8 padD[3];
    u32 flags;     // 0x10
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Item* obj;     // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_1B804(List* list);   // end of list

// Same iterator source as rel_5feec.cpp.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_1B804(list))) {
            Item* object = (Item*)cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
Iterator fn_1_4E498(s32 pool, s32 mask, s32 type);
void* fn_1_4EDD8(s32 list, s32 idx);
u8 fn_1_59B60(u8 id);
u8 fn_1_59B8C(u8 id);
void* fn_1_59F14(void* kart);
void fn_1_60F48(void* kart, void* widget, s32 a);
void fn_1_61130(void* kart, void* widget, s32 a);
u8 fn_1_6127C(void* kart);
void fn_1_6BF4C(void* widget, s32 on);
void fn_1_6C160(void* widget, s32 a, s32 b);
void* fn_1_6C4B4(void* widget);
f32* fn_1_E82DC(s32 mgr, s32 kind, s32 id);
void fn_1_184708(s32 handle, void* obj);
void fn_800A70F4(void* m, const f32* scale);
}

extern s32 lbl_1_bss_12C5C;
extern f32 lbl_1_bss_13314;
extern s8 lbl_1_bss_13318;
extern f32 lbl_1_bss_1331C;
extern s8 lbl_1_bss_13320;
extern f32 lbl_1_bss_13324;
extern s8 lbl_1_bss_13328;
extern s32 lbl_1_bss_1332C;
extern s8 lbl_1_bss_13330;
extern s32 lbl_1_bss_13334;
extern s8 lbl_1_bss_13338;
extern f32 lbl_1_bss_1333C;
extern s8 lbl_1_bss_13340;
extern f32 lbl_1_bss_13344;
extern s8 lbl_1_bss_13348;
extern f32 lbl_1_bss_1334C;
extern s8 lbl_1_bss_13350;
extern s32 lbl_1_bss_3AEC0;

template <typename T> static inline void InitOnce(s8& guard, T& var, T value) {
    if (!guard) {
        guard = 1;
        var = value;
    }
}

static inline void* Stats(Self* self) { return A<void*>(self->kart, 8); }
static inline u32 Flags(Self* self) { return A<u32>(self->desc, 4); }
static inline u8 IsFast(void* stats) { return A<f32>(stats, 0x3C) > 2.0f; }

static inline s32 SlotA(s32 kind) {
    switch (kind) {
    case 17: return 0;
    case 19: return 1;
    case 20: return 2;
    default: return -1;
    }
}

static inline s32 SlotB(s32 kind) {
    switch (kind) {
    case 15: return 0;
    case 16: return 1;
    case 18:
    case 21: return 2;
    default: return -1;
    }
}

extern "C" s32 fn_1_50884(Self* self) {
    return SlotA(A<s32>(Stats(self), 0x2C));
}

extern "C" u8 fn_1_508D4(Self* self) {
    void* stats = Stats(self);
    s32 kind = A<s32>(stats, 0x2C);
    u8 fast = IsFast(stats);
    u8 show = !(Flags(self) & 4);
    if (show) show = fast;
    if (show) show = SlotA(kind) != -1;
    return show;
}

extern "C" s32 fn_1_50974(Self* self) {
    return SlotB(A<s32>(Stats(self), 0x2C));
}

extern "C" u8 fn_1_509D0(Self* self) {
    fn_1_4EDD8(lbl_1_bss_12C5C, A<s32>(self->kart, 0x8B0));
    void* stats = Stats(self);
    s32 kind = A<s32>(stats, 0x2C);
    u8 fast = IsFast(stats);
    u8 show = !(Flags(self) & 4);
    if (show) show = fast;
    if (show) show = SlotB(kind) != -1;
    return show;
}

extern "C" s32 fn_1_50AB8(Self* self, Entry* entry) {
    void* obj = fn_1_4EDD8(lbl_1_bss_12C5C, A<s32>(self->kart, 0x8B0));
    f32* src = (f32*)B(A<void*>(obj, 4), 0x440);
    f32 x = src[0], y = src[1], z = src[2];
    InitOnce(lbl_1_bss_13350, lbl_1_bss_1334C, 0.5f);
    f32 scale = lbl_1_bss_1334C;
    entry->pos[0] = x * scale;
    entry->pos[1] = y * scale;
    entry->pos[2] = z * scale;
    return 1;
}

extern "C" u8 fn_1_50BA0(Self* self) {
    void* kart = self->kart;
    u8 value;
    if (A<u8>(kart, 0x84) != 0) {
        value = A<u8>(A<void*>(kart, 0x8D0), 0x451);
    } else {
        value = A<u8>(A<void*>(kart, 8), 0x29);
    }
    return value;
}

extern "C" u8 fn_1_50BCC(Self* self) {
    return A<u8>(Stats(self), 0xB1);
}

extern "C" s32 fn_1_50BDC(Self* self) {
    return (Flags(self) >> 16) & 1;
}

extern "C" s32 fn_1_50BEC(Self*, Entry* entry) {
    A<u8>(*(void**)entry->widget, 0xF8) = 1;
    void* widget = *(void**)entry->widget;
    A<f32>(widget, 0xEC) = 1.0f;
    A<f32>(widget, 0xF0) = 1.0f;
    A<f32>(widget, 0xF4) = 1.0f;
    fn_1_184708(A<s32>(widget, 0x1C), widget);
    return 1;
}

extern "C" s32 fn_1_50C40(Self* self) {
    return (Flags(self) >> 14) & 1;
}

extern "C" u8 fn_1_50C50(Self* self) {
    u8 found = 0;
    if (Flags(self) & 0x1000) {
        Iterator it;
        it = fn_1_4E498(lbl_1_bss_12C5C, 0x10, 0xFF);
        u8 type = it.type;
        u32 mask = it.mask;
        while (!Test(it.cur == fn_1_1B804(it.list))) {
            Item* item = it.cur.node->obj;
            if (item->type == 0x1E && A<void*>(item, 0x18) == self->kart) {
                found = 1;
                break;
            }
            it.next(mask, type);
        }
    }
    return found;
}

extern "C" s32 fn_1_50D8C(Self* self) {
    return (Flags(self) >> 15) & 1;
}

extern "C" s32 fn_1_50D9C(Self* self) {
    if (fn_1_59B60(A<u8>(self->kart, 0xC))) {
        return 1;
    }
    return fn_1_59B8C(A<u8>(self->kart, 0xC)) ? 2 : 0;
}

// Slides the widget out along the kart's direction vector, then back.
extern "C" s32 fn_1_50E00(Self* self, Entry* entry) {
    InitOnce(lbl_1_bss_13320, lbl_1_bss_1331C, 8.5f);
    InitOnce(lbl_1_bss_13328, lbl_1_bss_13324, 10.0f);
    if ((Flags(self) & 0x80) && entry->value.i != -1) {
        if (entry->state & 1) {
            f32 dist;
            entry->state &= ~1;
            fn_1_61130(self->kart, entry->widget, 0);
            fn_1_6BF4C(entry->widget, 1);
            A<u8>(*(void**)entry->widget, 0x60) = 0;
            entry->state |= 2;
            void* stats = Stats(self);
            if (A<u8>(stats, 0x34) && A<u8>(stats, 0x35)) {
                InitOnce(lbl_1_bss_13330, lbl_1_bss_1332C, (s32)2000);
                dist = lbl_1_bss_1331C;
                entry->value.i = lbl_1_bss_1332C;
            } else {
                InitOnce(lbl_1_bss_13338, lbl_1_bss_13334, (s32)2000);
                dist = lbl_1_bss_13324;
                entry->value.i = lbl_1_bss_13334;
            }
            f32* dir = (f32*)B(fn_1_59F14(self->kart), 0x20);
            f32* from = (f32*)B(self->kart, 0x58);
            f32 x = dir[0], y = dir[1], z = dir[2];
            entry->pos[0] = from[0];
            entry->pos[1] = from[1];
            entry->pos[2] = from[2];
            entry->pos[0] += x * dist;
            entry->pos[1] += y * dist;
            entry->pos[2] += z * dist;
        }
        f32 speed;
        void* stats = Stats(self);
        if (A<u8>(stats, 0x34) && A<u8>(stats, 0x35)) {
            InitOnce(lbl_1_bss_13340, lbl_1_bss_1333C, 4.75f);
            speed = lbl_1_bss_1333C;
        } else {
            InitOnce(lbl_1_bss_13348, lbl_1_bss_13344, 10.0f);
            speed = lbl_1_bss_13344;
        }
        if (A<u8>(Stats(self), 0x36)) {
            entry->value.i = -1;
            entry->pos[0] = 0.0f;
            entry->pos[1] = 0.0f;
            entry->pos[2] = 0.0f;
        } else {
            f32* dir = (f32*)B(fn_1_59F14(self->kart), 0x20);
            f32 x = dir[0], y = dir[1], z = dir[2];
            f32 step = 0.001f * (speed * (f32)self->ms);
            entry->pos[0] -= x * step;
            entry->pos[1] -= y * step;
            entry->pos[2] -= z * step;
            entry->value.i -= self->ms;
            if (entry->value.i <= 0) {
                entry->value.i = -1;
            }
        }
    } else {
        entry->pos[0] = 0.0f;
        entry->pos[1] = 0.0f;
        entry->pos[2] = 0.0f;
        if (!(entry->state & 1)) {
            entry->state &= ~2;
            entry->state |= 1;
            fn_1_60F48(self->kart, entry->widget, 0);
            fn_1_6BF4C(entry->widget, 0);
            A<u8>(*(void**)entry->widget, 0x60) = 0;
            entry->pos[0] = 0.0f;
            entry->pos[1] = 0.0f;
            entry->pos[2] = 0.0f;
        }
    }
    fn_1_6C160(entry->widget, 0, 0);
    return 1;
}

extern "C" s32 fn_1_51258(Self* self, Entry* entry) {
    u32 flags = Flags(self);
    if (flags & 4) return 1;
    if (flags & 0x80) return 1;
    entry->value.i = 0;
    return (Flags(self) >> 20) & 1;
}

extern "C" s32 fn_1_51298(Self*, Entry* entry) {
    InitOnce(lbl_1_bss_13318, lbl_1_bss_13314, 0.4f);
    f32 scale[3];
    scale[0] = scale[1] = scale[2] = lbl_1_bss_13314;
    fn_800A70F4(fn_1_6C4B4(entry->widget), scale);
    return 1;
}

extern "C" u8 fn_1_51308(Self* self) {
    return A<u8>(Stats(self), 0x9C);
}

extern "C" s32 fn_1_51318(Self* self, Entry* entry) {
    Value v;
    v.f = A<f32>(Stats(self), 0xA4) - 2.5f;
    v.f = v.f > 2.0f ? v.f : 2.0f;
    entry->value = v;
    return 1;
}

extern "C" s32 fn_1_5136C(Self* self, Entry* entry) {
    f32 ratio = A<f32>(Stats(self), 0xA4) / entry->value.f;
    if (1.0f < ratio) ratio = 1.0f;
    Value v;
    v.f = 1.0f - ratio;
    A<Value>(entry->widget, 0x18) = v;
    return 1;
}

extern "C" u8 fn_1_513B8(Self* self) {
    return A<u8>(Stats(self), 0xA8);
}

extern "C" s32 fn_1_513C8(Self* self) {
    return (Flags(self) >> 9) & 1;
}

extern "C" s32 fn_1_513D8(Self* self) {
    return fn_1_6127C(self->kart) ? -1 : 1;
}

extern "C" u8 fn_1_5140C(Self* self) {
    u8 result = 0;
    u8 active = 0;
    if ((A<u32>(self->kart, 0x10) & 2) && !fn_1_6127C(self->kart)) active = 1;
    if (active) {
        u8 full = 0;
        if (A<f32>(Stats(self), 0xBC) == 1.0f || (Flags(self) & 0x200)) full = 1;
        if (full) result = 1;
    }
    return result;
}

extern "C" s32 fn_1_514B0(Self*, Entry* entry) {
    A<u8>(*(void**)entry->widget, 0xF8) = 1;
    f32* v = fn_1_E82DC(lbl_1_bss_3AEC0, A<s32>(A<void*>(entry->kart, 8), 0x24), -1);
    void* widget = *(void**)entry->widget;
    f32 x = v[0], y = v[1], z = v[2];
    A<f32>(widget, 0xEC) = x;
    A<f32>(widget, 0xF0) = y;
    A<f32>(widget, 0xF4) = z;
    fn_1_184708(A<s32>(widget, 0x1C), widget);
    return 0;
}
