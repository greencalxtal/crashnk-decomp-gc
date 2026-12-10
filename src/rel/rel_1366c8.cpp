// REL unit .text 0x1366C8..0x136A8C (memory pool array).
//
// The pool array singleton (lbl_1_bss_48BA0) is created once from an
// allocator: a small header (pool + count), then one block holding the
// object pointers and their kind selectors. The rest of the original TU
// stays in auto/tu_136568.cpp (before) and auto/tu_136a8c.cpp (after).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

// Virtual objects of the pool subsystem. mwcc's vtable has two header words,
// so the slot at vtable offset O is the virtual declared at index (O - 8) / 4.
struct VObj {
    virtual void v0();
    virtual void v1();                  // 0x0C
    virtual void v2();
    virtual void v3(void* p, u32 a, s32 b); // 0x14
    virtual void v4();
    virtual void* alloc(u32 size);      // 0x1C
    virtual void* v6(u32 a, u32 b);     // 0x20
    virtual void* v7(u32 a, u32 b);     // 0x24
    virtual void v8();
    virtual void v9(void* p);           // 0x2C
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();                // 0x50
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();                // 0x60
};

struct PoolArray {
    VObj* owner;        // 0x00
    VObj* field04;      // 0x04
    s32 count;          // 0x08
    VObj** items;       // 0x0C
    s32* kinds;         // 0x10
};

struct PoolNode {
    VObj* field00;      // 0x00
    VObj* field04;      // 0x04
    s32 field08;        // 0x08
};

struct PoolEntry {
    s32 kind;           // 0x00
    u32 field04;        // 0x04
    u32 field08;        // 0x08
    s32 field0C;        // 0x0C
};

extern "C" {
extern PoolArray* lbl_1_bss_48BA0;
extern s32 lbl_1_bss_48BA4;
extern VObj* lbl_1_bss_48BA8;

PoolArray* fn_1_1366C8(VObj* allocator, s32 count);
void fn_1_1367F4(PoolArray* pool, s32 flag);
u8 fn_1_1368C4(PoolArray* pool, PoolEntry* entry, VObj* obj);
void fn_1_136A00(PoolArray* pool, s32 index, s32 value);
VObj* fn_1_136A10(PoolArray* pool, s32 index);
PoolNode* fn_1_136A20(PoolNode* node, VObj* a, s32 count);
void fn_1_136A30(VObj* (*fn)(u32, u32), u32 a, u32 b);
VObj* fn_1_13717C(VObj* obj);
VObj* fn_1_1380C0(VObj* obj);
}

extern "C" {

PoolArray* fn_1_1366C8(VObj* allocator, s32 count) {
    if (++lbl_1_bss_48BA4 == 1) {
        PoolNode* node = (PoolNode*)allocator->alloc(0x14);
        if (node != 0) {
            node = fn_1_136A20(node, allocator, count);
        }
        lbl_1_bss_48BA0 = (PoolArray*)node;
        lbl_1_bss_48BA0->items = (VObj**)allocator->alloc(count * 8);
        lbl_1_bss_48BA0->kinds = (s32*)((u8*)lbl_1_bss_48BA0->items + count * 4);
        if (lbl_1_bss_48BA0->items == 0) {
            fn_1_1367F4(lbl_1_bss_48BA0, 1);
        }
        for (s32 i = 0; i < lbl_1_bss_48BA0->count; i++) {
            lbl_1_bss_48BA0->items[i] = 0;
            lbl_1_bss_48BA0->kinds[i] = 0;
        }
    }
    return lbl_1_bss_48BA0;
}

void fn_1_1367F4(PoolArray* pool, s32 flag) {
    if (--lbl_1_bss_48BA4 == 0) {
        for (s32 i = 0; i < pool->count; i++) {
            if (pool->items[i] != 0) {
                pool->items[i]->v1();
            }
        }
        if (pool->items != 0) {
            pool->owner->v9(pool->items);
            pool->items = 0;
        }
        pool->owner->v9(pool);
        lbl_1_bss_48BA0 = 0;
    }
}

u8 fn_1_1368C4(PoolArray* pool, PoolEntry* entry, VObj* o) {
    if (o == 0) {
        o = pool->field04;
    }
    for (s32 index = entry->kind; index != -1; index = (++entry)->kind) {
        if (pool->items[index] == 0) {
            switch (pool->kinds[index]) {
            case 1:
                pool->items[index] = fn_1_13717C(o);
                break;
            case 2:
                pool->items[index] = fn_1_1380C0(o);
                break;
            }
        }
        if (entry->field0C != 0) {
            void* p = o->v7(entry->field0C, entry->field04);
            pool->items[index]->v3(p, entry->field04, 1);
        } else {
            void* p = o->v6(entry->field04, entry->field08);
            pool->items[index]->v3(p, entry->field04, 1);
        }
    }
    return 1;
}

void fn_1_136A00(PoolArray* pool, s32 index, s32 value) {
    pool->kinds[index] = value;
}

VObj* fn_1_136A10(PoolArray* pool, s32 index) {
    return pool->items[index];
}

PoolNode* fn_1_136A20(PoolNode* node, VObj* a, s32 count) {
    node->field00 = a;
    node->field04 = a;
    node->field08 = count;
    return node;
}

}
