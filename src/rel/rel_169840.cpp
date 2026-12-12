// REL unit .text 0x169840..0x169A6C: moves the node at the list's
// +0xC (list at *(self+4)+0x30) to the front (+0x8), unlinking it
// from its current neighbours, stamping arg1 at +8 of the node and
// incrementing the count at +0x14. The list is a doubly-linked ring
// through node fields +0 (next) and +4 (prev).
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef signed long s32;

struct Rel169840Node {
    Rel169840Node* next;   // 0x00
    Rel169840Node* prev;   // 0x04
    s32 f8;                // 0x08
};

struct Rel169840List {
    u8 pad0[8];
    Rel169840Node* f8;     // 0x08
    Rel169840Node* fC;     // 0x0C
    u8 pad10[4];
    s32 f14;               // 0x14
};

struct Rel169840Inner {
    u8 pad0[0x30];
    Rel169840List* f30;    // 0x30
};

struct Rel169840Obj {
    u8 pad0[4];
    Rel169840Inner* f4;    // 0x04
};

extern "C" void fn_1_169840(Rel169840Obj* self, s32 arg1) {
    Rel169840List* list = self->f4->f30;
    Rel169840Node* node = list->fC;
    list->fC = node->next;
    list->fC->prev = node->prev;
    list->fC->prev->next = list->fC;
    node->f8 = arg1;
    node->next = list->f8;
    node->prev = list->f8->prev;
    list->f8->prev->next = node;
    list->f8->prev = node;
    list->f8 = node;
    list->f14 += 1;
}
