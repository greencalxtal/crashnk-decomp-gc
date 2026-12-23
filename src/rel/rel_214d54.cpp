// REL unit .text 0x214D54..0x214FF0: tree of named blend nodes.
//   fn_1_214D54: appends a child and points it back at its parent.
//   fn_1_214DD0: depth-first search by name, null when nothing matches.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

#include "ig/ig_object.h"

class Node;

class NodeList : public igContainer {
public:
    Node** items;       // 0x10
};

class Node : public igObject {
public:
    char* name;         // 0x08
    igU8 _0C[0x8];
    Node* parent;       // 0x14
    NodeList* children; // 0x18
};

extern "C" {
int strcmp(const char* a, const char* b);
void fn_8005B9F8(void* list, igObject* value);

void fn_1_214D54(Node* self, Node* child) {
    fn_8005B9F8(self->children, child);
    if (self)
        self->addRef();
    if (child->parent)
        child->parent->release();
    child->parent = self;
}

Node* fn_1_214DD0(Node* self, const char* name) {
    if (strcmp(self->name, name) == 0)
        return self;
    igS32 n = self->children->_08;
    for (igS32 i = 0; i < n; i++) {
        Node* found = fn_1_214DD0(self->children->items[i], name);
        if (found)
            return found;
    }
    return 0;
}

}
