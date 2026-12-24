// REL unit .text 0x4E0E8..0x4E2E4 (tu_04e0e8): lazy creation of two
// front-end state objects (fn_1_4E0E8) and the cleanup loop over the item
// list that closes the menu (fn_1_4E1C4).
//
// EQUIVALENT, not matching: behaviour taken from the retail instructions;
// register allocation and scheduling not compared.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct ListNode {
    ListNode* next;   // +0
    ListNode* prev;   // +4
    void* item;       // +8
};

// Item: +4 vtable, +0xC u8 key, +0x10 mask bits (see tu_04e4cc).
struct Item {
    u32 pad0;
    void** vtbl;
    u32 pad8;
    u8 key;
    u8 pad0D[3];
    u32 mask;
};

struct Iter {
    void* container;  // +0
    ListNode* node;   // +4
    s32 mask;         // +8
    u8 key;           // +0xC
};

struct Heap730 { u8 pad[0x54]; void* heap; };

typedef void* (*AllocFn)(void*, u32);

extern "C" {
void* fn_1_136A10(void* heap, s32 flag);
void* fn_1_E4854(void* p, void* alloc);
void* fn_1_10FAA4(void* p, void* alloc);
void fn_1_1B804(void* out, void* container);
void fn_1_4E498(Iter* it, void* pool, s32 mask, u8 type);
void fn_1_60484(void* item);
void fn_1_10DBFC(void);
void fn_1_E2F74(void* obj);
void fn_1_AB324(void* obj);

extern Heap730* lbl_1_bss_730;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_3A794;
extern void* lbl_1_bss_2B3D4;
}

// Calls the allocator object's vtable slot +0x1C with (self, size).
static inline void* allocObj(void* alloc, u32 size) {
    void** vt = *(void***)alloc;
    return ((AllocFn)(*(void**)((u8*)vt + 0x1C)))(alloc, size);
}

extern "C" void fn_1_4E0E8(void) {
    void* a = fn_1_136A10(lbl_1_bss_730->heap, 1);
    if (lbl_1_bss_3AEC0 == 0) {
        void* p = allocObj(a, 0x594);
        lbl_1_bss_3AEC0 = p ? fn_1_E4854(p, a) : 0;
    }

    a = fn_1_136A10(lbl_1_bss_730->heap, 1);
    if (lbl_1_bss_46584 == 0) {
        void* p = allocObj(a, 0x338);
        lbl_1_bss_46584 = p ? fn_1_10FAA4(p, a) : 0;
    }
}

// Iterator over the list in pool: removes (dtor/free) every item that
// passes the filter (mask bits or key), then tears down the two globals.
extern "C" void fn_1_4E1C4(void* pool) {
    Iter it;
    fn_1_4E498(&it, pool, 4, 0xff);
    void* container = it.container;
    ListNode* cur = it.node;
    s32 mask = it.mask;
    u8 key = it.key;
    u32 filter = (u32)mask + 0x10000u;

    ListNode* end;
    for (;;) {
        fn_1_1B804(&end, container);
        if (cur == end) {
            break;
        }
        fn_1_60484(cur->item);
        cur = cur->next;

        // Advance to the next accepted node or to the end.
        for (;;) {
            fn_1_1B804(&end, container);
            if (cur == end) {
                break;
            }
            Item* item = (Item*)cur->item;
            if (filter == 0xFFFF || (mask & item->mask) != 0 || key == item->key) {
                break;
            }
            cur = cur->next;
        }
    }

    fn_1_10DBFC();
    fn_1_E2F74(lbl_1_bss_3A794);
    fn_1_AB324(lbl_1_bss_2B3D4);
}
