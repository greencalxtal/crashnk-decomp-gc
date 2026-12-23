// main_rel unit .text 0x26265C-0x263250 (Havok physics: sort-and-sweep broadphase).
//
// fn_1_26265C re-sorts the active entity list, then sweeps the three sorted
// Elem arrays (min, max, entity) and forwards every overlapping pair to
// fn_1_262DAC. fn_1_262DAC runs the narrow-phase test fn_1_262B38 and inserts
// the ordered pair into the pair vector at +0x44 (de-duplicated through the
// map at +0x50). fn_1_262EAC moves entities between the two active/inactive
// lists by their body flag. fn_1_263020 is the quicksort of Elem arrays.
//
// Equivalent, not byte-matched: the retail sort reads two uninitialised stack
// bytes (sp+0xC, sp+0x8) that are passed on as a flag; they are modelled as 0.
#include "rel/havok_island.h"

typedef unsigned int u32;

struct SapElem {
    f32 min;      // 0x00
    f32 max;      // 0x04
    Entity* obj;  // 0x08
};

// Context passed by pointer to the partition helpers (retail: sp+0x20 / sp+0x18).
struct SortCtx {
    u8 flag;      // 0x00
    SapElem* p;   // 0x04
};

struct SapWorld {
    u8 pad00[0x14];
    f32 tol;                       // 0x14
    u8 pad18[4];
    Vec<Entity*> vA;               // 0x1C: active list (cap, size 0x20, data 0x24)
    Vec<Entity*> vI;               // 0x28: inactive list (size 0x2C, data 0x30)
    u8 pad34[0x10];
    Vec<Pair> v44;                 // 0x44: pair vector
    u32 mapCount;                  // 0x50: map header (lower_bound map)
    void* mapRoot;                 // 0x54: map root; map+4 is the sentinel
    u8 pad58[0x4C];
    u32 f_a4;                      // 0xA4: cleared by fn_1_262EAC
    u32 (*cb)(Entity*, Entity*);   // 0xA8: pair filter, null = accept
    u8 padAC[0x58];
    u32 tbl[32];                   // 0x104: per-layer bit table
    u8 pad184;
    u8 dirty;                      // 0x185
    u8 pad186[0x1A];
    Vec<SapElem> arrA;             // 0x1A0
    Vec<SapElem> arrB;             // 0x1AC
    Vec<SapElem> arrC;             // 0x1B8
};

extern "C" {
void fn_1_2622C4(void* self, void* arr, void* list);
void fn_1_2627F8(void* self, Vec<SapElem>* arr);
void fn_1_263020(SapElem* begin, SapElem* end);
void fn_1_263C48(SapElem* begin, SapElem* end);
void fn_1_263778(SapElem* p1, SapElem* p2, SapElem* pivot);
SapElem* fn_1_263898(SapElem* begin, SapElem* pivot, SortCtx* ctx);
SapElem* fn_1_263A58(SapElem* start, SapElem* end, SortCtx* ctx);
void fn_1_263250(void* out, void* map, u32* key);
u8 fn_1_284CA0(void* shape, const f32* xf, void* pa, void* pb, f32 tol);
void fn_1_28EE64(void* p);
void fn_1_2F1884(Mat44* out, const Mat44* m);
void fn_1_2F1F24(Mat44* out, const Mat44* a, const Mat44* b);
// Re-declared with the header's Body types (the list holds entities).
void fn_1_23A1C8(Vec<Body*>* v, Body** pos, u32 n, Body* const* value);
// Retail: lbl_1_bss_66B2C is the pivot counter, lbl_1_bss_66B30 its init flag.
extern s32 lbl_1_bss_66B2C;
extern u8 lbl_1_bss_66B30;
}

static inline void pushEntity(Vec<Entity*>* v, Entity** pos, Entity** value) {
    fn_1_23A1C8((Vec<Body*>*)v, (Body**)pos, 1, (Body* const*)value);
}

static inline u8* shapeOf(const Entity* e) {
    return *(u8* const*)((const u8*)e + 0x1F0);
}

static inline u32 maskOf(const Entity* e) {
    return *(const u32*)((const u8*)e + 0x54);
}

static inline const f32* aabbOf(const Entity* e) {
    return (const f32*)((const u8*)e + 0x20);  // min xyz at 0x20, max xyz at 0x30
}

static bool aabbOverlap(const Entity* a, const Entity* b) {
    const f32* fa = aabbOf(a);
    const f32* fb = aabbOf(b);
    for (int k = 0; k < 3; k++) {
        if (fa[k] > fb[k + 4]) {
            return false;
        }
        if (fa[k + 4] < fb[k]) {
            return false;
        }
    }
    return true;
}

// 262828: OR of the table entries selected by bits of a, tested against b.
extern "C" u32 fn_1_262828(SapWorld* self, u32 a, u32 b) {
    u32 acc = 0;
    for (int i = 0; i < 32; i++) {
        if (a & (1u << i)) {
            acc |= self->tbl[i];
        }
    }
    return (acc & b) != 0;
}

// 262B38: narrow-phase filter for the pair (a, b). Returns nonzero to accept.
extern "C" u32 fn_1_262B38(SapWorld* self, Entity* a, Entity* b) {
    Body* ba = a->body;
    Body* bb = b->body;
    if (ba == bb) {
        return 0;
    }
    if (!ba->active() && !bb->active()) {
        return 0;
    }
    if (!aabbOverlap(a, b)) {
        return 0;
    }
    if (a->f14 == 0x400 && b->f14 == 0x400) {
        u8* sa = shapeOf(a);
        u8* sb = shapeOf(b);
        if (sa != 0 && sb != 0) {
            fn_1_28EE64(a);
            fn_1_28EE64(b);
            fn_1_28EE64(b);
            fn_1_28EE64(a);
            Mat44 t1, t2, t3, t4, t5;
            fn_1_2F1884(&t1, &a->mat);
            fn_1_2F1F24(&t2, &t1, &b->mat);
            fn_1_2F1884(&t3, (Mat44*)(sa + 0x20));
            fn_1_2F1F24(&t4, &t3, &t2);
            fn_1_2F1F24(&t5, &t4, (Mat44*)(sb + 0x20));
            f32 xf[12];
            for (int i = 0; i < 12; i++) {
                xf[i] = ((f32*)&t5)[i];
            }
            if (fn_1_284CA0(sa, xf, sa + 0x10, sb + 0x10, self->tol)) {
                return 0;
            }
        }
    }
    if (maskOf(a) != 0 && maskOf(b) != 0) {
        if (!fn_1_262828(self, maskOf(a), maskOf(b))) {
            return 0;
        }
    }
    if (self->cb != 0) {
        return self->cb(a, b);
    }
    return 1;
}

// 262DAC: orders the pair, de-duplicates it in the map and appends it to the pair vector.
extern "C" void fn_1_262DAC(SapWorld* self, Entity* a, Entity* b) {
    if (!fn_1_262B38(self, a, b)) {
        return;
    }
    Entity* lo = a;
    Entity* hi = b;
    if (a->f14 < b->f14 || (a->f14 == b->f14 && a->f50 < b->f50)) {
        lo = b;
        hi = a;
    }
    // 64-bit key: hi word = lo + sign(hi), low word = hi (retail addc/adde pair).
    u32 key[2];
    key[0] = (u32)lo + (u32)(((s32)(u32)hi) >> 31);
    key[1] = (u32)hi;
    bool insert = true;
    if (self->mapCount != 0) {
        void* found;
        fn_1_263250(&found, &self->mapCount, key);
        if (found != (void*)&self->mapRoot) {
            insert = false;
        }
    }
    if (insert) {
        self->v44.push(Pair(lo, hi));
    }
}

// 262EAC: moves entities between the active and inactive lists by their body flag.
extern "C" void fn_1_262EAC(SapWorld* self, u8 f1, u8 f2) {
    if (f1) {
        Entity** p = self->vI.data;
        while (p < self->vI.end()) {
            if ((*p)->body->active()) {
                pushEntity(&self->vA, self->vA.end(), p);
                *p = self->vI.data[self->vI.size - 1];
                self->vI.size--;
                self->dirty = 1;
            } else {
                p++;
            }
        }
        self->f_a4 = 0;
    }
    if (f2) {
        Entity** p = self->vA.data;
        while (p < self->vA.end()) {
            if (!(*p)->body->active()) {
                pushEntity(&self->vI, self->vI.end(), p);
                *p = self->vA.data[self->vA.size - 1];
                self->vA.size--;
                self->dirty = 1;
            } else {
                p++;
            }
        }
    }
}

// 263020: quicksort of 12-byte Elem records by min, with median-of-three pivots.
extern "C" void fn_1_263020(SapElem* begin, SapElem* end) {
    u8 flag = 0;  // retail: uninitialised stack byte (sp+0xC), modelled as 0
    for (;;) {
        s32 n = end - begin;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            fn_1_263C48(begin, end);
            return;
        }
        if (lbl_1_bss_66B30 == 0) {
            lbl_1_bss_66B30 = 1;
            lbl_1_bss_66B2C = -4;
        }
        s32 c = lbl_1_bss_66B2C;
        lbl_1_bss_66B2C = c + 1;
        if (c + 1 >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        SapElem* p1 = begin + (n / 4 + c % 5);
        c = lbl_1_bss_66B2C;
        lbl_1_bss_66B2C = c + 1;
        if (c + 1 >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        SapElem* p2 = begin + ((3 * n) / 4 + c % 5);
        SapElem* piv = end - 1;
        fn_1_263778(p1, p2, piv);
        SortCtx cx = {flag, piv};
        SapElem* pos = fn_1_263898(begin, piv, &cx);
        if (pos != begin) {
            if (pos - begin < end - pos) {
                fn_1_263020(begin, pos);
                begin = pos;
            } else {
                fn_1_263020(pos, end);
                end = pos;
            }
            continue;
        }
        SapElem tmp = *begin;
        *begin = *piv;
        *piv = tmp;
        SortCtx cy = {0, begin};
        begin = fn_1_263A58(begin + 1, end, &cy);
    }
}

// 2627F8: sorts one Elem array.
extern "C" void fn_1_2627F8(void* self, Vec<SapElem>* arr) {
    (void)self;
    fn_1_263020(arr->data, arr->end());
}

// 26265C: sort-and-sweep of the three Elem arrays, forwarding overlaps to fn_1_262DAC.
extern "C" void fn_1_26265C(SapWorld* self) {
    fn_1_2622C4(self, &self->arrA, &self->vA);
    fn_1_2627F8(self, &self->arrA);
    if (self->dirty) {
        fn_1_2622C4(self, &self->arrB, &self->vI);
        fn_1_2627F8(self, &self->arrB);
        self->dirty = 0;
    }
    SapElem* pA = self->arrA.data;
    SapElem* endA = self->arrA.end();
    SapElem* pB = self->arrB.data;
    SapElem* endB = self->arrB.end();
    SapElem* pC = self->arrC.data;
    SapElem* endC = self->arrC.end();
    for (; pA != endA; pA++) {
        SapElem* q = pA + 1;
        while (q != endA && pA->max >= q->min) {
            fn_1_262DAC(self, pA->obj, q->obj);
            q++;
        }
        while (pB != endB && pB->max < pA->min) {
            pB++;
        }
        for (q = pB; q != endB && pA->max > q->min; q++) {
            fn_1_262DAC(self, pA->obj, q->obj);
        }
        while (pC != endC && pC->max < pA->min) {
            pC++;
        }
        for (q = pC; q != endC && pA->max > q->min; q++) {
            fn_1_262DAC(self, pA->obj, q->obj);
        }
    }
}
