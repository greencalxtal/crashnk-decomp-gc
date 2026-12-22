// REL unit .text 0x4E4CC..0x4ED10 (tu_04e4cc): front-end object list
// iterator, a state-object factory and the per-frame update of the owner.
//
// Offsets are from the disassembly. The iterator is a 0x10-byte value:
//   +0 container, +4 current node, +8 mask (0xFFFF0000 = no filter), +0xC key.
// A node is a list link: +0 next, +8 item. An item has +4 vtable, +0xC u8 key,
// +0x10 mask bits. fn_1_4E4CC positions the iterator on the first node that
// passes the filter.
//
// EQUIVALENT, not matching: behaviour taken from the retail instructions;
// register allocation/scheduling not compared.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Item;

struct ListNode {
    ListNode* next;
    u32 pad4;
    Item* item;
};

struct Item {
    u32 pad0;
    void** vtbl;   // +4
    u32 pad8;
    u8 key;        // +0xC
    u8 pad0D[3];
    u32 mask;      // +0x10
};

struct Iter {
    void* container;  // +0
    ListNode* node;   // +4
    s32 mask;         // +8
    u8 key;           // +0xC
};

// Allocator object: vtable at +0, allocate(self, size) at vtable +0x1C.
struct Alloc {
    void** vtbl;
};
typedef void* (*AllocFn)(Alloc*, u32);

struct StateObj {
    Alloc* alloc;     // +0
    const void* vt;   // +4
    u8 kind;          // +8
    u8 pad9[3];
    u32 pad_c;        // +0xC
};

struct Game28B0 { u8 pad[0x180]; s32 mode; };
struct Sub84C0 { u8 pad[0x40]; s32 v; };
struct Cfg84C0 { u8 pad[0x10]; Sub84C0* sub; };
struct Heap730 { u8 pad[0x54]; void* heap; };

extern "C" {
void fn_1_4E088(ListNode** out, void* container);
void fn_1_1B804(ListNode** out, void* container);
void fn_1_52128(void* obj);
Alloc* fn_1_136A10(void* heap, s32 flag);
void* fn_1_31D00(void*, Alloc*);
void* fn_1_341A8(void*, Alloc*);
void* fn_1_E0A84(void*, Alloc*);
void* fn_1_E0DCC(void*, Alloc*);
void* fn_1_E124C(void*, Alloc*);
void* fn_1_E152C(void*, Alloc*);
void* fn_1_E0FB4(void*, Alloc*);
void* fn_1_E18EC(void*, Alloc*);
void* fn_1_E1E4C(void*, Alloc*);
void* fn_1_E1B6C(void*, Alloc*);
void* fn_1_E2564(void*, Alloc*);
void fn_1_4F2AC(u8*);
void fn_1_500C4(s32);
void fn_1_4EDF8(void*);
void fn_1_51D48(void*);
void fn_1_4F1FC(void*);
void fn_1_E7BF0(void*);
void fn_1_111718(void*);
void fn_1_13CA0(void*);
void fn_1_E30AC(void*);
void fn_1_3BAEC(void*);
void fn_1_519C8(void*);
void fn_1_E0D0(void*);
void fn_1_106270(void* obj, s32 flag, s32 a, s32 b, f32 f);

extern Heap730* lbl_1_bss_730;
extern Game28B0* lbl_1_bss_28B0;
extern Cfg84C0* lbl_1_bss_84C0;
extern s32 lbl_1_bss_1330C;
extern void* lbl_1_bss_34B8;
extern void* lbl_1_bss_3A794;
extern void* lbl_1_bss_3AEC0;
extern void* lbl_1_bss_46584;
extern char lbl_1_data_35A0[];
extern char lbl_1_data_35B8[];
extern char lbl_1_data_35C8[];
extern char lbl_1_data_ABF4[];
extern char lbl_1_data_AC0C[];
extern char lbl_1_data_AC24[];
extern f32 lbl_1_rodata_145A0;
}

static inline bool iterSkips(const Iter* it, const ListNode* n) {
    const Item* item = n->item;
    return (u32)(it->mask + 0x10000) != 0xFFFF && !((u32)it->mask & item->mask) &&
           (s32)it->key != (s32)item->key;
}

static inline u8 nodeNe(ListNode* a, ListNode* b) {
    return (u8)(a != b);
}

extern "C" void fn_1_4E4CC(Iter* it, void* src, s32 mask, u8 key) {
    ListNode* tmp;
    ListNode* end;
    it->container = *(void**)((u8*)src + 4);
    it->node = 0;
    it->mask = mask;
    it->key = key;
    fn_1_4E088(&tmp, it->container);
    it->node = tmp;
    for (;;) {
        fn_1_1B804(&end, it->container);
        ListNode* n = it->node;
        if (!nodeNe(n, end)) {
            break;
        }
        s32 m = it->mask;
        Item* item = n->item;
        if ((u32)(m + 0x10000) != 0xFFFF && !(m & item->mask) && (s32)it->key != (s32)item->key) {
            it->node = n->next;
            continue;
        }
        break;
    }
}

// r3 (self) is unused; the object is the second argument.
extern "C" void fn_1_4E584(void* unused, void* obj) {
    if (*(u16*)((u8*)obj + 8) != 5) {
        return;
    }
    fn_1_52128(obj);
}

#define ALLOC_CALL(a, size) ((AllocFn)(a)->vtbl[0x1C / 4])((a), (size))
#define HEAP() fn_1_136A10(lbl_1_bss_730->heap, 1)

static inline StateObj* makeSimple(Alloc* a, u8 kind, const void* vt) {
    StateObj* o = (StateObj*)ALLOC_CALL(a, 0x10);
    if (o != 0) {
        o->alloc = a;
        o->vt = lbl_1_data_35B8;
        o->vt = lbl_1_data_35C8;
        o->kind = kind;
        o->pad_c = 0;
        o->vt = vt;
    }
    return o;
}

extern "C" void* fn_1_4E5B8(void* self, u8 kind) {
    Alloc* a;
    void* r;
    switch (kind) {
    case 6:
        return makeSimple(HEAP(), 6, lbl_1_data_AC24);
    case 7:
        a = *(Alloc**)((u8*)self + 0xC);
        r = ALLOC_CALL(a, 0x10);
        if (r != 0) {
            r = fn_1_31D00(r, a);
        }
        return r;
    case 8:
        a = HEAP();
        r = ALLOC_CALL(a, 0x34);
        if (r != 0) {
            r = fn_1_E0A84(r, a);
        }
        return r;
    case 9:
        a = HEAP();
        r = ALLOC_CALL(a, 0x34);
        if (r != 0) {
            r = fn_1_E0DCC(r, a);
        }
        return r;
    case 10:
        a = HEAP();
        r = ALLOC_CALL(a, 0x38);
        if (r != 0) {
            r = fn_1_E124C(r, a);
        }
        return r;
    case 11:
        a = HEAP();
        r = ALLOC_CALL(a, 0x38);
        if (r != 0) {
            r = fn_1_E152C(r, a);
        }
        return r;
    case 12:
        a = HEAP();
        r = ALLOC_CALL(a, 0x38);
        if (r != 0) {
            r = fn_1_E0FB4(r, a);
        }
        return r;
    case 13:
        a = HEAP();
        r = ALLOC_CALL(a, 0x38);
        if (r != 0) {
            r = fn_1_E18EC(r, a);
        }
        return r;
    case 14:
        a = HEAP();
        r = ALLOC_CALL(a, 0x10);
        if (r != 0) {
            r = fn_1_E1E4C(r, a);
        }
        return r;
    case 15:
        a = *(Alloc**)((u8*)self + 0x10);
        r = ALLOC_CALL(a, 0x10);
        if (r != 0) {
            r = fn_1_E1B6C(r, a);
        }
        return r;
    case 16:
        return makeSimple(HEAP(), 0x10, lbl_1_data_ABF4);
    case 17:
        a = HEAP();
        r = ALLOC_CALL(a, 0x10);
        if (r != 0) {
            r = fn_1_E2564(r, a);
        }
        return r;
    case 18:
        a = HEAP();
        r = ALLOC_CALL(a, 0x10);
        if (r != 0) {
            r = fn_1_341A8(r, a);
        }
        return r;
    case 19:
        return makeSimple(HEAP(), 0x13, lbl_1_data_AC0C);
    case 20:
        return makeSimple(HEAP(), 0x14, lbl_1_data_35A0);
    default:
        return 0;
    }
}

extern "C" void fn_1_4EAF4(void* self) {
    u8* p = (u8*)self;
    Iter it;
    ListNode* end;

    if (lbl_1_bss_28B0->mode == 4) {
        fn_1_4F2AC(p);
    }
    fn_1_500C4(lbl_1_bss_1330C);
    fn_1_4E4CC(&it, *(void**)(p + 4), -1, 0xFF);

    for (;;) {
        fn_1_1B804(&end, it.container);
        if (it.node == end) {
            break;
        }
        {
            Item* item = it.node->item;
            typedef void (*Fn)(Item*);
            ((Fn)((void**)item->vtbl)[8 / 4])(item);
        }
        it.node = it.node->next;
        for (;;) {
            fn_1_1B804(&end, it.container);
            if (it.node == end) {
                break;
            }
            if (!iterSkips(&it, it.node)) {
                break;
            }
            it.node = it.node->next;
        }
    }

    fn_1_4EDF8(self);
    fn_1_51D48(*(void**)(p + 8));
    fn_1_4F1FC(self);
    fn_1_E7BF0(lbl_1_bss_3AEC0);
    fn_1_111718(lbl_1_bss_46584);
    fn_1_13CA0(*(void**)(p + 0x18));
    fn_1_E30AC(lbl_1_bss_3A794);
    fn_1_3BAEC(*(void**)(p + 0x14));
    for (s32 i = 0; i < 4; i++) {
        fn_1_519C8(*(void**)(p + 0x2C + i * 0x14));
    }
    if (lbl_1_bss_28B0->mode == 1) {
        fn_1_E0D0(lbl_1_bss_34B8);
    }
    *(s32*)(p + 0xB8) = *(s32*)(p + 0xB8) + 1;
    fn_1_106270(*(void**)(p + 0xBC), lbl_1_bss_84C0->sub->v != 0, 0, 0, lbl_1_rodata_145A0);
}
