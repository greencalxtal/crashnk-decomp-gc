// main_rel unit .text 0x271A40-0x27329C (Havok physics: narrow phase of the
// mesh trees). Names are local placeholders: only offsets, call targets and
// constants come from retail.
//
//   fn_1_271A40  shape at a+0x1E4 against b's tree: candidate triangle pairs.
//   fn_1_271ED4  tree at a+0x1E8 against b's tree, same contact handling.
//   fn_1_27228C  general pair through the mesh's virtual collide.
//   fn_1_27261C  sets up the box tree against box tree descent.
//   fn_1_272738  box tree against box tree.
//   fn_1_2729FC  sets up fn_1_272AE4.
//   fn_1_272AE4  7-slab tree against box tree.
//   fn_1_272E38  sets up fn_1_27313C for a shape.
//   fn_1_272F44  the same for a box built from a 3-component min/max pair.
//   fn_1_27313C  shape against box tree.
//   fn_1_27328C  counter at +0x44.

#include "rel/havok_island.h"

typedef signed long long s64;

struct BoxNode {
    BoxNode* child0;  // 0x00
    BoxNode* child1;  // 0x04
    u8 pad08[0x18];
    f32 half[3];      // 0x20: box starts at 0x10
    u8 pad2C[0x44];
    Tri* tri;         // 0x70
    u8 pad74[0xC];
    Mat44 mat;        // 0x80

    bool leaf() const { return child0 == 0 && child1 == 0; }
};

// Tree node with 7 slab intervals.
struct SlabNode {
    SlabNode* child0;  // 0x00
    SlabNode* child1;  // 0x04
    Tri* tri;          // 0x08
    f32 min[7];        // 0x0C
    f32 max[7];        // 0x28

    bool leaf() const { return child0 == 0 && child1 == 0; }
};

struct ContactPoint {
    f32 data[16];   // 0x00: Contact's 0x10..0x4F
    u8 f40;         // 0x40: Contact's f50
    u8 pad41[3];
    f32 f44[5];     // 0x44: Contact's 0x54..0x67
    s32 triA;       // 0x58
    s32 triB;       // 0x5C
};

struct Manifold {
    u8 pad00[4];
    u32 size;            // 0x04
    ContactPoint* data;  // 0x08
    u8 f0C;              // 0x0C
    f32 f10;             // 0x10: squared merge distance
};

typedef u8 (*PairFilter)(Entity* a, Entity* b, void* point);

struct Collider {
    u8 pad00[0x14];
    f32 tolerance;      // 0x14
    u8 pad18[0x94];
    PairFilter filter;  // 0xAC
    u8 padB0[0x18C];
    u8 manifolds[4];    // 0x23C: map keyed by the entity pair
};

typedef void (*CollideFn)(void* mesh, Entity* a, Entity* b, u8* flag, Vec<ContactPoint>* out);

// Fixed capacity array with inline storage (top bit of capFlags = not heap owned).
struct Candidate {
    s32 tri;
    s32 pad;
};

struct CandidateArray {
    Candidate* data;  // 0x00
    s32 size;         // 0x04
    u32 capFlags;     // 0x08
    Candidate storage[128];

    CandidateArray() {
        data = storage;
        size = 0;
        capFlags = 0x80000080;
    }
    ~CandidateArray() {
        if ((capFlags & 0x80000000) == 0) {
            fn_1_236F64(data, capFlags * 8, 4);
        }
    }
    // Never heap allocated; keeps mwcc's weak destructor off __dl__FPv.
    static void operator delete(void* p) { fn_1_236D24(p); }
};

extern "C" {
extern const f32 lbl_1_rodata_1A8F0;  // -1.0f
extern const f32 lbl_1_rodata_1A8F8;  // 0.5f
extern const f32 lbl_1_rodata_1A918;  // 0.001f
extern const f32 lbl_1_rodata_1AA14;  // 8.0f
extern s32 lbl_1_bss_66B84;           // leaf hits
extern s32 lbl_1_bss_66B88;           // node visits
extern f32 lbl_1_bss_68C50[4];
extern char lbl_1_data_3616C[];
void fn_1_28EE64(Entity* e);                                   // updates mat
void fn_1_2F1884(Mat44* out, const Mat44* m);                  // inverse
void fn_1_2F1F24(Mat44* out, const Mat44* a, const Mat44* b);  // product
void* fn_1_2F1758(void* self);
BoxNode* fn_1_2665B4(void* tree);
f32 fn_1_2685E4(Contact* out, f32 (*vertsA)[4], Tri* a, f32 (*vertsB)[4], Tri* b, const Mat44* matA,
                const Mat44* matB);
u8 fn_1_26B18C(void* w, Entity* a, Entity* b, void* point);
void fn_1_26C818(Manifold* m, f32* point);
void fn_1_26CAFC(Manifold* m, const Mat44* a, const Mat44* b);
void fn_1_271778(void* shape, BoxNode* node, const Mat44* m, CandidateArray* as, Vec<Tri*>* bs, f32 tol);
void fn_1_2759A4(Vec<ContactPoint>* v, int zero);
Manifold* fn_1_276294(void* map, u8* isNew, s64* key, void* arg3, u16 idx);
void fn_1_27329C(Manifold* m);
void fn_1_282794(f32* out, const f32* box, const Mat44* m, f32 margin);
u8 fn_1_284CA0(void* shape, const Mat44* m, const void* halfA, const void* halfB, f32 margin);
u8 fn_1_285138(const void* box, const Mat44* m1, const Mat44* m2, Mat44* out, const f32* halfA,
               const f32* halfB, f32 margin);

void fn_1_272738(void* treeA, void* treeB, BoxNode* a, BoxNode* b, const Mat44* m1, const Mat44* m2,
                 Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin);
void fn_1_272AE4(SlabNode* a, BoxNode* b, const Mat44* m, Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin);
void fn_1_27313C(void* shape, BoxNode* n, const Mat44* m, Vec<Tri*>* out, f32 margin);
void fn_1_27261C(void* treeA, void* treeB, const Mat44* bToA, Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin);
void fn_1_2729FC(SlabNode** shape, void* tree, const Mat44* m, Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin);
}

static inline void pushTri(Vec<Tri*>* v, Tri* tri) {
    Body* value = (Body*)tri;  // fn_1_23A1C8 appends any 4-byte element
    fn_1_23A1C8((Vec<Body*>*)v, (Body**)v->end(), 1, &value);
}

static inline const Mat44* inverseOf(const Entity* e) {
    return (const Mat44*)e->pad190;
}

// Records the contact unless one within nearSq is known or the filter drops it.
static inline void addContact(void* w, Entity* a, Entity* b, Contact& c, Vec<Contact>* contacts, f32 nearSq) {
    bool isNew = true;
    for (Contact *k = contacts->begin(), *e = contacts->end(); k != e; k++) {
        Vec4 d(k->pos.x - c.pos.x, k->pos.y - c.pos.y, k->pos.z - c.pos.z);
        if (d.x * d.x + d.y * d.y + d.z * d.z < nearSq) {
            isNew = false;
            break;
        }
    }
    if (isNew && fn_1_26B18C(w, a, b, &c.f10)) {
        contacts->push(c);
    }
}

#pragma auto_inline off  // retail calls the recursive descents

extern "C" u8 fn_1_271A40(void* w, Entity* a, Entity* b, Vec<Pair>* pairs, Vec<Contact>* contacts,
                          f32 tolerance) {
    Contact c;
    c.pair.a = a;
    c.pair.b = b;
    OwnVec<Tri*> bs;
    CandidateArray as;
    void* shape = *(void**)((char*)a + 0x1E4);
    void* treeB = b->tree;
    if (shape == 0 || treeB == 0) {
        return 0;
    }
    fn_1_28EE64(b);
    fn_1_28EE64(a);
    Mat44 bToA;
    fn_1_2F1F24(&bToA, inverseOf(a), &b->mat);
    Mat44 bToACopy = bToA;
    Mat44 rootToA;
    fn_1_2F1F24(&rootToA, &bToACopy, (const Mat44*)((char*)fn_1_2665B4(treeB) + 0x30));
    Mat44 rootCopy = rootToA;
    fn_1_271778(shape, fn_1_2665B4(treeB), &rootCopy, &as, &bs, tolerance);
    f32 nearSq = lbl_1_rodata_1A918 * (tolerance * tolerance);
    Tri* tris = a->mesh->tris;
    for (s32 i = 0; i < as.size; i++) {
        fn_1_28EE64(b);
        fn_1_28EE64(a);
        f32 dist = fn_1_2685E4(&c, a->mesh->verts, &tris[as.data[i].tri], b->mesh->verts, bs.data[i], &a->mat,
                               &b->mat);
        if (lbl_1_rodata_1A8F0 == dist) {
            pairs->push(Pair(a, b));
            return 1;
        }
        if (dist < tolerance && a->f58 == 0 && b->f58 == 0) {
            addContact(w, a, b, c, contacts, nearSq);
        }
    }
    return 1;
}

extern "C" u8 fn_1_271ED4(void* w, Entity* a, Entity* b, Vec<Pair>* pairs, Vec<Contact>* contacts,
                          f32 tolerance) {
    Contact c;
    c.pair.a = a;
    c.pair.b = b;
    OwnVec<Tri*> as;
    OwnVec<Tri*> bs;
    SlabNode** shape = *(SlabNode***)((char*)a + 0x1E8);
    void* treeB = b->tree;
    if (shape == 0 || treeB == 0) {
        return 0;
    }
    fn_1_28EE64(b);
    fn_1_28EE64(a);
    Mat44 bToA;
    fn_1_2F1F24(&bToA, inverseOf(a), &b->mat);
    fn_1_2729FC(shape, treeB, &bToA, &as, &bs, tolerance);
    f32 nearSq = lbl_1_rodata_1A918 * (tolerance * tolerance);
    for (u32 i = 0; i < as.size; i++) {
        c.triA = as.data[i] - a->mesh->tris;
        c.triB = bs.data[i] - b->mesh->tris;
        fn_1_28EE64(b);
        fn_1_28EE64(a);
        f32 dist = fn_1_2685E4(&c, a->mesh->verts, as.data[i], b->mesh->verts, bs.data[i], &a->mat, &b->mat);
        if (lbl_1_rodata_1A8F0 == dist) {
            pairs->push(Pair(a, b));
            return 1;
        }
        if (dist < tolerance && a->f58 == 0 && b->f58 == 0) {
            addContact(w, a, b, c, contacts, nearSq);
        }
    }
    return 1;
}

extern "C" void fn_1_27228C(Collider* w, Entity* a, Entity* b, Vec<Pair>* pairs, Vec<Pair>* noContactPairs,
                            Vec<Contact>* contacts) {
    u8 penetrating = 0;
    Vec<ContactPoint> found;
    found.cap = 0;
    found.size = 0;
    found.data = 0;
    void* mesh = a->mesh;
    ((CollideFn*)*(void**)mesh)[6](mesh, a, b, &penetrating, &found);
    if (penetrating == 0 && found.size == 0) {
        fn_1_2759A4(&found, 0);
        return;
    }
    s64 key = ((s64)(s32)b << 32) + (s32)a;
    u8 existed;
    // Retail leaves the last two arguments as whatever the registers hold.
    Manifold* m = fn_1_276294(w->manifolds, &existed, &key, 0, 0);
    if (existed == 0) {
        m->f10 = w->tolerance * w->tolerance;
        m->f0C = 1;
        fn_1_27329C(m);
    }
    fn_1_28EE64(a);
    fn_1_28EE64(b);
    fn_1_26CAFC(m, &b->mat, &a->mat);
    if (penetrating != 0) {
        if (w->filter == 0 || w->filter(b, a, 0) != 0) {
            if (b->f58 != 0 || a->f58 != 0) {
                noContactPairs->push(Pair(b, a));
            } else {
                pairs->push(Pair(b, a));
            }
        }
        fn_1_2759A4(&found, 0);
        return;
    }
    if (a->f58 != 0 || b->f58 != 0) {
        fn_1_2759A4(&found, 0);
        return;
    }
    for (ContactPoint *p = found.begin(), *e = found.end(); p != e; p++) {
        if (fn_1_26B18C(w, b, a, p)) {
            fn_1_26C818(m, p->data);
        }
    }
    for (ContactPoint *p = m->data, *e = m->data + m->size; p != e; p++) {
        Contact c;
        c.pair.a = b;
        c.pair.b = a;
        f32* out = &c.f10.x;
        for (int i = 0; i < 16; i++) {
            out[i] = p->data[i];
        }
        c.f50 = p->f40;
        f32* tail = (f32*)((char*)&c + 0x54);
        for (int i = 0; i < 5; i++) {
            tail[i] = p->f44[i];
        }
        c.triA = p->triA;
        c.triB = p->triB;
        contacts->push(c);
    }
    fn_1_2759A4(&found, 0);
}

extern "C" void fn_1_27261C(void* treeA, void* treeB, const Mat44* bToA, Vec<Tri*>* as, Vec<Tri*>* bs,
                            f32 margin) {
    lbl_1_bss_66B84 = 0;
    lbl_1_bss_66B88 = 0;
    BoxNode* b = fn_1_2665B4(treeB);
    Mat44 invA;
    fn_1_2F1884(&invA, &fn_1_2665B4(treeA)->mat);
    Mat44 rel;
    fn_1_2F1F24(&rel, &invA, bToA);
    Mat44 unused;  // retail computes it and never reads it
    fn_1_2F1F24(&unused, &rel, &b->mat);
    b = fn_1_2665B4(treeB);
    Mat44 invA2;
    fn_1_2F1884(&invA2, &fn_1_2665B4(treeA)->mat);
    Mat44 m;
    fn_1_2F1F24(&m, &invA2, bToA);
    BoxNode* rootB = fn_1_2665B4(treeB);
    fn_1_272738(treeA, treeB, fn_1_2665B4(treeA), rootB, &m, &b->mat, as, bs, margin);
}

extern "C" void fn_1_272738(void* treeA, void* treeB, BoxNode* a, BoxNode* b, const Mat44* m1, const Mat44* m2,
                            Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin) {
    lbl_1_bss_66B88++;
    Mat44 combined;
    if (fn_1_285138((char*)a + 0x10, m1, m2, &combined, a->half, b->half, margin)) {
        return;
    }
    if (a->leaf() && b->leaf()) {
        lbl_1_bss_66B84++;
        pushTri(as, a->tri);
        pushTri(bs, b->tri);
        return;
    }
    f32 volA = lbl_1_rodata_1AA14 * (a->half[2] * (a->half[0] * a->half[1]));
    f32 volB = lbl_1_rodata_1AA14 * (b->half[2] * (b->half[0] * b->half[1]));
    if (b->leaf() || (!a->leaf() && volA > volB)) {
        BoxNode* child = a->child0;
        if (child != 0) {
            Mat44 inv;
            fn_1_2F1884(&inv, &child->mat);
            fn_1_272738(treeA, treeB, child, b, &inv, &combined, as, bs, margin);
        }
        child = a->child1;
        if (child != 0) {
            Mat44 inv;
            fn_1_2F1884(&inv, &child->mat);
            fn_1_272738(treeA, treeB, child, b, &inv, &combined, as, bs, margin);
        }
    } else {
        if (b->child0 != 0) {
            fn_1_272738(treeA, treeB, a, b->child0, &combined, &b->child0->mat, as, bs, margin);
        }
        if (b->child1 != 0) {
            fn_1_272738(treeA, treeB, a, b->child1, &combined, &b->child1->mat, as, bs, margin);
        }
    }
}

extern "C" void fn_1_2729FC(SlabNode** shape, void* tree, const Mat44* m, Vec<Tri*>* as, Vec<Tri*>* bs,
                            f32 margin) {
    Mat44 local = *m;
    SlabNode* root = *shape;
    fn_1_272AE4(root, fn_1_2665B4(tree), &local, as, bs, margin);
}

extern "C" void fn_1_272AE4(SlabNode* a, BoxNode* b, const Mat44* m, Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin) {
    f32 slabs[14];  // 7 minima, then 7 maxima
    fn_1_282794(slabs, (const f32*)((char*)b + 0x10), m, margin);
    for (int i = 0; i < 7; i++) {
        if (a->max[i] < slabs[i] || a->min[i] > slabs[7 + i]) {
            return;
        }
    }
    if (a->leaf() && b->leaf()) {
        pushTri(as, a->tri);
        pushTri(bs, b->tri);
        return;
    }
    f32 volA = (a->max[2] - a->min[2]) * ((a->max[0] - a->min[0]) * (a->max[1] - a->min[1]));
    f32 volB = lbl_1_rodata_1AA14 * (b->half[2] * (b->half[0] * b->half[1]));
    if (b->leaf() || (!a->leaf() && volA > volB)) {
        if (a->child0 != 0) {
            fn_1_272AE4(a->child0, b, m, as, bs, margin);
        }
        if (a->child1 != 0) {
            fn_1_272AE4(a->child1, b, m, as, bs, margin);
        }
    } else {
        if (b->child0 != 0) {
            fn_1_272AE4(a, b->child0, m, as, bs, margin);
        }
        if (b->child1 != 0) {
            fn_1_272AE4(a, b->child1, m, as, bs, margin);
        }
    }
}

extern "C" void fn_1_272E38(void* shape, void* tree, const Mat44* m, Vec<Tri*>* out, f32 margin) {
    Mat44 xf;
    fn_1_2F1F24(&xf, m, &fn_1_2665B4(tree)->mat);
    Mat44 copy = xf;
    fn_1_27313C(shape, fn_1_2665B4(tree), &copy, out, margin);
}

// Box shape built on the stack for fn_1_27313C.
struct BoxShape : Event {
    f32 half[4];  // 0x10
    Mat44 xf;     // 0x20

    BoxShape() {
        vt = lbl_1_data_3616C;
        half[0] = lbl_1_bss_68C50[0];
        half[1] = lbl_1_bss_68C50[1];
        half[2] = lbl_1_bss_68C50[2];
        half[3] = lbl_1_bss_68C50[3];
        fn_1_2F1758(&xf);
    }
    ~BoxShape() { vt = lbl_1_data_3616C; }
} __attribute__((aligned(16)));

// bounds: minimum xyz at 0x00, maximum xyz at 0x10.
extern "C" void fn_1_272F44(const f32* bounds, void* tree, const Mat44* m, Vec<Tri*>* out, f32 margin) {
    Mat44 xf;
    fn_1_2F1F24(&xf, m, &fn_1_2665B4(tree)->mat);
    Mat44 copy = xf;
    BoxShape box;
    f32 dx = bounds[4] - bounds[0];
    f32 dy = bounds[5] - bounds[1];
    f32 dz = bounds[6] - bounds[2];
    box.half[0] = lbl_1_rodata_1A8F8 * dx;
    box.half[1] = lbl_1_rodata_1A8F8 * dy;
    box.half[2] = lbl_1_rodata_1A8F8 * dz;
    box.half[3] = 0.0f;  // retail stores an f31 it never set
    fn_1_27313C(&box, fn_1_2665B4(tree), &copy, out, margin);
}

extern "C" void fn_1_27313C(void* shape, BoxNode* n, const Mat44* m, Vec<Tri*>* out, f32 margin) {
    lbl_1_bss_66B88++;
    if (fn_1_284CA0(shape, m, (char*)shape + 0x10, n->half, margin)) {
        return;
    }
    if (n->leaf()) {
        lbl_1_bss_66B84++;
        pushTri(out, n->tri);
        return;
    }
    BoxNode* child = n->child0;
    if (child != 0) {
        Mat44 xf;
        fn_1_2F1F24(&xf, m, &child->mat);
        fn_1_27313C(shape, child, &xf, out, margin);
    }
    child = n->child1;
    if (child != 0) {
        Mat44 xf;
        fn_1_2F1F24(&xf, m, &child->mat);
        fn_1_27313C(shape, child, &xf, out, margin);
    }
}

extern "C" void fn_1_27328C(void* w) {
    *(s32*)((char*)w + 0x44) += 1;
}
