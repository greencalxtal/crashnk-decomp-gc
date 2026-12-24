// REL unit .text 0xAEE48..0xAF8B0: target picking for a weapon user and the
// constructor of a thrown projectile led by the user's velocity.

#include "fake_tgmath.h"
#include "rel/twins.h"

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

// field-by-field float load, as retail does (no integer copy)
static inline void Load(Vec4& v, const char* p) {
    v.x = AT(f32, p, 0);
    v.y = AT(f32, p, 4);
    v.z = AT(f32, p, 8);
    v.w = AT(f32, p, 12);
}

// scratch for fn_1_AF8B0: the word at +0 and the four at +0x10
struct Frame {
    f32 f[8];
};

struct Node {
    Node* next;             // 0x00
    s32 unk4;
    char* object;           // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);

static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;
    u8 type;

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            char* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & AT(u32, object, 0x38)) ||
                filterType == AT(u8, object, 8)) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {
extern char* lbl_1_bss_3ECE4;
extern char* lbl_1_bss_60E68;
extern char* lbl_1_bss_730;
extern void* lbl_1_bss_967C;
extern char lbl_1_bss_2C6FC;
extern f32 lbl_1_bss_2C6F8;

Iterator fn_1_2D79C(void* manager, s32 a, s32 b);
s32 fn_1_57474(void* o);
u8 fn_1_C15BC(void* self, s32 bit);
u8 fn_1_232BAC(void* world, void* start, void* end, s32 a, s32 b);
void fn_1_B58F0(Vec4* out, void* self);
void fn_1_AF8B0(f32* out, f32* in);
void* fn_1_136A10(void* a, s32 b);
void* fn_1_D3990(void* self, void* pool, void* pos, void* frame, void* owner);
u8 fn_1_5744C(void* self);
void fn_1_2D6E8(void* a, void* b);

char* fn_1_AEE48(char* self, s32 mode);
void* fn_1_AF5A4(char* self);
}

// 0xAEE48: the other racer the weapon of self should go for, or 0
char* fn_1_AEE48(char* self, s32 mode) {
    f32 bestBehind = 100000.0f;
    f32 bestAhead = 100000.0f;
    f32 minDot = 0.0f;
    f32 bias = 2.0f;
    switch (mode) {
    case 3: {
        char* cfg = lbl_1_bss_3ECE4;
        bestBehind = AT(f32, cfg, 0x44);
        bestAhead = AT(f32, cfg, 0x48);
        minDot = AT(f32, cfg, 0x40);
        bias = AT(f32, cfg, 4);
        break;
    }
    case 4: {
        char* cfg = lbl_1_bss_3ECE4;
        minDot = 0.1f;
        if (!(AT(f32, cfg, 0xB0) < minDot))
            minDot = AT(f32, cfg, 0xB0);
        bestBehind = AT(f32, cfg, 0xB4);
        bias = 1000.0f;
        bestAhead = 0.0f;
        break;
    }
    }

    void* mgr = lbl_1_bss_967C;
    char* first = 0;    // r28
    char* second = 0;   // r27
    char* leader = 0;   // r26
    char* spare = 0;    // r25

    char* phys = AT(char*, AT(char*, AT(char*, AT(char*, self, 4), 0x78), 0x2C), 0);
    f32 fx = AT(f32, phys, 0x10);
    f32 fy = AT(f32, phys, 0x14);
    f32 fz = AT(f32, phys, 0x18);

    s32 rank = fn_1_57474(AT(char*, self, 4));

    Iterator it;
    it = fn_1_2D79C(mgr, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    for (; !Test(it.cur == fn_1_2B4A0(it.list)); it.next(mask, type)) {
        char* o = it.cur.node->object;
        char* ent = AT(char*, self, 4);
        if (o == ent || AT(char*, o, 0x158) == ent || AT(u8, o, 0x150) != 0 ||
            AT(u8, AT(char*, o, 0x7C), 0x15) != 0)
            continue;
        if (ent != 0 && AT(s32, o, 0xDC) != 0 && AT(s32, o, 0xDC) == AT(s32, ent, 0xDC))
            continue;
        if (fn_1_C15BC(AT(void*, o, 0x88), 4))
            continue;
        if (mode == 5 || mode == 10) {
            if (fn_1_57474(o) < rank) {
                leader = o;
                rank = fn_1_57474(o);
            }
            continue;
        }
        if (!(AT(u32, AT(char*, self, 4), 0x38) & 2) && fn_1_C15BC(AT(void*, o, 0x88), 0x13))
            continue;

        ent = AT(char*, self, 4);
        f32 dx = AT(f32, o, 0x10) - AT(f32, ent, 0x10);
        f32 dy = AT(f32, o, 0x14) - AT(f32, ent, 0x14);
        f32 dz = AT(f32, o, 0x18) - AT(f32, ent, 0x18);
        f32 dist = sqrtf(dz * dz + (dx * dx + dy * dy));
        if (dist != 0.0f) {
            f32 inv = 1.0f / dist;
            dx *= inv;
            dy *= inv;
            dz *= inv;
        } else {
            dist = 0.0f;
        }

        char* world = AT(char*, lbl_1_bss_60E68, 0x74);
        Vec4 from; Load(from, AT(char*, AT(char*, AT(char*, o, 0x78), 0x2C), 0) + 0x20);
        from.x += AT(f32, o, 0x10);
        from.y += AT(f32, o, 0x14);
        from.z += AT(f32, o, 0x18);
        ent = AT(char*, self, 4);
        Vec4 to; Load(to, AT(char*, AT(char*, AT(char*, ent, 0x78), 0x2C), 0) + 0x20);
        to.x += AT(f32, ent, 0x10);
        to.y += AT(f32, ent, 0x14);
        to.z += AT(f32, ent, 0x18);
        if (fn_1_232BAC(world, &from, &to, 0, 0))
            continue;

        if (mode == 4 && AT(f32, AT(char*, self, 4), 0x68) != 0.0f) {
            if (fz * dz + (fx * dx + fy * dy) < minDot) {
                if (dist < bestBehind) {
                    bestBehind = dist;
                    first = o;
                }
            } else if (dist < bestAhead) {
                bestAhead = dist;
                second = o;
            }
        } else if (fz * dz + (fx * dx + fy * dy) < minDot) {
            if (dist < bestAhead) {
                bestAhead = dist;
                second = o;
            }
        } else if (dist < bestBehind) {
            if (AT(u8, o, 0xBC) == 0 && AT(u8, o, 0xC8) == 0 && dist < 80.0f)
                spare = o;
            bestBehind = dist;
            first = o;
        }
    }

    char* result = 0;
    if (mode == 5 && leader != 0 && AT(s32, AT(char*, leader, 0x78), 0x3E0) == 0xB)
        return 0;
    if (mode == 5 || mode == 10)
        return leader;
    if (first != 0 && second != 0) {
        result = bestBehind > bestAhead * bias ? second : first;
    } else if (first != 0) {
        result = first;
    } else if (second != 0) {
        result = second;
    }
    if (result != 0 && (AT(u8, result, 0xBC) != 0 || AT(u8, result, 0xC8) != 0) && spare != 0)
        result = spare;
    return result;
}

// 0xAF5A4
void* fn_1_AF5A4(char* self) {
    Vec4 tmp;
    fn_1_B58F0(&tmp, self);
    Vec4 pos = tmp;
    pos.w = 1.0f;

    f32 t = 1.0f;
    f32 rate = AT(f32, AT(char*, AT(char*, self, 4), 0x78), 0x42C) / 20.0f;
    if (rate < t)
        t = rate;
    if (t > 0.3f) {
        if (!lbl_1_bss_2C6FC) {
            lbl_1_bss_2C6FC = 1;
            lbl_1_bss_2C6F8 = 2.0f;
        }
        Vec4 vel; Load(vel, AT(char*, AT(char*, AT(char*, AT(char*, self, 4), 0x78), 0x2C), 0) + 0x40);
        f32 len = sqrtf(vel.z * vel.z + (vel.x * vel.x + vel.y * vel.y));
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            vel.x *= inv;
            vel.y *= inv;
            vel.z *= inv;
        }
        f32 k = t * lbl_1_bss_2C6F8;
        pos.x += vel.x * k;
        pos.y += vel.y * k;
        pos.z += vel.z * k;
    }

    char* ent = AT(char*, self, 4);
    char* mtx = AT(char*, AT(char*, AT(char*, AT(char*, ent, 0x78), 0x2C), 0), 0x94);
    Frame in;
    Frame out;
    in.f[0] = AT(f32, mtx, 0x40);
    in.f[4] = AT(f32, mtx, 0x50);
    in.f[5] = AT(f32, mtx, 0x54);
    in.f[6] = AT(f32, mtx, 0x58);
    in.f[7] = AT(f32, mtx, 0x5C);
    fn_1_AF8B0(out.f, in.f);

    TwinAllocator* pool = (TwinAllocator*)fn_1_136A10(AT(void*, lbl_1_bss_730, 0x54), 1);
    void* obj = pool->alloc(0x100);
    if (obj != 0)
        obj = fn_1_D3990(obj, pool, &pos, &out, ent);
    AT(u8, obj, 0xD0) = fn_1_5744C(AT(void*, self, 4));
    fn_1_2D6E8(lbl_1_bss_967C, obj);
    return obj;
}
