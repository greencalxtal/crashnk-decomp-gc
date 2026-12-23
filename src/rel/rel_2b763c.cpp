// main_rel unit .text 0x2B763C-0x2B77D0: checks that the triangle edges of a
// shape form a single connected component (union-find), stores the result.
#include "dolphin/types.h"

#pragma use_lmw_stmw on

struct Tri {
    u16 v[3];
};

struct TriVec {
    int cap;    // 0x00
    int size;   // 0x04
    Tri* data;  // 0x08
    TriVec() : cap(0), size(0), data(0) {}
};

struct PairVec {
    u32 cap;
    u32 size;
    u32* begin;
    PairVec() : cap(0), size(0), begin(0) {}
};

struct IntVec {
    int cap;
    int size;
    int* data;
    IntVec() : cap(0), size(0), data(0) {}
};

struct UnionFind {
    int parent[3];
    int list[3];
};

struct Shape {
    u8 pad00[0x14];
    s32 nVerts;  // 0x14
};

struct ShapeInfo {
    u8 pad00[0x6C];
    s32 components;  // 0x6C
    u8 pad70[0x18];
    s32 state;       // 0x88: 1 connected, 2 not
};

extern "C" {
void fn_1_2B7EB8(Shape* self, TriVec* out);
void fn_1_2A85A8(UnionFind* uf);
void fn_1_2A18FC(PairVec* v, u32* pos, u32 n, u32* value);
void fn_1_2A8954(UnionFind* uf, PairVec* pairs, int n);
int fn_1_2A8A50(UnionFind* uf, IntVec* out);
void fn_1_236D24(void* p);
void fn_1_2A1CC8(PairVec* v, int flag);
void fn_1_2A85C8(UnionFind* uf, int flag);
void fn_1_247DAC(TriVec* v, int flag);
}

extern "C" s32 fn_1_2B763C(Shape* self, ShapeInfo* info) {
    if (info->state != 0) {
        return 0;
    }
    TriVec tris;
    fn_1_2B7EB8(self, &tris);
    UnionFind uf;
    fn_1_2A85A8(&uf);
    int n = tris.size;
    PairVec pairs;
    for (int i = 0; i < n; i++) {
        u32 val[2];
        val[0] = tris.data[i].v[0];
        val[1] = tris.data[i].v[1];
        fn_1_2A18FC(&pairs, pairs.begin + pairs.size * 2, 1, val);
    }
    fn_1_2A8954(&uf, &pairs, self->nVerts);
    IntVec group;
    int count = 0;
    while ((u8)fn_1_2A8A50(&uf, &group)) {
        count++;
    }
    info->components = count;
    if (count != 1) {
        info->state = 2;
        if (group.data != 0) {
            fn_1_236D24(group.data);
        }
        fn_1_2A1CC8(&pairs, 0);
        fn_1_2A85C8(&uf, -1);
        fn_1_247DAC(&tris, 0);
        return 0;
    }
    info->state = 1;
    if (group.data != 0) {
        fn_1_236D24(group.data);
    }
    fn_1_2A1CC8(&pairs, 0);
    fn_1_2A85C8(&uf, -1);
    fn_1_247DAC(&tris, 0);
    return 1;
}
