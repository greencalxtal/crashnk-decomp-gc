// main_rel unit .text 0xD81C8-0xDA288 (weapons, items, power-ups): spawners.
// Each one builds a position and a rotation (cos, sin * axis), places it with
// fn_1_DB0F0 / fn_1_DB8D8, creates an object through the pool from
// fn_1_136A10 and registers it with fn_1_2D6E8.
// Retail never writes some stack words that the callees can see (quaternion
// slots 1..3, some w components); they are zero here.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "include/fake_tgmath.h"

typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define PTRAT(p, off) (*(void**)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32AT(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8AT(p, off) (*(u8*)((u8*)(p) + (off)))

struct Vec4 {
    f32 v[4];
};

struct Quat {
    f32 s;
    f32 pad[3];
    f32 v[4];
};

// Random source embedded at +0x98 of the object in lbl_1_bss_730.
struct Rng {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual s32 range(s32 n);    // 0x14
    virtual void v18();
    virtual void v1C();
    virtual f32 frand(f32 max);  // 0x20
};

struct Node {
    Node* next;
    u32 pad4;
    void* obj;
};

struct Item {
    u8 pad0[8];
    u8 id;      // 0x08
    u8 pad9[7];
    f32 pos[3]; // 0x10
    u8 pad1C[0x38 - 0x1C];
    u32 flags;  // 0x38
    u8 pad3C[0x70 - 0x3C];
    s32 owner;  // 0x70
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
            Item* object = (Item*)cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->id) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" {

double sin(double x);

extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_2C318;
extern void* lbl_1_bss_3ECF0;
extern void* lbl_1_bss_4A158;
extern void* lbl_1_bss_4A1D0;
extern f32 lbl_1_rodata_15718;
extern f32 lbl_1_rodata_1571C;
extern f32 lbl_1_rodata_15720;
extern f32 lbl_1_rodata_15724;
extern f32 lbl_1_rodata_15728;
extern f32 lbl_1_rodata_15740;
extern f32 lbl_1_rodata_15744;
extern f32 lbl_1_rodata_15754;

s32 fn_1_275A0(void* mgr);
void* fn_1_136A10(void* heap, s32 flag);
void* fn_1_196CF0(void* scene, void* type, s32 index);
u8 fn_8005A5AC(void* object, void* type);
u8 fn_1_13AF40(void* list, void** outObj, f32* pos);
void fn_1_2D6E8(void* mgr, void* obj);
Iterator fn_1_2D79C(void* list, s32 mask, s32 id);
void fn_1_2F15F8(f32 (*m)[4], const Quat* q);
void fn_1_17E3C(f32* out, Quat* q, f32* v);
void fn_1_5AF9C(Quat* out, Quat* orientation, Quat* rotation);
void fn_1_C5648(void* self, void* other);
void fn_1_DB0F0(void* self, f32* vec, Quat* q, f32 scale);
void fn_1_DB8D8(void* self, f32* out, Quat* rot, f32* vel, f32 s);
void* fn_1_C4260(void* heap, f32* pos, Quat* q, s32 id);
void* fn_1_C50FC(void* heap, f32* pos, Quat* q, s32 id);
void* fn_1_C699C(void* heap, f32* pos, Quat* q);
void* fn_1_C6A08(void* heap, void* ent, Vec4* quad, Quat* rots);
void* fn_1_C77FC(void* heap, void* ent, Vec4* quad, Quat* rots);
void* fn_1_C83C8(void* heap, f32* pos, Quat* q, f32* scale, s32 id);
void* fn_1_C8DA0(void* heap, f32* pos, Quat* q, f32* scale);
void* fn_1_C97E0(void* heap, f32* pos, Quat* q, f32* vec);
void* fn_1_CA3CC(void* heap, f32* pos, Quat* q);

}  // extern "C"

static inline void* pool() { return fn_1_136A10(PTRAT(lbl_1_bss_730, 0x54), 1); }

static inline Rng* rng() { return (Rng*)((u8*)lbl_1_bss_730 + 0x98); }

static inline void add(void* obj) { fn_1_2D6E8(lbl_1_bss_967C, obj); }

static inline void set4(f32* d, const f32* s, f32 w) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = w;
}

static inline void rotation(Quat& q, f32 angle, const f32* axis, f32 w) {
    q.pad[0] = q.pad[1] = q.pad[2] = 0.0f;
    q.s = (f32)cos(angle);
    set4(q.v, axis, w);
    f32 s = (f32)sin(angle);
    q.v[0] *= s;
    q.v[1] *= s;
    q.v[2] *= s;
}

// Rotates v.xyz by the transpose of the matrix built from q.
static inline void rotate(f32* v, const Quat& q) {
    f32 m[4][4];
    fn_1_2F15F8(m, &q);
    f32 x = v[0], y = v[1], z = v[2];
    v[0] = m[2][0] * z + (m[0][0] * x + m[1][0] * y);
    v[1] = m[2][1] * z + (m[0][1] * x + m[1][1] * y);
    v[2] = m[2][2] * z + (m[0][2] * x + m[1][2] * y);
}

// The list handle when fn_1_196CF0 finds it and fn_8005A5AC accepts it.
static inline void* gate(void* scene, void* type) {
    void* h = fn_1_196CF0(scene, type, 0);
    if (h != 0 && fn_8005A5AC(h, type) != 0) {
        return h;
    }
    return 0;
}

// Four corners of the strip from the body's position to pos, widened along axis.
static inline void strip(Vec4* quad, const u8* xf, const f32* pos, const f32* axis) {
    s32 i;
    f32 k = lbl_1_rodata_15744;
    for (i = 0; i < 4; i++) {
        quad[1].v[i] = F32AT(xf, 0x30 + i * 4);
        quad[2].v[i] = pos[i];
    }
    quad[0] = quad[1];
    quad[3] = quad[2];
    for (i = 0; i < 3; i++) {
        f32 ext = k * axis[i];
        quad[0].v[i] -= ext;
        quad[3].v[i] -= ext;
    }
}

static inline void transformRot(Quat& q, const u8* xf) {
    q.pad[0] = q.pad[1] = q.pad[2] = 0.0f;
    q.s = F32AT(xf, 0x40);
    for (s32 i = 0; i < 4; i++) {
        q.v[i] = F32AT(xf, 0x50 + i * 4);
    }
}

extern "C" {

void* fn_1_D81C8(void* self, u8* elem) {
    if (S32AT(lbl_1_bss_27C0, 0x54) != 4) {
        return 0;
    }
    if (S32AT(lbl_1_bss_27C0, 0x58) != 0xE) {
        return 0;
    }
    s32 bit = fn_1_275A0(lbl_1_bss_8904);
    if ((S32AT(elem, 0x0) & (1 << bit)) == 0) {
        return 0;
    }

    f32 pos[4];
    f32 vec[4];
    Quat q;
    set4(pos, (f32*)(elem + 0x4), lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(elem, 0x1C), (f32*)(elem + 0x10), 0.0f);
    fn_1_DB0F0(self, pos, &q, lbl_1_rodata_15720);
    set4(vec, (f32*)(elem + 0x20), lbl_1_rodata_1571C);

    void* obj = fn_1_C97E0(pool(), pos, &q, vec);
    add(obj);
    return obj;
}

void* fn_1_D8734(void* self, u8* elem);

void* fn_1_D8404(void* self, u8* elem) {
    if (S32AT(lbl_1_bss_27C0, 0x54) != 4) {
        return 0;
    }
    if (S32AT(lbl_1_bss_27C0, 0x58) != 0xF) {
        return 0;
    }
    if ((S32AT(lbl_1_bss_27C0, 0x60) & (1 << S32AT(elem, 0x0))) == 0) {
        return 0;
    }

    f32 pos[4];
    Quat q;
    set4(pos, (f32*)(elem + 0x4), lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(elem, 0x1C), (f32*)(elem + 0x10), 0.0f);
    fn_1_DB0F0(self, pos, &q, lbl_1_rodata_15724);

    s32 id = S32AT(elem, 0x0);
    void* obj = fn_1_C50FC(pool(), pos, &q, id);
    add(obj);
    if (U8AT(lbl_1_bss_27C0, 0x84) != 0 && S32AT(elem, 0x0) != 5) {
        return obj;
    }
    return fn_1_D8734(self, elem);
}

void fn_1_D8614(void* unused, const f32* a, const Quat* b, s32 id) {
    f32 pos[4];
    Quat q;
    s32 i;

    q.pad[0] = q.pad[1] = q.pad[2] = 0.0f;
    set4(pos, a, a[3]);
    q.s = b->s;
    for (i = 0; i < 4; i++) {
        q.v[i] = b->v[i];
    }
    fn_1_DB0F0(unused, pos, &q, lbl_1_rodata_15724);

    void* first = fn_1_C50FC(pool(), pos, &q, id);
    add(first);
    void* second = fn_1_C4260(pool(), pos, &q, id);
    add(second);
    fn_1_C5648(first, second);
}

void* fn_1_D8734(void* self, u8* elem) {
    f32 pos[4];
    Quat q;
    set4(pos, (f32*)(elem + 0x4), lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(elem, 0x1C), (f32*)(elem + 0x10), 0.0f);
    fn_1_DB0F0(self, pos, &q, lbl_1_rodata_15724);

    s32 id = S32AT(elem, 0x0);
    void* obj = fn_1_C4260(pool(), pos, &q, id);
    add(obj);

    // Pair the new object with the item of kind 0x2F that has the same owner
    // and sits at the same place.
    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 0x20, 0xFF);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        Item* o = (Item*)it.cur.node->obj;
        if (o->id == 0x2F && o->owner == S32AT(elem, 0x0)) {
            f32 dx = pos[0] - o->pos[0];
            f32 dy = pos[1] - o->pos[1];
            f32 dz = pos[2] - o->pos[2];
            f32 d = dz * dz + (dx * dx + dy * dy);
            if (d > lbl_1_rodata_15728) {
                d = sqrtf(d);
            }
            if (d < lbl_1_rodata_15718) {
                fn_1_C5648(o, obj);
                break;
            }
        }
        it.next(mask, type);
    }
    return obj;
}

void* fn_1_D8A7C(void* self) {
    if (S32AT(lbl_1_bss_27C0, 0x54) != 4) {
        return 0;
    }
    if (S32AT(lbl_1_bss_27C0, 0x58) != 0x10) {
        return 0;
    }
    void* scene = PTRAT(lbl_1_bss_2C318, 0x4);
    if (scene == 0) {
        return 0;
    }
    u8* h = (u8*)gate(scene, lbl_1_bss_4A158);
    if (h == 0) {
        return 0;
    }

    f32 pos[4];
    Quat q;
    set4(pos, (f32*)(h + 0x8), lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(h, 0x20), (f32*)(h + 0x14), 0.0f);
    fn_1_DB0F0(self, pos, &q, F32AT(lbl_1_bss_3ECF0, 0x34));

    void* obj = fn_1_CA3CC(pool(), pos, &q);
    add(obj);
    return obj;
}

void* fn_1_D8CA0(void* self, u8* elem) {
    if ((S32AT(lbl_1_bss_27C0, 0x60) & (1 << S32AT(elem, 0x1C))) == 0) {
        return 0;
    }

    f32 pos[4];
    f32 scale[4];
    Quat q;
    set4(pos, (f32*)elem, lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(elem, 0x18), (f32*)(elem + 0xC), 0.0f);
    fn_1_DB0F0(self, pos, &q, F32AT(lbl_1_bss_3ECF0, 0x84));
    scale[0] = scale[1] = scale[2] = F32AT(lbl_1_bss_3ECF0, 0x80);
    scale[3] = 0.0f;

    s32 id = S32AT(elem, 0x1C);
    void* obj = fn_1_C83C8(pool(), pos, &q, scale, id);
    add(obj);
    return obj;
}

void* fn_1_D8E74(void* self, u8* elem) {
    f32 pos[4];
    f32 scale[4];
    Quat q;
    set4(pos, (f32*)elem, lbl_1_rodata_1571C);
    rotation(q, lbl_1_rodata_15718 * F32AT(elem, 0x18), (f32*)(elem + 0xC), 0.0f);
    fn_1_DB0F0(self, pos, &q, F32AT(lbl_1_bss_3ECF0, 0x8C));
    scale[0] = scale[1] = scale[2] = F32AT(lbl_1_bss_3ECF0, 0x88);
    scale[3] = 0.0f;

    void* obj = fn_1_C8DA0(pool(), pos, &q, scale);
    add(obj);
    return obj;
}

// Creates one object at a free point of the list, starting at a random one.
void* fn_1_D9010(void* self) {
    void* scene = PTRAT(lbl_1_bss_2C318, 0x4);
    void* h = 0;
    if (scene != 0) {
        h = gate(scene, lbl_1_bss_4A1D0);
    }
    if (scene == 0 || h == 0) {
        return 0;
    }

    s32 index = rng()->range(S32AT(PTRAT(h, 8), 0x8));
    for (s32 i = 0; i < S32AT(PTRAT(h, 8), 0x8); i++) {
        index++;
        if (index >= S32AT(PTRAT(h, 8), 0x8)) {
            index = 0;
        }
        u8* e = (u8*)PTRAT(PTRAT(h, 8), 0x10) + index * 0x20;
        f32 p[4];
        void* hit = 0;
        set4(p, (f32*)e, lbl_1_rodata_1571C);
        if (fn_1_13AF40(PTRAT(self, 0x10), &hit, p) == 0) {
            Quat q;
            rotation(q, lbl_1_rodata_15718 * F32AT(e, 0x18), (f32*)(e + 0xC), 0.0f);
            void* obj = fn_1_C699C(pool(), p, &q);
            add(obj);
            return obj;
        }
    }
    return 0;
}

// Creates an object at every free point of the list, in the three modes that use it.
void fn_1_D9270(void* self) {
    void* scene = PTRAT(lbl_1_bss_2C318, 0x4);
    void* h = 0;
    if (scene != 0) {
        h = gate(scene, lbl_1_bss_4A1D0);
    }
    if (scene == 0 || h == 0) {
        return;
    }

    for (s32 i = 0; i < S32AT(PTRAT(h, 8), 0x8); i++) {
        u8* e = (u8*)PTRAT(PTRAT(h, 8), 0x10) + i * 0x20;
        f32 p[4];
        void* hit = 0;
        set4(p, (f32*)e, 0.0f);
        if (fn_1_13AF40(PTRAT(self, 0x10), &hit, p) != 0) {
            continue;
        }
        s32 type = S32AT(lbl_1_bss_27C0, 0x54);
        s32 mode = S32AT(lbl_1_bss_27C0, 0x58);
        if ((type == 0 && mode == 5) || (type == 3 && mode == 0xB) ||
            (type == 4 && mode == 0x11)) {
            f32 pos[4];
            Quat q;
            set4(pos, (f32*)e, 0.0f);
            rotation(q, lbl_1_rodata_15718 * F32AT(e, 0x18), (f32*)(e + 0xC), 0.0f);
            add(fn_1_C699C(pool(), pos, &q));
            S32AT(self, 0x18) += 1;
        }
    }
}

// Fires n projectiles in a fan around the kart's up axis.
void fn_1_D94E0(void* self, void* ent, s32 n) {
    void* kart = PTRAT(ent, 0x78);
    u8* body = (u8*)PTRAT(PTRAT(kart, 0x2C), 0x0);
    f32* axis = (f32*)(body + 0x20);
    f32 dir[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        dir[i] = F32AT(body, 0x10 + i * 4);
    }
    if (U8AT(kart, 0x429) == 0) {
        for (i = 0; i < 3; i++) {
            dir[i] *= lbl_1_rodata_15740;
        }
    }

    u8* cfg = (u8*)lbl_1_bss_3ECF0;
    f32 step = F32AT(cfg, 0x24);
    if (n > 1) {
        f32 angle = step * (f32)(n / 2) + F32AT(cfg, 0x20);
        if ((n & 1) == 0) {
            angle -= lbl_1_rodata_15718 * step;
        }
        Quat q;
        rotation(q, lbl_1_rodata_15718 * -angle, axis, axis[3]);
        rotate(dir, q);
    }

    f32 turn = lbl_1_rodata_15718 * step;
    while (n-- != 0) {
        u8* xf = (u8*)PTRAT(body, 0x94);
        f32 pos[4];
        f32 vel[4];
        Quat rots[2];
        Vec4 quad[4];
        f32 fwd[4];
        f32 up[4];

        for (i = 0; i < 4; i++) {
            pos[i] = F32AT(xf, 0x30 + i * 4);
            vel[i] = dir[i];
        }
        transformRot(rots[1], xf);

        u8* c = (u8*)lbl_1_bss_3ECF0;
        f32 speed = F32AT(c, 0x28) + rng()->frand(F32AT(c, 0x2C));
        for (i = 0; i < 3; i++) {
            vel[i] *= speed;
        }
        fn_1_DB8D8(self, pos, &rots[1], vel,
                   lbl_1_rodata_15718 * F32AT(lbl_1_bss_3ECF0, 0x4));

        up[0] = lbl_1_rodata_15728;
        up[1] = lbl_1_rodata_15728;
        up[2] = lbl_1_rodata_1571C;
        up[3] = 0.0f;
        fn_1_17E3C(fwd, &rots[1], up);
        f32 lead = F32AT(lbl_1_bss_3ECF0, 0x8) - F32AT(lbl_1_bss_3ECF0, 0x4);
        for (i = 0; i < 3; i++) {
            pos[i] += fwd[i] * lead;
        }

        xf = (u8*)PTRAT(body, 0x94);
        strip(quad, xf, pos, axis);
        transformRot(rots[0], xf);
        add(fn_1_C6A08(pool(), ent, quad, rots));

        if (n != 0) {
            Quat q;
            rotation(q, turn, axis, axis[3]);
            rotate(dir, q);
        }
    }
}

// Fires n projectiles with random spread, pushed along the ground plane.
void fn_1_D9B5C(void* self, void* ent, s32 n) {
    void* kart = PTRAT(ent, 0x78);
    u8* body = (u8*)PTRAT(PTRAT(kart, 0x2C), 0x0);
    f32* axis = (f32*)(body + 0x20);
    f32* motion = (f32*)(body + 0x40);
    f32 dir[4];
    f32 push[3];
    s32 i;

    for (i = 0; i < 4; i++) {
        dir[i] = F32AT(body, 0x10 + i * 4);
    }
    if (U8AT(kart, 0x429) == 0) {
        for (i = 0; i < 3; i++) {
            dir[i] *= lbl_1_rodata_15740;
        }
    }

    u8* cfg = (u8*)lbl_1_bss_3ECF0;
    f32 step = F32AT(cfg, 0x64);
    f32 angle = F32AT(cfg, 0x60);
    if (n > 1) {
        angle -= step * (f32)(n / 2);
        if ((n & 1) == 0) {
            angle += lbl_1_rodata_15718 * step;
        }
    }

    // motion with its component along axis removed, scaled.
    f32 along = -(axis[2] * motion[2] + (axis[0] * motion[0] + axis[1] * motion[1]));
    for (i = 0; i < 3; i++) {
        push[i] = (axis[i] * along + motion[i]) * F32AT(cfg, 0x74);
    }

    while (n-- != 0) {
        f32 base = angle;
        angle += step;
        base += rng()->frand(F32AT(lbl_1_bss_3ECF0, 0x68));

        Quat q;
        rotation(q, lbl_1_rodata_15718 * -base, axis, axis[3]);
        f32 vel[4];
        for (i = 0; i < 4; i++) {
            vel[i] = dir[i];
        }
        rotate(vel, q);

        u8* c = (u8*)lbl_1_bss_3ECF0;
        f32 speed = F32AT(c, 0x6C) + rng()->frand(F32AT(c, 0x70));
        for (i = 0; i < 3; i++) {
            vel[i] = vel[i] * speed + push[i];
        }

        u8* xf = (u8*)PTRAT(body, 0x94);
        f32 pos[4];
        Quat rots[2];
        Vec4 quad[4];
        for (i = 0; i < 4; i++) {
            pos[i] = F32AT(xf, 0x30 + i * 4);
        }
        transformRot(rots[1], xf);
        fn_1_DB8D8(self, pos, &rots[1], vel,
                   lbl_1_rodata_15718 * F32AT(lbl_1_bss_3ECF0, 0x4C));

        xf = (u8*)PTRAT(body, 0x94);
        strip(quad, xf, pos, axis);
        transformRot(rots[0], xf);

        f32 up[4];
        f32 fwd[4];
        up[0] = lbl_1_rodata_15728;
        up[1] = lbl_1_rodata_15728;
        up[2] = lbl_1_rodata_1571C;
        up[3] = 0.0f;
        fn_1_17E3C(fwd, &rots[1], up);

        f32 wobble = lbl_1_rodata_15718 * rng()->frand(lbl_1_rodata_15754);
        Quat spin;
        Quat spun;
        rotation(spin, wobble, fwd, fwd[3]);
        fn_1_5AF9C(&spun, &rots[1], &spin);

        add(fn_1_C77FC(pool(), ent, quad, rots));
    }
}

}  // extern "C"
