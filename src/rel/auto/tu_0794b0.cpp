// main_rel unit .text 0x794B0-0x795B4
// Number of objects of kind mask 4 in the object manager (the racers).
#include "dolphin/types.h"

struct List;

struct Ent {
    u8 pad0[8];
    u8 type;    // 0x08
    u8 pad9[0x2F];
    u32 flags;  // 0x38
};

struct Node {
    Node* next;
    s32 unk4;
    Ent* object;  // 0x08
};

struct NodeRef {
    Node* node;
    NodeRef() {}
    NodeRef(Node* n) : node(n) {}
    friend u8 operator==(const NodeRef& a, const NodeRef& b) { return a.node == b.node; }
    friend u8 operator!=(const NodeRef& a, const NodeRef& b) { return a.node != b.node; }
};

extern "C" NodeRef fn_1_2B4A0(List* list);  // end of list

// Same list iterator as tu_0556f4.cpp.
static inline u8 Test(u8 value) { return value; }

struct ListIt {
    List* volatile list;
    NodeRef cur;
    ListIt() {}
};

struct Iterator : ListIt {
    u32 mask;  // 0x08
    u8 type;   // 0x0C

    Iterator() {}
    Iterator& operator=(const Iterator& o) { ListIt::operator=(o); mask = o.mask; type = o.type; return *this; }

    void next(u32 filterMask, u8 filterType) {
        cur.node = cur.node->next;
        while (Test(cur != fn_1_2B4A0(list))) {
            Ent* object = cur.node->object;
            if (filterMask == 0xFFFFFFFF || (filterMask & object->flags) ||
                filterType == object->type) {
                break;
            }
            cur.node = cur.node->next;
        }
    }
};

extern "C" void* lbl_1_bss_967C;
extern "C" Iterator fn_1_2D79C(void* manager, s32 a, u8 b);

extern "C" s32 fn_1_794B0() {
    s32 count = 0;
    Iterator it;
    it = fn_1_2D79C(lbl_1_bss_967C, 4, 255);
    u8 type = it.type;
    u32 mask = it.mask;
    while (!Test(it.cur == fn_1_2B4A0(it.list))) {
        count++;
        it.next(mask, type);
    }
    return count;
}
