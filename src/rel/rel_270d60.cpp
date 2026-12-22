// REL unit .text 0x270D60..0x271778 (Havok physics: contact pairs and events).
//
//   fn_1_270D60  adds a pair to the known pairs vB0 unless it is there.
//   fn_1_270E04  callback: kind 1 forwards to fn_1_2698A4, returns 0.
//   fn_1_270E34  starts a step: keeps in vE0 the pairs whose bodies are both
//                inactive, then clears vC8.
//   fn_1_270EF8  sorts the pairs of this step, walks them against the last
//                step's (vD4) and reports each added (0) or gone (1) pair to the
//                listener, then stores this step's pairs as the last ones.
//   fn_1_271210  deleting destructor of the pair change event.
//   fn_1_271294  reports every contact of vF8 to the listener.
//   fn_1_2713A8  collides two mesh entities: fills the contact list with the
//                triangle pairs closer than the tolerance; a distance of -1
//                (penetration) records the pair and stops. Returns whether both
//                have a tree and the test ran.

#include "rel/havok_island.h"

typedef signed long long s64;

extern "C" {
extern const s32 lbl_1_rodata_1B400;  // 1
extern const s32 lbl_1_rodata_1B404;  // 2
extern const s32 lbl_1_rodata_1B408;  // 3
extern const s32 lbl_1_rodata_1B40C;  // 5
extern const f32 lbl_1_rodata_1A8F0;  // -1.0f
extern const f32 lbl_1_rodata_1A8F8;  // 0.5f
extern const f32 lbl_1_rodata_1A918;  // 0.001f
}

struct KindEvent : Event {
    s32 kind;  // 0x08

    KindEvent(s32 k) {
        vt = lbl_1_data_3CFC;
        kind = k;
    }
    ~KindEvent() { vt = lbl_1_data_3CFC; }
};

struct PairEvent : KindEvent {
    Pair pair;  // 0x0C

    PairEvent(Entity* a, Entity* b) : KindEvent(lbl_1_rodata_1B400) {
        vt = lbl_1_data_36244;
        kind = lbl_1_rodata_1B408;
        pair.a = a;
        pair.b = b;
    }
    ~PairEvent() { vt = lbl_1_data_36244; }
};

struct PairChangeEvent : PairEvent {
    s32 gone;  // 0x14

    PairChangeEvent(Entity* a, Entity* b, s32 g) : PairEvent(a, b) {
        vt = lbl_1_data_36238;
        gone = g;
        kind = lbl_1_rodata_1B40C;
    }
    ~PairChangeEvent() { vt = lbl_1_data_36238; }
};

struct ContactEvent : KindEvent {
    Contact* contact;  // 0x0C
    Pair pair;         // 0x10
    Vec4 pos;          // 0x20
    Vec4 f30;          // 0x30

    ContactEvent(Contact* c, Entity* a, Entity* b, Vec4 p, Vec4 q) : KindEvent(lbl_1_rodata_1B400) {
        vt = lbl_1_data_3D08;
        contact = c;
        pair.a = a;
        pair.b = b;
        pos = p;
        f30 = q;
        kind = lbl_1_rodata_1B404;
    }
    ~ContactEvent() { vt = lbl_1_data_3D08; }
};

struct Listener {
    virtual void v08();
    virtual void notify(KindEvent* ev);  // 0x0C
};

extern "C" {
void fn_1_253D54(Vec<Pair>* v, Pair* first, Pair* last, RangeTag tag);             // assign
void fn_1_2736D4(Vec<Pair>* v, Pair* pos, Pair* first, Pair* last, RangeTag tag);  // insert
void fn_1_2734DC(Pair* first, Pair* last);                                         // sort
void fn_1_2698A4(World* w, Entity* e);
void fn_1_28EE64(Entity* e);                                     // updates mat
void fn_1_2F1884(Mat44* out, const Mat44* m);                    // inverse
void fn_1_2F1F24(Mat44* out, const Mat44* a, const Mat44* b);    // product
void fn_1_27261C(void* treeA, void* treeB, const Mat44* bToA, Vec<Tri*>* as, Vec<Tri*>* bs, f32 margin);
f32 fn_1_2685E4(Contact* out, f32 (*vertsA)[4], Tri* a, f32 (*vertsB)[4], Tri* b, const Mat44* matA,
                const Mat44* matB);
u8 fn_1_26B18C(World* w, Entity* a, Entity* b, Vec4* f10);
}

extern "C" void fn_1_270D60(World* w, Pair* pair) {
    Pair key(pair->a, pair->b);
    Pair* e = w->vB0.end();
    if (findPair(w->vB0.data, e, key) == e) {
        fn_1_2632EC(&w->vB0, e, 1, pair);
    }
}

extern "C" s32 fn_1_270E04(World* w, Entity* e, void* unused, s32 kind) {
    switch (kind) {
    case 1:
        fn_1_2698A4(w, e);
        break;
    }
    return 0;
}

extern "C" void fn_1_270E34(World* w) {
    fn_1_383CC(&w->vE0);
    for (Pair *p = w->vC8.begin(), *e = w->vC8.end(); p != e; p++) {
        if (!p->a->body->active() && !p->b->body->active()) {
            w->vE0.push(*p);
        }
    }
    fn_1_383CC(&w->vC8);
}

// Sort key of a pair: both addresses as signed words, the first one high.
static inline s64 pairKey(const Pair& p) {
    return ((s64)(s32)p.a << 32) + (s32)p.b;
}
static inline bool pairLess(const Pair& x, const Pair& y) {
    return pairKey(y) > pairKey(x);
}

extern "C" void fn_1_270EF8(World* w, Listener* l) {
    RangeTag tag;
    fn_1_2736D4(&w->vC8, w->vC8.end(), w->vE0.begin(), w->vE0.end(), tag);
    fn_1_2734DC(w->vC8.begin(), w->vC8.end());

    Pair* p = w->vC8.begin();
    Pair* pe = w->vC8.end();
    Pair* q = w->vD4.begin();
    Pair* qe = w->vD4.end();
    while (p != pe || q != qe) {
        while (p != pe && (q == qe || pairLess(*p, *q))) {
            PairChangeEvent ev(p->a, p->b, 0);
            l->notify(&ev);
            p++;
        }
        while (q != qe && (p == pe || pairLess(*q, *p))) {
            PairChangeEvent ev(q->a, q->b, 1);
            l->notify(&ev);
            q++;
        }
        while (p != pe && q != qe && p->same(*q)) {
            p++;
            q++;
        }
    }
    if (&w->vD4 != &w->vC8) {
        RangeTag assignTag;
        fn_1_253D54(&w->vD4, w->vC8.begin(), w->vC8.end(), assignTag);
    }
}

extern "C" PairChangeEvent* fn_1_271210(PairChangeEvent* self, s32 flag) {
    if (self != 0) {
        self->vt = lbl_1_data_36238;
        if (self != 0) {
            self->vt = lbl_1_data_36244;
            if (self != 0) {
                self->vt = lbl_1_data_3CFC;
                if (self != 0) {
                    self->vt = lbl_1_data_3CF0;
                }
            }
        }
        if ((short)flag > 0) {
            fn_1_236F64(self, self->f04, 0x10);
        }
    }
    return self;
}

extern "C" void fn_1_271294(World* w, Listener* l) {
    for (Contact *c = w->vF8.begin(), *e = w->vF8.end(); c != e; c++) {
        ContactEvent ev(c, c->pair.a, c->pair.b, c->pos, c->f10);
        l->notify(&ev);
    }
}

extern "C" u8 fn_1_2713A8(World* w, Entity* a, Entity* b, Vec<Pair>* pairs, Vec<Contact>* contacts,
                          f32 tolerance) {
    Contact c;
    c.pair.a = a;
    c.pair.b = b;
    OwnVec<Tri*> as;
    OwnVec<Tri*> bs;
    void* treeA = a->tree;
    void* treeB = b->tree;
    if (treeA == 0 || treeB == 0) {
        return 0;
    }
    fn_1_28EE64(b);
    fn_1_28EE64(a);
    Mat44 bToA;
    Mat44 inv;
    fn_1_2F1884(&inv, &a->mat);
    fn_1_2F1F24(&bToA, &inv, &b->mat);
    fn_1_27261C(treeA, treeB, &bToA, &as, &bs, lbl_1_rodata_1A8F8 * tolerance);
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
    }
    return 1;
}
