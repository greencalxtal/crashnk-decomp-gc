#include "dolphin/types.h"

// Havok-side tree builder (main_rel .text 0x2B5800-0x2B620C). fn_1_2B5800 seeds
// two node pools (0xF8-byte nodes for inner nodes, 0xBC-byte nodes for leaves)
// and calls the recursive builder fn_1_2B5B5C over an entry list of 16-byte
// items. Callbacks (vtable slots of the objects at self+0x20 and self+0x24) give
// the child slots and the key counts.

extern "C" f32 lbl_1_rodata_1C3D0; // 0.0f
extern "C" f32 lbl_1_rodata_1C400; // thrA of inner nodes
extern "C" f32 lbl_1_rodata_1C404; // thrB of inner nodes

extern "C" void* fn_1_236CD0(u32 size, int align);
extern "C" void fn_1_236D24(void* p);
extern "C" void fn_1_2B620C(u32* list, s32 count);
extern "C" void fn_1_2B6588(void* self, void* parent, s32* idx, f32* dist);
extern "C" void fn_1_2B67B0(void* self, void* ents, void* node, s32 depth, void* outL, void* outR);
extern "C" void fn_1_2B6EC0(void* self, void* node, void* elem, void* ents, void* slot, s32 depth);

struct HkCfg {
    u32 pad0;
    u32 pad4;
    s32 n8;
};

struct HkPool {
    u32* list0;  // 0x0: entry list head, copied into HkEntries
    u8* baseA;   // 0x4: 0xF8-byte inner-node pool
    u8* baseB;   // 0x8: 0xBC-byte leaf pool
};

struct HkEntries {
    u32* list;   // 0x0
    s32 count;   // 0x4: count == 1 builds a leaf
    s32 extra;   // 0x8
};

struct HkScratch {
    u32 zero0;   // 0x0
    s32 n;       // 0x4
    void* buf;   // 0x8
    u32 zero1;   // 0xC
};

struct HkTreeNode {
    HkTreeNode* next;   // 0x00: free-list link, then parent
    u8 leaf;            // 0x04
    u8 pad05[3];
    s32 count;          // 0x08
    u32 slot[6];        // 0x0C..0x20: three (u32, u32) child slots
    u32 keyMin;         // 0x24
    u32 keyMax;         // 0x28
    s32 maxN;           // 0x2C
    u32 valMin;         // 0x30
    u32 valMax;         // 0x34
    u32 vals[32];       // 0x38..0xB4
    u32* list;          // 0xB8 (leaves only)
    f32 thrB;           // 0xBC
    u8 pad_c0[4];       // 0xC0
    f32 thrA;           // 0xC4
    u8 pad_c8[0x24];    // 0xC8..0xEC
    HkTreeNode* childA; // 0xEC
    HkTreeNode* childB; // 0xF0
    s32 childCount;     // 0xF4
};

struct HkTreeBuild {
    u32 unk00;
    HkCfg* cfg;         // 0x04
    HkScratch* scratch; // 0x08
    HkTreeNode* headA;  // 0x0C
    s32 countA;         // 0x10
    HkTreeNode* headB;  // 0x14
    s32 countB;         // 0x18
    s32 entries2;       // 0x1C
    void* ref;          // 0x20
    void* src;          // 0x24: callback object (vtable slots 5, 6, 8)
    HkTreeNode* root;   // 0x28
    s32 n2C;            // 0x2C: element count of base30
    u8* base30;         // 0x30: 0x20-byte elements
    s32 bits;           // 0x34
};

struct HkElem {
    u8 pad00[0x10];
    f32 v10;
    u8 pad14[0xC];
};

typedef s32 (*HkFnS32)(void* self);
typedef void* (*HkFnPtr)(void* self);
typedef void (*HkSlotFn)(void);

#define VSLOT(obj, idx) (((HkSlotFn*)(*(void**)(obj)))[idx])

static void tree_refill(HkTreeBuild* self) {
    void* ref = self->ref;
    ((void (*)(void*, void*, void*, s32))VSLOT(ref, 5))(ref, self->root, self, 0x800);
}

// Scans the entries: min/max of the first word, the max callback count and
// the min/max of the keys each callback returns.
static void tree_scan(HkTreeBuild* self, HkTreeNode* node, HkEntries* ents) {
    u8* p = (u8*)ents->list;
    u32 lo = *(u32*)p;
    u32 hi = lo;
    u32 keys[8]; // shortcut: callback writes at most 8 keys, retail frame not checked
    for (s32 i = 0; i < ents->count; i++, p += 0x10) {
        u32 w = *(u32*)p;
        if (w > hi) {
            hi = w;
        }
        if (w < lo) {
            lo = w;
        }
        s32 n = ((s32 (*)(void*, void*, u32*))VSLOT(self->src, 8))(self->src, p, keys);
        if (n > node->maxN) {
            node->maxN = n;
        }
        for (s32 k = 0; k < n; k++) {
            if (keys[k] < node->valMin) {
                node->valMin = keys[k];
            }
            if (keys[k] > node->valMax) {
                node->valMax = keys[k];
            }
        }
    }
    node->keyMin = lo;
    node->keyMax = hi;
}

static void tree_zero_vals(HkTreeNode* node) {
    node->vals[0] = 0;
    node->vals[1] = 0;
    node->vals[2] = 0;
    node->vals[3] = 0;
    node->vals[4] = 0;
    node->vals[5] = 0;
    node->vals[6] = 0;
    node->vals[7] = 0;
    node->vals[8] = 0;
    node->vals[9] = 0;
    node->vals[10] = 0;
    node->vals[11] = 0;
    node->vals[12] = 0;
    node->vals[13] = 0;
    node->vals[14] = 0;
    node->vals[15] = 0;
    node->vals[16] = 0;
    node->vals[17] = 0;
    node->vals[18] = 0;
    node->vals[19] = 0;
    node->vals[20] = 0;
    node->vals[21] = 0;
    node->vals[22] = 0;
    node->vals[23] = 0;
    node->vals[24] = 0;
    node->vals[25] = 0;
    node->vals[26] = 0;
    node->vals[27] = 0;
    node->vals[28] = 0;
    node->vals[29] = 0;
    node->vals[30] = 0;
    node->vals[31] = 0;
}

static void tree_init_ranges(HkTreeNode* node) {
    node->maxN = 0;
    node->valMin = 0xFFFFFFFF;
    node->valMax = 0;
}

extern "C" s32 fn_1_2B5B00(HkTreeBuild* self) {
    return self->countA + self->countB;
}

// Returns a leaf or inner node to its pool (leaf flag selects the 0xBC pool).
extern "C" void fn_1_2B5B10(HkTreeBuild* self, HkTreeNode* node) {
    if (node == 0) {
        return;
    }
    if (node->leaf != 0) {
        node->next = self->headB;
        self->headB = node;
        self->countB++;
        return;
    }
    node->next = self->headA;
    self->headA = node;
    self->countA++;
}

// Recursive builder: count == 1 builds a leaf from the B pool, otherwise an inner
// node from the A pool with three split candidates and two children.
extern "C" HkTreeNode* fn_1_2B5B5C(HkTreeBuild* self, HkTreeNode* parent, HkEntries* ents, s32 isRight, s32 depth) {
    HkTreeNode* node;
    void* last = 0;
    s32 leafPath = ents->count == 1;

    if (leafPath) {
        if (self->countB == 0) {
            tree_refill(self);
        }
        node = self->headB;
        self->headB = node->next;
        self->countB--;
        tree_zero_vals(node);
        node->leaf = 1;
        node->next = parent;
        node->list = ents->list;
        tree_init_ranges(node);
        tree_scan(self, node, ents);
        node->count = ents->count;
        for (s32 i = 0; i < 3; i++) {
            u8* base = self->base30 + i * 0x20;
            ((void (*)(void*, void*, u32*, s32, void*, void*))VSLOT(self->src, 6))(
                self->src, base, ents->list, ents->count, &node->slot[2 * i], &node->slot[2 * i + 1]);
        }
        return node;
    }

    if (self->countA == 0) {
        tree_refill(self);
    }
    node = self->headA;
    self->headA = node->next;
    self->countA--;
    tree_zero_vals(node);
    node->leaf = 0;
    node->next = parent;
    node->thrA = lbl_1_rodata_1C400;
    node->thrB = lbl_1_rodata_1C404;
    node->childA = 0;
    node->childB = 0;
    node->childCount = ents->count;
    if (parent != 0) {
        if (isRight == 0) {
            parent->childA = node;
        } else {
            parent->childB = node;
        }
        for (s32 i = 0; i < 6; i++) {
            node->slot[i] = parent->slot[i];
        }
    } else {
        self->root = node;
    }

    s32 idx[3];
    f32 dist[3];
    fn_1_2B6588(self, parent, idx, dist);

    s32 i = 0;
    for (; i < 3; i++) {
        HkElem* e = (HkElem*)(self->base30 + idx[i] * 0x20);
        if (e->v10 + dist[i] > node->thrA) {
            break;
        }
        u8* slot = (u8*)node + idx[i] * 8 + 0xC;
        ((void (*)(void*, void*, u32*, s32, void*, void*))VSLOT(self->src, 5))(
            self->src, e, ents->list, ents->count, slot, slot + 4);
        fn_1_2B620C(ents->list, ents->count);
        fn_1_2B6EC0(self, node, e, ents, slot, depth);
        last = e;
    }
    for (; i < 3; i++) {
        HkElem* e = (HkElem*)(self->base30 + idx[i] * 0x20);
        u8* slot = (u8*)node + idx[i] * 8 + 0xC;
        ((void (*)(void*, void*, u32*, s32, void*, void*))VSLOT(self->src, 6))(
            self->src, e, ents->list, ents->count, slot, slot + 4);
    }

    // fn_1_2B6EC0 reads slot[0] and slot[1] as consecutive floats: one array.
    u32 l18[2]; // outputs of the call below; retail does not initialise them
    for (s32 j = 3; j < self->n2C; j++) {
        HkElem* e = (HkElem*)(self->base30 + j * 0x20);
        if (e->v10 > node->thrA) {
            break;
        }
        ((void (*)(void*, void*, u32*, s32, void*, void*))VSLOT(self->src, 5))(
            self->src, e, ents->list, ents->count, &l18[0], &l18[1]);
        fn_1_2B620C(ents->list, ents->count);
        last = e;
        fn_1_2B6EC0(self, node, e, ents, l18, depth);
    }

    tree_init_ranges(node);
    tree_scan(self, node, ents);
    node->count = ents->count;
    if (last != (void*)node->list) {
        u32 l14 = 0;
        u32 l10 = 0;
        ((void (*)(void*, void*, u32*, s32, void*, void*))VSLOT(self->src, 5))(
            self->src, node->list, ents->list, ents->count, &l14, &l10);
    }

    HkEntries left;
    HkEntries right;
    fn_1_2B67B0(self, ents, node, depth, &left, &right);
    node->childB = fn_1_2B5B5C(self, node, &right, 1, depth + 1);
    node->childA = fn_1_2B5B5C(self, node, &left, 0, depth + 1);
    return node;
}

// Builds the entry list (count from src, key base from the pool) and the tree.
extern "C" HkTreeNode* fn_1_2B5800(HkTreeBuild* self, void* src, s32 entries2, void* ref, HkCfg* cfg, HkPool* pool) {
    self->cfg = cfg;
    self->src = src;
    self->entries2 = entries2;
    self->ref = ref;

    HkEntries ents;
    ents.count = ((HkFnS32)VSLOT(src, 3))(src);
    ents.list = pool->list0;
    ents.extra = cfg->pad4;

    s32 v = ents.count;
    self->bits = 0;
    while (v != 0) {
        v = v >> 1;
        self->bits++;
    }

    self->headA = 0;
    self->countA = 0;
    HkTreeNode* p = (HkTreeNode*)pool->baseA;
    for (s32 i = 0; i < 0x200; i++) {
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
        p->next = self->headA;
        self->headA = p;
        self->countA++;
        p = (HkTreeNode*)((u8*)p + 248);
    }

    self->headB = 0;
    self->countB = 0;
    p = (HkTreeNode*)pool->baseB;
    for (s32 i = 0; i < 0x200; i++) {
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
        p->next = self->headB;
        self->headB = p;
        self->countB++;
        p = (HkTreeNode*)((u8*)p + 188);
    }

    self->n2C = ((HkFnS32)VSLOT(ref, 3))(ref);
    self->base30 = (u8*)((HkFnPtr)VSLOT(ref, 4))(ref);

    s32 n = cfg->n8 + 2;
    void* buf = fn_1_236CD0(n * 4, 0x16);
    HkScratch scratch;
    scratch.zero0 = 0;
    scratch.n = n;
    scratch.buf = buf;
    scratch.zero1 = 0;
    self->scratch = &scratch;

    HkTreeNode* result = fn_1_2B5B5C(self, 0, &ents, 0, 0);

    self->scratch = 0;
    fn_1_236D24(buf);
    return result;
}
