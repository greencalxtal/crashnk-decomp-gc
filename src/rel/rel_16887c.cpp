// REL unit .text 0x16887C..0x168A38: destructor of a list-owning object and
// a visitor that walks the same list.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// fn_1_16887C moves every node of the list at +0x10 into the list at +0x1C,
// updating the tail at +0x18 and the count at +0x24, then releases the
// sub-object at +0x10 through vtable slot 0x2C and deletes itself when the
// flag is positive. fn_1_1689A0 walks the list and dispatches each element
// through slot 0x18 of the vtable at element+8+4. Names are local
// placeholders: only offsets, vtable slots and call targets are verified
// from retail.

struct Node {
    Node* prev;    // 0x00
    Node* next;    // 0x04
};

struct Vos {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* a);   // vtable +0x2C
};

struct Vsub {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void* a);   // vtable +0x18
};

struct Elem {
    int pad;      // 0x00
    Vsub base;    // 0x04
};

extern "C" char lbl_1_data_1E100[];
extern "C" void fn_1_168870(Node** out, void* list);
extern "C" void fn_1_168864(Node** out, void* list);
extern "C" void fn_80006E00(void* p);

extern "C" void* fn_1_16887C(void* self, int flags) {
    if (self == 0) {
        return self;
    }
    char* p = (char*)self;
    *(void**)(p + 4) = lbl_1_data_1E100;
    Node* n;
    fn_1_168870(&n, p + 0x10);
    for (;;) {
        Node* end;
        fn_1_168864(&end, p + 0x10);
        if (n == end) {
            break;
        }
        Node* cur = n;
        n = n->next;
        if (cur == *(Node**)(p + 0x18)) {
            *(Node**)(p + 0x18) = n;
        }
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
        Node* tail = *(Node**)(p + 0x1C);
        cur->prev = tail;
        cur->next = tail->next;
        tail->next->prev = cur;
        tail->next = cur;
        *(Node**)(p + 0x1C) = cur;
        *(int*)(p + 0x24) = *(int*)(p + 0x24) - 1;
    }
    ((Vos*)(*(void**)(p + 0x10)))->v2C(*(void**)(p + 0x14));
    if ((short)flags > 0) {
        fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_1689A0(void* self, void* arg) {
    char* p = (char*)self;
    Node* n;
    fn_1_168870(&n, p + 0x10);
    for (;;) {
        Node* end;
        fn_1_168864(&end, p + 0x10);
        if (n == end) {
            break;
        }
        Elem* e = (Elem*)*(void**)((char*)n + 8);
        e->base.v18(arg);
        n = n->next;
    }
}
