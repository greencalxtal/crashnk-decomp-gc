// main_rel unit .text 0x2B67B0-0x2B7488 (Havok-side tree builder, split step
// and SAH-like plane search). Field names are local: only offsets are verified.
#include "dolphin/types.h"

struct HkElem {
    f32 n[3];      // 0x00: split direction
    u8 pad0c[4];
    f32 v10;       // 0x10
    s32 axis;      // 0x14: axis index skipped by the longest-axis search
};

struct SortEntry {
    s32 w0;        // 0x00
    u32 w1;        // 0x04
    f32 lo;        // 0x08
    f32 hi;        // 0x0C
};

struct HkRange {
    f32 lo;
    f32 hi;
};

struct HkTreeNode {
    u8 pad00[0xC];
    HkRange axis[3];  // 0x0C
    u8 pad24[0xB8 - 0x24];
    HkElem* split;    // 0xB8
    f32 planeLo;      // 0xBC
    f32 planeHi;      // 0xC0
    f32 cost;         // 0xC4
    u32 out[1];       // 0xC8
};

struct HkEntries {
    SortEntry* list;  // 0x0
    s32 count;        // 0x4
    s32 extra;        // 0x8
};

struct HkCfg {
    u32 pad0;
    u32 pad4;
    s32 maxStack;     // 0x08
    s32 window;       // 0x0C
    s32 windowed;     // 0x10
};

struct HkItem {
    u8 pad00[0xC];
    f32 key;          // 0x0C
};

struct HkScratch {
    s32 size;         // 0x0
    s32 cap;          // 0x4
    HkItem** data;    // 0x8
    HkItem* popped;   // 0xC
};

struct HkSplitSelf {
    u32 pad00;
    HkCfg* cfg;         // 0x04
    HkScratch* scratch; // 0x08
    u8 pad0c[0x10];
    void* cost;         // 0x1C: cost object (vtable slots 3, 4, 6)
    u32 unk20;
    void* src;          // 0x24: callback object (slots 5, 7)
    u32 unk28;
    s32 n2C;
    u8* base30;         // 0x30: 0x20-byte elements
    s32 bits;           // 0x34
};

struct HkCtx {
    s32 depth;        // 0x00
    s32 bits;         // 0x04
    f32 lo;           // 0x08
    f32 hi;           // 0x0C
    f32 invRange;     // 0x10
    s32 index;        // 0x14
    s32 count;        // 0x18
    f32 invCount;     // 0x1C
    f32 key;          // 0x20
    HkElem* elem;     // 0x24
    s32 minW;         // 0x28
    s32 maxW;         // 0x2C
    s32 splitPos;     // 0x30
    s32 rightCount;   // 0x34
    f32 itemKey;      // 0x38
};

extern "C" {
extern const f32 lbl_1_rodata_1C408; // 0.0f
extern const f32 lbl_1_rodata_1C418; // 0.5f
extern const f32 lbl_1_rodata_1C428; // 1.0f
extern const f32 lbl_1_rodata_1C42C; // 0.001f
extern const f32 lbl_1_rodata_1C430; // 1.0e7f
}

typedef void (*HkSlotFn)(void);
#define VSLOT(obj, idx) (((HkSlotFn*)(*(void**)(obj)))[idx])

extern "C" void fn_1_2B620C(SortEntry* list, s32 count);
extern "C" void fn_1_2B6C10(HkSplitSelf* self, SortEntry** a, SortEntry** b, SortEntry** c, SortEntry** d,
                            SortEntry** e, SortEntry** f, HkTreeNode* node);
extern "C" void fn_1_2B7228(HkSplitSelf* self, s32 i, HkTreeNode* node, s32* cur, HkCtx* ctx, HkEntries* ents);

// Splits the entries against the node's two planes into a left and a right set
// (straddling entries are clipped into both).
extern "C" void fn_1_2B67B0(HkSplitSelf* self, HkEntries* ents, HkTreeNode* node, s32 depth, HkEntries* outL,
                            HkEntries* outR) {
    s32 extra = ents->extra;
    SortEntry* list = ents->list;
    SortEntry* cur = list;
    SortEntry* end = list + ents->count;
    SortEntry* top = list + (ents->count + ents->extra);
    SortEntry* mid = top;

    while (cur < end) {
        s32 cls = 0;
        if (cur->lo < node->planeLo) {
            if (cur->hi <= node->planeHi) {
                cls = 1;
            } else {
                cls = 3;
            }
        } else if (cur->hi > node->planeHi) {
            cls = 2;
        }
        if (cls == 1) {
            cur++;
        } else if (cls == 2) {
            top--;
            end--;
            if (cur != top) {
                SortEntry tmp = *end;
                *top = *cur;
                *cur = tmp;
            }
        } else if (cls == 3) {
            top--;
            f32 half = lbl_1_rodata_1C418 * (node->planeLo + node->planeHi);
            HkElem* split = node->split;
            ((void (*)(void*, SortEntry*, HkElem*, s32, SortEntry*, f32))VSLOT(self->src, 7))(
                self->src, cur, split, depth, top, half);
            extra--;
            f32 neg[3];
            neg[0] = -split->n[0];
            neg[1] = -split->n[1];
            neg[2] = -split->n[2];
            ((void (*)(void*, SortEntry*, f32*, s32, SortEntry*, f32))VSLOT(self->src, 7))(
                self->src, cur, neg, depth, cur, -half);
            cur++;
        } else {
            top--;
            mid--;
            end--;
            SortEntry tmpCur = *cur;
            SortEntry tmpEnd = *end;
            *top = *mid;
            *mid = tmpCur;
            if (cur != end) {
                *cur = tmpEnd;
            }
        }
    }

    SortEntry* a = ents->list;
    SortEntry* b = cur;
    SortEntry* c = top;
    SortEntry* d = mid;
    SortEntry* e = mid;
    SortEntry* f = ents->list + (ents->count + ents->extra);
    fn_1_2B6C10(self, &a, &b, &c, &d, &e, &f, node);

    outL->count = b - a;
    outL->extra = (s32)((f32)outL->count * (f32)extra / (f32)ents->count);
    outR->count = d - c;
    outR->extra = extra - outL->extra;
    outL->list = a;
    outR->list = b + outL->extra;
    if (outR->extra != 0) {
        SortEntry* dst = outR->list;
        while (c < d) {
            *dst = *c;
            dst++;
            c++;
        }
    }
}

// Sorts the unassigned entries [*e, *f) by the longest other axis and deals them
// to the left (*b) and right (*d) sets, keeping the sets balanced.
extern "C" void fn_1_2B6C10(HkSplitSelf* self, SortEntry** a, SortEntry** b, SortEntry** c, SortEntry** d,
                            SortEntry** e, SortEntry** f, HkTreeNode* node) {
    f32 best = lbl_1_rodata_1C408;
    HkElem* split = node->split;
    s32 idx = 0;
    for (s32 k = 0; k < 3; k++) {
        if (k != split->axis) {
            f32 len = node->axis[k].hi - node->axis[k].lo;
            if (len > best) {
                best = len;
                idx = k;
            }
        }
    }

    u32 out0;
    u32 out1;
    s32 count = *f - *e;
    ((void (*)(void*, void*, SortEntry*, s32, void*, void*))VSLOT(self->src, 5))(
        self->src, self->base30 + idx * 0x20, *e, count, &out0, &out1);
    fn_1_2B620C(*e, count);

    u8 left = (*b - *a) < (*d - *c);
    while (*e < *f) {
        s32 nl = *b - *a;
        s32 nr = *d - *c;
        if (left) {
            nr *= 4;
        }
        if (!left) {
            nl *= 4;
        }
        if (nl < nr) {
            SortEntry last = (*f)[-1];
            left = 1;
            (*f)[-1] = **e;
            SortEntry first = **c;
            **b = last;
            **e = first;
            (*b)++;
            (*c)++;
            (*e)++;
            (*d)++;
        } else {
            (*d)++;
            left = 0;
            (*e)++;
        }
    }
}

// For every entry, pops the stack of items ended before it and evaluates split
// positions against the items still open.
extern "C" void fn_1_2B6EC0(HkSplitSelf* self, HkTreeNode* node, HkElem* elem, HkEntries* ents, HkRange* slot,
                            s32 depth) {
    s32 cur = 0;
    HkCtx ctx;
    ctx.depth = depth;
    ctx.bits = self->bits;
    ctx.lo = slot->lo;
    ctx.hi = slot->hi;
    ctx.count = ents->count;
    ctx.invCount = lbl_1_rodata_1C428 / (f32)ents->count;
    f32 range = slot->hi - slot->lo;
    if (range < lbl_1_rodata_1C42C) {
        ctx.invRange = lbl_1_rodata_1C428;
    } else {
        ctx.invRange = lbl_1_rodata_1C428 / range;
    }
    ctx.elem = elem;
    ctx.minW = 0x7FFFFFFF;
    ctx.maxW = 0x80000001;

    s32 limit = ents->extra;
    if (limit > self->cfg->maxStack) {
        limit = self->cfg->maxStack;
    }
    SortEntry* list = ents->list;
    s32 n = ents->count;

    for (s32 i = 0; i < n; i++) {
        ctx.index = i;
        ctx.key = list[i].lo;
        s32 w = list[i].w0;
        if (w < ctx.minW) {
            ctx.minW = w;
        }
        if (w > ctx.maxW) {
            ctx.maxW = w;
        }
        HkScratch* st = self->scratch;
        f32 key = ctx.key;
        for (s32 j = st->size - 1; j >= 0 && st->data[j] != 0 && st->data[j]->key < key; j--) {
            st->popped = st->data[j];
            st->data[j] = 0;
            st->size--;
        }
        st = self->scratch;
        for (s32 j = st->size - 1; j > limit; j--) {
            st->popped = st->data[j];
            st->data[j] = 0;
            st->size--;
        }
        fn_1_2B7228(self, i, node, &cur, &ctx, ents);
    }

    HkScratch* st = self->scratch;
    for (s32 j = st->size - 1; j > 0; j--) {
        st->data[j] = 0;
    }
    st->popped = 0;
    st->size = 0;
}

// Evaluates the split cost for the open items around position *cur, records the
// cheapest split in the node, then inserts entry i into the stack (sorted by key).
extern "C" void fn_1_2B7228(HkSplitSelf* self, s32 i, HkTreeNode* node, s32* cur, HkCtx* ctx, HkEntries* ents) {
    void* cost = self->cost;
    s32 half = self->cfg->window >> 1;
    s32 windowed = self->cfg->windowed;
    f32 base = ((f32 (*)(void*, HkCtx*))VSLOT(cost, 3))(cost, ctx);
    f32 best = lbl_1_rodata_1C430;
    HkScratch* st = self->scratch;
    s32 size = st->size;
    s32 j = 0;
    s32 lo = 0;
    s32 run = 0;

    if (size == 0) {
        if (st->popped != 0) {
            ctx->itemKey = st->popped->key;
            run = 1;
        }
    } else if (!(base > node->cost)) {
        s32 hi = size;
        if (windowed > 0) {
            hi = *cur + half;
            if (hi > size) {
                hi = size;
            }
            lo = *cur - half;
            if (lo < 0) {
                lo = 0;
            }
        }
        j = hi - 1;
        run = 2;
    }

    if (run != 0) {
        while (j >= lo) {
            if (run == 2) {
                HkScratch* s = self->scratch;
                HkItem* p = 0;
                if (j <= s->size) {
                    p = s->data[j];
                }
                ctx->itemKey = p->key;
            }
            ctx->splitPos = j;
            ctx->rightCount = j + (ents->count - i);
            f32 sum = base + ((f32 (*)(void*, HkCtx*))VSLOT(cost, 4))(cost, ctx);
            if (sum < best) {
                *cur = j;
                best = sum;
                if (sum < node->cost) {
                    node->cost = sum;
                    s32 l2 = j - half;
                    node->split = ctx->elem;
                    node->planeLo = ctx->key;
                    node->planeHi = ctx->itemKey;
                    if (l2 < lo) {
                        lo = l2;
                        if (lo < 0) {
                            lo = 0;
                        }
                    }
                    ((void (*)(void*, HkCtx*, void*))VSLOT(cost, 6))(cost, ctx, node->out);
                }
            }
            j--;
        }
        *cur -= 1;
    }

    st = self->scratch;
    HkItem* e = (HkItem*)(ents->list + i);
    s32 k = st->size - 1;
    while (k >= 0 && st->data[k] != 0 && st->data[k]->key < e->key) {
        st->data[k + 1] = st->data[k];
        k--;
    }
    st->data[k + 1] = e;
    st->size++;
}
