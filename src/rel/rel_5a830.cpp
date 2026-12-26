// REL unit .text 0x5A830..0x5A978 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): iterates the player list of
// lbl_1_bss_12C5C with fn_1_1B804 as the end sentinel and records the first
// node whose object (+0x14 == 0xE) has a sub-object matching the local
// player's u16 id and a set byte at +0x72. The bucket filter
// (flags at +0x10 / byte +0xC) is kept as retail lays it out.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Item {
    u8 pad0[0xC];
    u8 type;       // 0x0C
    u8 padD[3];
    u32 flags;     // 0x10
};

struct Node {
    Node* next;    // 0x00
    u8 pad4[4];
    Item* obj;     // 0x08
};

struct List;

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" void fn_1_1B804(void** dst, List* src);   // end of list
static inline NodeRef ListEnd(List* list) { NodeRef end; fn_1_1B804((void**)&end.node, list); return end; }

// Same iterator source as the matched fn_1_57228 (rel_564b4.cpp): the u8 layer
// around the comparisons and the base class are what mwcc needs.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;      // 0x08
    u8 type;       // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != ListEnd(list))) {
            Item* object = (Item*)cur.node->obj;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" Iterator fn_1_4E498(void* pool, s32 mask, s32 type);

extern void* lbl_1_bss_12C5C;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

extern "C" void fn_1_5A830(void* self) {
    *(u32*)B(self, 0xC90) = 0;
    void* g = lbl_1_bss_12C5C;
    if (*(u32*)B(g, 0xB4) == 0) return;

    Iterator it;
    it = fn_1_4E498(g, 8, 0xFF);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == ListEnd(it.list))) {
        Item* o = it.cur.node->obj;
        if (*(s32*)B(o, 0x14) == 0xE) {
            void* sub = *(void**)B(o, 8);
            void* scene = *(void**)B(self, 8);
            if (*(u16*)B(sub, 0x70) == *(u16*)B(scene, 8) &&
                *(u8*)B(sub, 0x72) != 0) {
                *(void**)B(self, 0xC90) = o;
                return;
            }
        }
        it.next(mask, type);
    }
}
