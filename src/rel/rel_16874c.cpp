// REL unit .text 0x16874C..0x168864: constructor of the list-owning object
// destroyed by fn_1_16887C (rel_16887c.cpp).
//
// The pool is count+2 nodes from the allocator: node 0 is the sentinel of the
// empty used list, nodes 1..count+1 form the circular free list. Names are
// local placeholders.

struct Node {
    Node* next;    // 0x00
    Node* prev;    // 0x04
    void* data;    // 0x08
};

struct Allocator {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void* alloc(unsigned size);    // vtable +0x1C
};

struct Pool {
    Allocator* owner;    // 0x00
    void* vtable;        // 0x04
    int field_08;        // 0x08
    int field_0C;        // 0x0C
    Allocator* allocator;    // 0x10
    Node* nodes;         // 0x14
    Node* used_tail;     // 0x18
    Node* free_tail;     // 0x1C
    Node* used;          // 0x20
    int used_count;      // 0x24
    int capacity;        // 0x28
};

extern "C" char lbl_1_data_1E100[];

extern "C" Pool* fn_1_16874C(Pool* self, Allocator* allocator) {
    self->owner = allocator;
    self->vtable = lbl_1_data_1E100;
    self->field_08 = 0;
    self->field_0C = 0;
    self->allocator = allocator;
    self->capacity = 3;
    self->used_count = 0;
    self->nodes = (Node*)self->allocator->alloc((self->capacity + 2) * sizeof(Node));
    self->used = self->nodes;
    self->used->next = self->used;
    self->used->prev = self->used;
    self->used_tail = self->used;
    for (unsigned i = 1; i < self->capacity + 2; i++) {
        self->nodes[i].next = &self->nodes[i] + 1;
        self->nodes[i].prev = &self->nodes[i] - 1;
    }
    self->nodes[1].prev = self->nodes + self->capacity + 1;
    (self->nodes + self->capacity)[1].next = self->nodes + 1;
    self->free_tail = &self->nodes[1];
    return self;
}
