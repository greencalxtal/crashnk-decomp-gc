// REL unit .text 0x110AC8..0x111718: HUD speedometer. fn_1_110AC8 queues an
// entry, fn_1_110B20 switches the mode byte, fn_1_110D24/110DB8 are the
// per-frame updates, fn_1_110FF0 places the gauge in the world.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

struct Node {
    Node* next;  // 0x00
    u32 pad4;
    void* obj;   // 0x08
};
struct List;
struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
};
struct Iterator {
    List* list;
    NodeRef cur;
    u32 mask;
    u8 type;
};

extern "C" {
void fn_1_103814(void*);
void fn_1_112E50(void*);
void fn_1_1132D8(void*, void*, void*, void*);
void* fn_1_10B98(void*, s32);
NodeRef fn_1_1B804(List* list);
Iterator fn_1_4E498(void* pool, s32 mask, s32 type);
void fn_1_20910(void* list, s32 arg);
void* fn_1_2D83C(void* list, s32 index);
u8 fn_1_3BAC8(u32 a);
void* fn_1_4EDC8(void*, s32);
void fn_1_59DE8(void*, void*);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_944E4(void* a, s32 b);
s32 fn_1_232BAC(void*, void*, void*, s32, s32);
void fn_800A66FC(void*);
void fn_800A6E3C(void*, void*);
void fn_800A6EFC(void*, void*);
void fn_800AD880(void*, void*, void*);
void fn_800AD8E4(void*, void*, void*);

extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_7178;
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_C50C;
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_43CDC;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_4604;
extern void* lbl_1_bss_60E68;
extern u8 lbl_1_bss_45F80[];
}

typedef s32 (*RangeFn)(void*, s32, s32);

// virtual range(min, max) of the object at +0x98 of lbl_1_bss_730
static inline s32 randRange(s32 lo, s32 hi) {
    u8* o = (u8*)lbl_1_bss_730 + 0x98;
    return ((RangeFn)(*(void***)o)[0x1C / 4])(o, lo, hi);
}

static inline u8 idle() {
    return S32(lbl_1_bss_28B0, 0x180) == 0 && S32(lbl_1_bss_28B0, 0x184) == 0;
}

extern "C" void fn_1_110AC8(void* self, void* item, u8 flag) {
    if (idle()) {
        PTR(self, 0xB4 + S32(self, 0xD0) * 4) = item;
        U8(self, 0xC8 + S32(self, 0xD0)++) = flag;
    }
}

extern "C" void fn_1_110B20(void* self, u8 mode) {
    if (mode == U8(self, 0xB0))
        return;
    if (mode != 0) {
        fn_1_20910(lbl_1_bss_7178, 1);
        void* p = fn_1_2D83C(lbl_1_bss_967C, 0);
        if (p)
            fn_1_944E4(PTR(p, 0x78), 1);
    } else {
        if (fn_1_3BAC8((u32)lbl_1_bss_C50C)) {
            fn_1_20910(lbl_1_bss_7178, 1);
        } else {
            u8 busy = 0;
            Iterator it = fn_1_4E498(lbl_1_bss_12C5C, 0x40, 0xFF);
            while (it.cur.node != fn_1_1B804(it.list).node) {
                if (S32(it.cur.node->obj, 0x60) != 4) {
                    busy = 1;
                    break;
                }
                it.cur.node = it.cur.node->next;
                while (it.cur.node != fn_1_1B804(it.list).node) {
                    void* o = it.cur.node->obj;
                    if (it.mask == 0xFFFFFFFF || (it.mask & S32(o, 0x10)) || it.type == U8(o, 0xC))
                        break;
                    it.cur.node = it.cur.node->next;
                }
            }
            if (busy)
                fn_1_20910(lbl_1_bss_7178, 1);
            else
                fn_1_20910(lbl_1_bss_7178, 0);
        }
        void* p = fn_1_2D83C(lbl_1_bss_967C, 0);
        if (p)
            fn_1_944E4(PTR(p, 0x78), 0);
    }
    U8(self, 0xB0) = mode;
}

extern "C" void fn_1_110D24(void* self) {
    if (S32(self, 4) != 4)
        return;
    void* q = PTR(self, 0x68);
    if (q != 0 && !((U32(PTR(q, 0x28), 0x18) >> 2) & 1))
        return;
    if (U8(self, 0xD4) != 0) {
        S32(self, 4) = 5;
        fn_1_112E50(self);
    } else {
        fn_1_110B20(self, 0);
        S32(self, 4) = 0;
    }
    fn_1_103814(lbl_1_bss_43CDC);
}

extern "C" void fn_1_110DB8(void* self) {
    u8* b = lbl_1_bss_45F80;
    if (U8(self, 0xD4) == 0)
        return;
    // 0xC-byte track record: {keys {time, value}*, count, loop flag}
    u8* track = (u8*)self + S32(self, 0x5C) * 0xC;
    if (U8(track, 0xE4) == 0) {
        // function-local statics with their guard bytes
        if ((s8)b[0x60C] == 0) {
            S32(b, 0x608) = 200;
            b[0x60C] = 1;
        }
        if ((s8)b[0x614] == 0) {
            S32(b, 0x610) = 100;
            b[0x614] = 1;
        }
        if ((s8)b[0x61C] == 0) {
            S32(b, 0x618) = S32(b, 0x608);
            b[0x61C] = 1;
        }
        S32(b, 0x618) -= S32(PTR(lbl_1_bss_84C0, 4), 8);
        if (S32(b, 0x618) <= 0) {
            S32(b, 0x618) = randRange(S32(b, 0x610), S32(b, 0x608));
            s32 r = randRange(0, 5);
            fn_1_6C160(PTR(self, 0xC), r, 0);
            S32(self, 0xD8) = r;
        }
        return;
    }
    void* q = PTR(self, 0x68);
    if (q == 0 || !((U32(PTR(q, 0x28), 0x18) >> 2) & 1))
        return;
    if (S32(self, 0xA0) == 0)
        S32(self, 0xA0) = S32(PTR(lbl_1_bss_84C0, 4), 0xC);
    s32 elapsed = S32(PTR(lbl_1_bss_84C0, 4), 0xC) - S32(self, 0xA0);
    while (S32(self, 0x334) < S32(self, 0xE0 + S32(self, 0x5C) * 0xC) - 1 &&
           S32(PTR(track, 0xDC), S32(self, 0x334) * 8) < elapsed) {
        S32(self, 0x334)++;
        if (S32(self, 0x334) == S32(self, 0xE0 + S32(self, 0x5C) * 0xC)) {
            S32(self, 0x334)--;
            break;
        }
    }
    s32 r = S32(PTR(self, 0xDC + S32(self, 0x5C) * 0xC), S32(self, 0x334) * 8 + 4);
    fn_1_6C160(PTR(self, 0xC), r, 0);
    S32(self, 0xD8) = r;
}

static inline void normalize(f32* v) {
    f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    f32 inv = 1.0f / len;
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
}

static inline void copy3(void* self, u32 dst, u32 src) {
    F32(self, dst) = F32(self, src);
    F32(self, dst + 4) = F32(self, src + 4);
    F32(self, dst + 8) = F32(self, src + 8);
}

extern "C" void fn_1_110FF0(void* self) {
    u8 hit = 0;
    fn_1_1132D8(self, fn_1_10B98(lbl_1_bss_4604, 0), (u8*)self + 0x70, (u8*)self + 0x88);
    copy3(self, 0x7C, 0x2C);
    copy3(self, 0x94, 0x38);
    void* obj = fn_1_4EDC8(lbl_1_bss_12C5C, 0);
    if (obj) {
        f32 m[16];
        fn_800A66FC(m);
        fn_1_59DE8(obj, m);
        fn_800AD8E4((u8*)self + 0x7C, (u8*)self + 0x7C, m);
        fn_800AD880((u8*)self + 0x94, (u8*)self + 0x94, m);
    }
    void* world = PTR(lbl_1_bss_60E68, 0x74);
    f32 m2[16];
    f32 m3[16];
    f32 t[4];
    fn_800A66FC(m2);
    fn_1_59DE8(obj, m2);
    fn_800A6E3C(m3, m2);
    fn_800A6EFC(m2, t);

    f32 a[3];
    f32 b[3];
    f32 c[3];
    a[0] = m2[0];
    a[1] = m2[1];
    a[2] = m2[2];
    b[0] = m2[4];
    b[1] = m2[5];
    b[2] = m2[6];
    c[0] = m2[8];
    c[1] = m2[9];
    c[2] = m2[10];
    normalize(a);
    normalize(c);
    normalize(b);

    f32 p0[4];
    f32 p1[4];
    s32 i;
    for (i = 0; i < 3; i++) {
        p0[i] = F32(self, 0x70 + i * 4) + c[i];
        p1[i] = F32(self, 0x7C + i * 4) + c[i];
    }
    p0[3] = 1.0f;
    p1[3] = 1.0f;
    if ((u8)fn_1_232BAC(world, p0, p1, 0, 0))
        hit = 1;
    if (!hit) {
        for (i = 0; i < 3; i++)
            p1[i] = t[i] + a[i] * F32(self, 0x14) + b[i] * F32(self, 0x18) + c[i] * F32(self, 0x1C) + c[i];
        p1[3] = 1.0f;
        if ((u8)fn_1_232BAC(world, p0, p1, 0, 0))
            hit = 1;
    }
    if (hit) {
        F32(self, 0x2C) = -F32(self, 0x2C);
        F32(self, 0x38) = -F32(self, 0x38);
        F32(self, 0x14) = -F32(self, 0x14);
        F32(self, 0x58) = -F32(self, 0x58);
    }
}
