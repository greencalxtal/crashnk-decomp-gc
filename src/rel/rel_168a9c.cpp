// REL unit .text 0x168A9C..0x168B30: reset two words and call slot 0x10 on
// every element of the list at +0x10 (see rel_16887c.cpp). Names are local
// placeholders.

struct Elem {
    int pad;    // 0x00
    virtual void v08();
    virtual void v0C();
    virtual void v10();    // vtable +0x10
};

struct Node {
    Node* next;    // 0x00
    Node* prev;    // 0x04
    Elem* data;    // 0x08
};

extern "C" void fn_1_168870(Node** out, void* list);
extern "C" void fn_1_168864(Node** out, void* list);

struct Iter {
    Node* node;
    bool operator!=(const Iter& o) const { return (int)o.node - (int)node; }
};

static inline Iter Begin(void* list) {
    Iter it;
    fn_1_168870(&it.node, list);
    return it;
}

static inline Iter End(void* list) {
    Iter it;
    fn_1_168864(&it.node, list);
    return it;
}

extern "C" void fn_1_168A9C(char* self) {
    *(int*)(self + 0x8) = 0;
    *(int*)(self + 0xC) = 0;
    for (Iter it = Begin(self + 0x10); it != End(self + 0x10); it.node = it.node->next) {
        it.node->data->v10();
    }
}
