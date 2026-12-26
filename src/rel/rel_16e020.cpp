// REL unit .text 0x16E020..0x16E09C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Walks the list at self+0x2C with the iterator pair fn_1_16AFA4/fn_1_16AF98
// and returns the first element whose +8 object has the 16-bit id at +8
// equal to the argument, or null.
// Names are local placeholders: only offsets and call targets are verified
// from retail.

struct Node {
    Node* next;   // 0x00
    char pad[4];
    void* elem;   // 0x08
};

struct Elem {
    char pad[8];
    unsigned short id;   // 0x08
};

extern "C" void fn_1_16AFA4(void** out, void* list);
extern "C" void fn_1_16AF98(void** out, void* list);

// id is a full word: retail compares r4 without masking it to 16 bits.
extern "C" void* fn_1_16E020(void* self, unsigned int id) {
    char* p = (char*)self;
    Node* node;
    fn_1_16AFA4((void**)&node, *(void**)(p + 0x2C));
    for (;;) {
        Node* end;
        fn_1_16AF98((void**)&end, *(void**)(p + 0x2C));
        if (node == end) {
            return 0;
        }
        Elem* e = (Elem*)node->elem;
        if (id == e->id) {
            return e;
        }
        node = node->next;
    }
}
