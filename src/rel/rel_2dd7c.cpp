// REL unit .text 0x2DD7C..0x2EBD8 (4 functions; carved from auto/tu_02dd7c).
//
// Object manager helpers: fn_1_2DD7C collects the objects of the manager's
// list within a radius of a point, fn_1_2DF48 is the per-frame update (runs
// the object list, then collides every pair of "kart" objects and pushes them
// apart), fn_1_2E9D8 applies an impulse to an object and re-derives its
// direction, fn_1_2EB74 looks a handle up in the 8-slot table at the start of
// the manager.
//
// Names are local placeholders: only offsets, vtable slots and call targets
// are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;

struct List;
struct Obj;

struct Node {
    Node* next;     // 0x00
    s32 unk4;
    Obj* object;    // 0x08
};

struct NodeRef {
    Node* node;
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);   // end of list
extern "C" void fn_1_2B4AC(List* list, void* iterator);   // erase

static inline u8 Test(u8 value) { return value; }

struct Vec4 {
    float x, y, z, w;
};

// vtable lives at +4 of every object (slot offsets are into the table)
struct VTable {
    void* pad[8];
    u8 (*isDone)(Obj*);                          // 0x20
    void (*destroy)(Obj*);                       // 0x24
    void* pad28;
    void (*hit)(Obj*, Obj*, s32, u8);            // 0x2C
};

struct Phys {
    u8 pad0[0x30];
    Vec4 pos;       // 0x30
    u8 pad40[0x20];
    Vec4 vel;       // 0x60
    u8 pad70[0x34];
    float scale;    // 0xA4
    u8 padA8[8];
    float push;     // 0x1B0 (see below)
};

struct Body {
    u8 pad0[0x4];
    VTable* vt;     // 0x04
    u8 type;        // 0x08
    u8 pad9[7];
    Vec4 a;         // 0x10
    Vec4 b;         // 0x20
};

struct Handle;

struct Info {
    u8 pad0[4];
    VTable* vt;             // 0x04
    u8 pad8[0x30];
    u32 flags;              // 0x38
    u8 pad3C[0x4C];
    Handle* handle;         // 0x88
    u8 pad8C[0x4C];
    u32 unkDC;              // 0xDC (rewritten below)
};

struct Obj {
    u8 pad0[4];
    VTable* vt;             // 0x04
    u8 type;                // 0x08
    u8 pad9[0x1F];
    float px, py, pz;       // 0x28.. (overlaid by unk2C pointer in callers)
};

// ---------------------------------------------------------------------
// Raw layouts used by the update, written as offset accessors.

#define AT(T, p, off) (*(T*)((char*)(p) + (off)))

struct Iterator {
    List* list;
    NodeRef cur;
    u32 mask;
    u8 type;
    Iterator() : list(0), cur(0), mask(0xFFFFFFFF), type(0xFF) {}
};

extern "C" Iterator fn_1_2D79C(void* manager, s32 a, u32 b);

// advance to the next node accepted by the filter
static inline void IterNext(Iterator* it, u32 filterMask, u8 filterType) {
    it->cur.node = it->cur.node->next;
    while (Test(it->cur != fn_1_2B4A0(it->list))) {
        void* object = it->cur.node->object;
        if (filterMask == 0xFFFFFFFF || (filterMask & AT(u32, object, 0x38)) ||
            filterType == AT(u8, object, 8)) {
            break;
        }
        it->cur.node = it->cur.node->next;
    }
}

extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_1E6F0;
extern "C" void* lbl_1_bss_2C320;
extern "C" void* lbl_1_bss_48F78;
extern "C" void* lbl_1_bss_23338;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_3ECE4;
extern "C" float lbl_1_bss_9680;
extern "C" signed char lbl_1_bss_9684;

extern "C" void fn_1_9F0C0(void*);
extern "C" void fn_1_75A58(void*);
extern "C" void fn_1_7BF5C(void*);
extern "C" void fn_1_7D92C(void*);
extern "C" void fn_1_30368(void*);
extern "C" void fn_1_37F04(void*);
extern "C" void fn_1_7DA74(void*);
extern "C" void fn_1_7DAB8(void*);
extern "C" void fn_1_D546C(void*);
extern "C" void fn_1_D7E7C(void*);
extern "C" void fn_1_A14C8(void*);
extern "C" void fn_1_34100(void*);
extern "C" void fn_1_AE978(void*, void*);
extern "C" void fn_1_1698AC(void*, void*);
extern "C" Iterator fn_1_2B63C(void* list, s32 mask, s32 type);
extern "C" u8 fn_1_C15BC(void* h, s32 bit);
extern "C" void fn_1_C1530(void* h, s32 bit, s32 v);
extern "C" void fn_1_C1604(void* h, s32 bit, s32 v);
extern "C" void fn_1_C1010(void* h, s32 bit, s32 a, s32 time);
extern "C" u8 fn_1_C15DC(void* h, s32 bit);
extern "C" void fn_1_2E9D8(void* body, Vec4* impulse);

// collect up to `max` objects of the manager within `radius` of `*center`
extern "C" s32 fn_1_2DD7C(void* self, void** out, s32 max, float* center, u32 mask, u8 type,
                          float radius) {
    s32 count = 0;
    s32 i = 0;
    Iterator it = fn_1_2D79C(lbl_1_bss_967C, mask, type);
    float cx = center[0];
    float cy = center[1];
    float cz = center[2];
    u32 m = it.mask;
    u8 t = it.type;
    List* list = it.list;
    Node* cur = it.cur.node;
    for (;;) {
        if (Test(cur == fn_1_2B4A0(list).node)) {
            return count;
        }
        {
            void* object = cur->object;
            float dx = AT(float, object, 0x10) - cx;
            float dy = AT(float, object, 0x14) - cy;
            float dz = AT(float, object, 0x18) - cz;
            if (dx * dx + dy * dy + dz * dz < radius * radius) {
                count++;
                out[i] = object;
                i++;
                if (count == max) {
                    return count;
                }
            }
        }
        cur = cur->next;
        while (Test(cur != fn_1_2B4A0(list).node)) {
            void* object = cur->object;
            if (m == 0xFFFFFFFF || (m & AT(u32, object, 0x38)) || t == AT(u8, object, 8)) {
                break;
            }
            cur = cur->next;
        }
    }
}

static inline void Normalize(Vec4* v, float lenSq, float* lenOut) {
    float len = lenSq;
    if (len > 0.0f) {
        len = sqrtf(len);
    }
    if (len != 0.0f) {
        float inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    } else {
        len = 0.0f;
    }
    *lenOut = len;
}

// fn_1_2DF48 steps the manager `self` (r3, not otherwise saved by the draft;
// the entry reads r3 as the manager).
extern "C" void fn_1_2DF48(void* self) {
    Iterator it;
    void* objs[8] = {0};
    s32 n;
    s32 i;
    s32 j;

    fn_1_9F0C0(AT(void*, self, 0x10));
    fn_1_75A58(AT(void*, self, 0x04));
    fn_1_7BF5C(AT(void*, self, 0x08));
    fn_1_7D92C(lbl_1_bss_1E6F0);
    fn_1_30368(AT(void*, self, 0x14));
    fn_1_37F04(AT(void*, self, 0x0C));

    // run every object of the list; objects that report done are destroyed
    {
        List* list = AT(List*, self, 0x18);
        Iterator run = fn_1_2B63C(list, -1, 0xFF);
        u32 m = run.mask;
        u8 t = run.type;
        for (;;) {
            if (Test(run.cur == fn_1_2B4A0(run.list))) {
                break;
            }
            {
                Obj* object = run.cur.node->object;
                if (object->vt->isDone(object)) {
                    Obj* o = run.cur.node->object;
                    fn_1_AE978(lbl_1_bss_2C320, o);
                    fn_1_1698AC(lbl_1_bss_48F78, run.cur.node->object);
                    {
                        Obj* d = run.cur.node->object;
                        d->vt->destroy(d);
                    }
                    fn_1_2B4AC(list, &run);
                    continue;
                }
            }
            IterNext(&run, m, t);
        }
    }

    fn_1_7DA74(lbl_1_bss_1E6F0);
    fn_1_D546C(AT(void*, self, 0x120));
    fn_1_D7E7C(AT(void*, self, 0x124));
    fn_1_7DAB8(lbl_1_bss_1E6F0);

    // gather the karts (mask 4)
    n = 0;
    {
        Iterator g = fn_1_2D79C(self, 4, 0xFF);
        u32 m = g.mask;
        u8 t = g.type;
        i = 0;
        while (!Test(g.cur == fn_1_2B4A0(g.list))) {
            n++;
            objs[i] = g.cur.node->object;
            i++;
            IterNext(&g, m, t);
        }
    }

    if (!lbl_1_bss_9684) {
        lbl_1_bss_9684 = 1;
        lbl_1_bss_9680 = 10.0f;
    }

    {
        float rangeNear = AT(float, lbl_1_bss_3ECE4, 0x118);
        float rangeFar = AT(float, lbl_1_bss_3ECE4, 0x500);

        for (i = 0; i < n; i++) {
            void* objA = AT(void*, objs[i], 0x78);
            void* handleA = AT(void*, AT(void*, objA, 0x38), 0x88);
            if (fn_1_C15BC(handleA, 0x13)) {
                continue;
            }
            for (j = i + 1; j < n; j++) {
                void* objB = AT(void*, objs[j], 0x78);
                void* handleB = AT(void*, AT(void*, objB, 0x38), 0x88);
                if (fn_1_C15BC(handleB, 0x13)) {
                    continue;
                }
                {
                    u8 sameTeam = 1;
                    u8 shared = 0;
                    Vec4 dir;
                    Vec4 posB;
                    Vec4 posA;
                    float dist;
                    u8 pushB;
                    u8 pushA;
                    void* physB;
                    void* physA;

                    if (AT(u32, lbl_1_bss_27C0, 0x60) != 0 &&
                        AT(s32, AT(void*, objB, 0x38), 0xDC) ==
                            AT(s32, AT(void*, objA, 0x38), 0xDC)) {
                        shared = 1;
                    }
                    if (!shared && AT(void*, AT(void*, objB, 0x38), 0x158) !=
                                       AT(void*, objA, 0x38)) {
                        sameTeam = 0;
                    }

                    physB = AT(void*, *AT(void**, objB, 0x2C), 0x94);
                    physA = AT(void*, *AT(void**, objA, 0x2C), 0x94);
                    posB = AT(Vec4, physB, 0x30);
                    posA = AT(Vec4, physA, 0x30);
                    dir.x = posB.x - posA.x;
                    dir.y = posB.y - posA.y;
                    dir.z = posB.z - posA.z;
                    dir.w = posB.w;
                    Normalize(&dir,
                              dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y),
                              &dist);

                    pushB = 0;
                    pushA = 0;
                    if (dist <= rangeNear && fn_1_C15BC(handleA, 2)) {
                        if (fn_1_C15BC(handleB, 2)) {
                            pushB = 1;
                            pushA = 1;
                        } else if (fn_1_C15BC(handleB, 0)) {
                            if (sameTeam) {
                                if (!fn_1_C15BC(handleB, 0x14)) {
                                    fn_1_C1530(handleB, 0x14, 0);
                                }
                            } else {
                                fn_1_C1604(handleB, 0, 0);
                                fn_1_C1010(handleB, 0x13, 0, 0x3E8);
                            }
                            pushA = 1;
                        } else {
                            void* infoB = AT(void*, objB, 0x38);
                            if (AT(s32, infoB, 0x94) <= 0) {
                                if (sameTeam) {
                                    if (!fn_1_C15BC(handleB, 0x14)) {
                                        fn_1_C1530(handleB, 0x14, 0);
                                    }
                                } else {
                                    void* infoA = AT(void*, objA, 0x38);
                                    AT(VTable*, infoB, 4)->hit((Obj*)infoB, (Obj*)infoA, 8,
                                                               fn_1_C15DC(handleA, 2));
                                    fn_1_C1010(handleB, 0x13, 0, 0x3E8);
                                }
                            }
                        }
                    } else if (dist <= rangeNear && fn_1_C15BC(handleB, 2)) {
                        if (fn_1_C15BC(handleA, 0)) {
                            if (sameTeam) {
                                if (!fn_1_C15BC(handleA, 0x14)) {
                                    fn_1_C1530(handleA, 0x14, 0);
                                }
                            } else {
                                fn_1_C1604(handleA, 0, 0);
                                fn_1_C1010(handleA, 0x13, 0, 0x3E8);
                            }
                            pushB = 1;
                        } else {
                            void* infoA = AT(void*, objA, 0x38);
                            if (AT(s32, infoA, 0x94) <= 0) {
                                if (sameTeam) {
                                    if (!fn_1_C15BC(handleA, 0x14)) {
                                        fn_1_C1530(handleA, 0x14, 0);
                                    }
                                } else {
                                    void* infoB = AT(void*, objB, 0x38);
                                    AT(VTable*, infoA, 4)->hit((Obj*)infoA, (Obj*)infoB, 8,
                                                               fn_1_C15DC(handleB, 2));
                                    fn_1_C1010(handleA, 0x13, 0, 0x3E8);
                                }
                            }
                        }
                    } else if (dist <= rangeFar && fn_1_C15BC(handleA, 0)) {
                        if (!fn_1_C15BC(handleB, 0)) {
                            pushA = 1;
                            if (sameTeam) {
                                if (!fn_1_C15BC(handleB, 0x14)) {
                                    fn_1_C1530(handleB, 0x14, 0);
                                }
                            } else {
                                fn_1_C1604(handleA, 0, 0);
                                {
                                    void* infoA = AT(void*, objA, 0x38);
                                    void* infoB = AT(void*, objB, 0x38);
                                    AT(VTable*, infoB, 4)->hit((Obj*)infoB, (Obj*)infoA, 7,
                                                               fn_1_C15DC(handleB, 0));
                                }
                                fn_1_C1010(handleB, 0x13, 0, 0x3E8);
                            }
                        }
                    } else if (dist <= rangeFar && fn_1_C15BC(handleB, 0)) {
                        pushB = 1;
                        if (sameTeam) {
                            if (!fn_1_C15BC(handleA, 0x14)) {
                                fn_1_C1530(handleA, 0x14, 0);
                            }
                        } else {
                            fn_1_C1604(handleB, 0, 0);
                            {
                                void* infoB = AT(void*, objB, 0x38);
                                void* infoA = AT(void*, objA, 0x38);
                                AT(VTable*, infoA, 4)->hit((Obj*)infoA, (Obj*)infoB, 7,
                                                           fn_1_C15DC(handleA, 0));
                            }
                            fn_1_C1010(handleA, 0x13, 0, 0x3E8);
                        }
                    }

                    if (pushA) {
                        Vec4 impulse;
                        void* body = *AT(void**, objB, 0x2C);
                        void* phys = AT(void*, body, 0x94);
                        float k;
                        impulse = dir;
                        k = lbl_1_bss_9680 * AT(float, phys, 0x1B0);
                        impulse.x = dir.x * k;
                        impulse.y = dir.y * k;
                        impulse.z = dir.z * k;
                        fn_1_2E9D8(body, &impulse);
                        fn_1_C1010(handleB, 0x13, 0, 0xC8);
                    }
                    if (pushB) {
                        Vec4 impulse;
                        void* body = *AT(void**, objA, 0x2C);
                        void* phys = AT(void*, body, 0x94);
                        float k;
                        impulse = dir;
                        k = lbl_1_bss_9680 * -AT(float, phys, 0x1B0);
                        impulse.x = dir.x * k;
                        impulse.y = dir.y * k;
                        impulse.z = dir.z * k;
                        fn_1_2E9D8(body, &impulse);
                        fn_1_C1010(handleA, 0x13, 0, 0xC8);
                    }
                }
            }
        }
    }

    fn_1_A14C8(lbl_1_bss_23338);
    for (i = 0; i < 8; i++) {
        char* slot = (char*)self + i * 0x20;
        if (AT(u8, slot, 0x1C) != 0) {
            fn_1_34100(AT(void*, slot, 0x30));
        }
    }
}

// body (r3) with a physics block at +0x94: adds scale*impulse to its velocity,
// copies it to the body's direction and re-normalises it
extern "C" void fn_1_2E9D8(void* body, Vec4* impulse) {
    void* phys = AT(void*, body, 0x94);
    float scale = AT(float, phys, 0xA4);
    float lenSq;
    float len;
    Vec4 d;

    float ix = scale * impulse->x;
    float iy = scale * impulse->y;
    float iz = scale * impulse->z;
    AT(float, phys, 0x60) += ix;
    AT(float, phys, 0x64) += iy;
    AT(float, phys, 0x68) += iz;

    {
        void* p2 = AT(void*, body, 0x94);
        AT(float, body, 0x40) = AT(float, p2, 0x60);
        AT(float, body, 0x44) = AT(float, p2, 0x64);
        AT(float, body, 0x48) = AT(float, p2, 0x68);
        AT(float, body, 0x4C) = AT(float, p2, 0x6C);
    }
    AT(float, body, 0x50) = AT(float, body, 0x40);
    AT(float, body, 0x54) = AT(float, body, 0x44);
    AT(float, body, 0x58) = AT(float, body, 0x48);
    AT(float, body, 0x5C) = AT(float, body, 0x4C);

    d.x = AT(float, body, 0x50);
    d.y = AT(float, body, 0x54);
    d.z = AT(float, body, 0x58);
    float xx = d.x * d.x;
    float yy = d.y * d.y;
    float zz = d.z * d.z;
    lenSq = zz + (xx + yy);
    len = lenSq;
    if (len > 0.0f) {
        len = sqrtf(len);
    }
    if (len != 0.0f) {
        float inv = 1.0f / len;
        AT(float, body, 0x50) = AT(float, body, 0x50) * inv;
        AT(float, body, 0x54) = AT(float, body, 0x54) * inv;
        AT(float, body, 0x58) = AT(float, body, 0x58) * inv;
    } else {
        len = 0.0f;
    }
    AT(float, body, 0x60) = len;
    if (AT(float, body, 0x60) <= 0.001f) {
        AT(float, body, 0x50) = AT(float, body, 0x10);
        AT(float, body, 0x54) = AT(float, body, 0x14);
        AT(float, body, 0x58) = AT(float, body, 0x18);
        AT(float, body, 0x5C) = AT(float, body, 0x1C);
    }
}

// find the live slot of the manager's 8-entry table whose word at +0x2C is
// `key`; returns 1 and the words at +0x24/+0x20 through the out pointers
extern "C" s32 fn_1_2EB74(void* self, u32 key, s32* out24, s32* out20) {
    s32 i;
    for (i = 0; i < 8; i++) {
        char* slot = (char*)self + i * 0x20;
        if (AT(u8, slot, 0x1C) != 0 && AT(u32, slot, 0x2C) == key) {
            if (out24 != 0) {
                *out24 = AT(s32, slot, 0x24);
            }
            if (out20 != 0) {
                *out20 = AT(s32, (char*)self + i * 0x20, 0x20);
            }
            return 1;
        }
    }
    return 0;
}
