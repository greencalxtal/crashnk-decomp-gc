// REL unit .text 0x169A6C..0x169C4C: entity lists of the VV objects.

#include "rel/vv_inlines.h"

struct Owner {
    Allocator* a;  // 0x00
    List* list;    // 0x04
    Iter cur;      // 0x08
};

static inline u8 test(u8 v) { return v; }

extern "C" {
Iter fn_1_169A54(List* list);
Iter fn_1_169A60(List* list);
Iter fn_1_169C4C(List* list);
Iter fn_1_169C58(List* list);
}

static inline void* first(Owner* o) {
    o->cur = fn_1_169A60(o->list);
    if (test(o->cur == fn_1_169A54(o->list)))
        return 0;
    return *o->cur;
}

extern "C" {
// Field +0x88 of the first client of the object at manager+8, or 0.
u32 fn_1_169A6C(char* manager) {
    char* c = (char*)first(*(Owner**)(*(char**)(manager + 8) + 0x10));
    return c != 0 ? *(u32*)(c + 0x88) : 0;
}

void fn_1_169AF0(void* unused, char* obj, void* data) {
    pushFront(*(List**)(obj + 0xAC), data);
}

// Removes every node holding data from the list at obj+0xAC.
void fn_1_169B58(void* unused, char* obj, void* data) {
    List* list = *(List**)(obj + 0xAC);
    Node* n = fn_1_169C58(list).node;
    while (n != fn_1_169C4C(list).node) {
        if (n->data == data) {
            if (n != fn_1_169C4C(list).node) {
                Node* old = n;
                n = n->next;
                if (old == list->head)
                    list->head = n;
                list->release(old);
            }
        } else {
            n = n->next;
        }
    }
}
}
