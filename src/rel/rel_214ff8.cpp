// REL unit .text 0x214FF8..0x215118: tears a blend node down (vtable slot
// 0x40): recurses into the children, empties the list and drops the parent.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail.

#include "ig/ig_object.h"

class NodeList : public igContainer {
public:
    void clear() {
        igS32 n = _08;
        for (igS32 i = 0; i < n; i++) {
            if (items[i])
                items[i]->release();
        }
        igS32 m = _08;
        for (igS32 j = 0; j < m; j++)
            items[j] = 0;
        _08 = 0;
    }

    igObject** items;   // 0x10
};

class Node : public igObject {
public:
    igU8 _08[0xC];
    igObject* parent;   // 0x14
    NodeList* children; // 0x18
};

extern "C" void fn_1_214FF8(Node* self) {
    igS32 i;
    igS32 n = self->children->_08;
    for (i = 0; i < n; i++)
        self->children->items[i]->vf14();
    self->children->clear();
    if (self->parent)
        self->parent->release();
    self->parent = 0;
}
