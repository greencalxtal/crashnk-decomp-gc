// REL unit .text 0x2282AC..0x22879C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Two-phase scene-entry submission. Validates arg0 against the render meta,
// then (when the global byte bss+0x5F8F8 is set) appends the entry's nodes to
// their per-index pools, hands the entry to fn_801362B8 and retires the nodes
// again: a pool keeps a stack count at +8 plus a high-water mark at +0x18
// (lazily initialised to the count, reset to -1 when the count falls back to
// it), and its +0x1C callback runs only when the top of the stack is the node
// being removed. fn_1_2288FC then processes the entry and the same
// append/retire pair runs for the +0x40/+0x38/+0x34 nodes. Names are local
// placeholders: only offsets, slots and call targets are verified from retail.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

extern "C" {
u8 fn_8005A5AC(void* object, void* meta);
void fn_800282F4(void* vec, s32 count, s32 size);
void fn_800F7BCC(void* scene, void* pool, s32 index);
void fn_801362B8(void* a, void* b);
void fn_1_2288FC(void* entry, void* scene);

extern void* lbl_8023F728;
extern char lbl_1_bss_5F8F8;
}

struct Node {
    u8 pad00[8];
    s16 field8;  // +0x08
    s16 fieldA;  // +0x0A
};

struct Pool {
    u8 pad00[8];
    s32 count;                      // +0x08
    s32 capacity;                   // +0x0C
    void** items;                   // +0x10
    u8 pad14[4];
    s32 highWater;                  // +0x18
    void (*callback)(void*, void*);  // +0x1C
};

struct Entry {
    u8 pad00[0x30];
    s32 field30;  // +0x30
    Node* field34;  // +0x34
    Node* field38;  // +0x38
    Node* field3C;  // +0x3C
    Node* field40;  // +0x40
};

static inline Pool* poolFor(char* scene, s32 index) {
    void* base = *(void**)(*(char**)(scene + 0x10) + 0x10);
    return (Pool*)*(void**)((char*)base + index * 4);
}

extern "C" s32 fn_1_2282AC(void* arg0, void* arg1) {
    Entry* entry = (Entry*)arg1;
    void* valid;
    if (arg0 != 0 && fn_8005A5AC(arg0, lbl_8023F728) != 0) {
        valid = arg0;
    } else {
        valid = 0;
    }
    char* scene = *(char**)((char*)valid + 0x34);

    if (lbl_1_bss_5F8F8 != 0) {
        if (entry->field30 != 0) {
            Node* node = entry->field34;
            s32 index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
            Pool* pool = poolFor(scene, index);
            if (pool->highWater < 0) {
                pool->highWater = pool->count;
            }
            s32 n = pool->count;
            if (n < pool->capacity) {
                pool->count = n + 1;
            } else {
                fn_800282F4(pool, n + 1, 4);
            }
            pool->items[n] = node;
            fn_800F7BCC(scene, pool, index);
        }
        fn_801362B8(arg0, arg1);
        if (entry->field30 != 0) {
            Node* node = entry->field34;
            s32 index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
            Pool* pool = poolFor(scene, index);
            if (pool->count > 0) {
                void* item = pool->items[pool->count - 1];
                if (pool->callback != 0 && item == node) {
                    pool->callback(item, *(void**)(scene + 0x30));
                }
            }
            pool->count--;
            if (pool->count == pool->highWater) {
                pool->highWater = -1;
            }
            fn_800F7BCC(scene, pool, index);
        }
    }

    fn_1_2288FC(entry, valid);

    Node* node = entry->field40;
    s32 index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
    Pool* pool = poolFor(scene, index);
    s32 n = pool->count;
    if (n < pool->capacity) {
        pool->count = n + 1;
    } else {
        fn_800282F4(pool, n + 1, 4);
    }
    pool->items[n] = node;
    fn_800F7BCC(scene, pool, index);

    node = entry->field38;
    index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
    pool = poolFor(scene, index);
    n = pool->count;
    if (n < pool->capacity) {
        pool->count = n + 1;
    } else {
        fn_800282F4(pool, n + 1, 4);
    }
    pool->items[n] = node;
    fn_800F7BCC(scene, pool, index);

    if (entry->field30 != 0) {
        node = entry->field34;
        index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
        pool = poolFor(scene, index);
        if (pool->highWater < 0) {
            pool->highWater = pool->count;
        }
        n = pool->count;
        if (n < pool->capacity) {
            pool->count = n + 1;
        } else {
            fn_800282F4(pool, n + 1, 4);
        }
        pool->items[n] = node;
        fn_800F7BCC(scene, pool, index);
    }

    fn_801362B8(arg0, arg1);

    if (entry->field30 != 0) {
        node = entry->field34;
        index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
        pool = poolFor(scene, index);
        if (pool->callback != 0) {
            void* item = pool->items[pool->count - 1];
            if (item == node) {
                pool->callback(item, *(void**)(scene + 0x30));
            }
        }
        pool->count--;
        if (pool->count == pool->highWater) {
            pool->highWater = -1;
        }
        fn_800F7BCC(scene, pool, index);
    }

    node = entry->field38;
    index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
    pool = poolFor(scene, index);
    if (pool->callback != 0) {
        void* item = pool->items[pool->count - 1];
        if (item == node) {
            pool->callback(item, *(void**)(scene + 0x30));
        }
    }
    pool->count--;
    if (pool->count == pool->highWater) {
        pool->highWater = -1;
    }
    fn_800F7BCC(scene, pool, index);

    node = entry->field40;
    index = node->fieldA + *(s32*)(scene + 0x44 + node->field8 * 4);
    pool = poolFor(scene, index);
    if (pool->callback != 0) {
        void* item = pool->items[pool->count - 1];
        if (item == node) {
            pool->callback(item, *(void**)(scene + 0x30));
        }
    }
    pool->count--;
    if (pool->count == pool->highWater) {
        pool->highWater = -1;
    }
    fn_800F7BCC(scene, pool, index);

    return 0;
}
