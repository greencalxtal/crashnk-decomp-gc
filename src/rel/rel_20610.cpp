// REL unit .text 0x20610..0x20764 (carved from auto/tu_020610).
//
// fn_1_20610 is a destructor taking (self, s16 freeIt) and returning self:
// it tears down the two members at 0x71F4/0x71F8, the 0x754 sub-object, the
// intrusive list at 0x738 (every node is unlinked and moved to the list at
// 0x744 while the count at 0x74C drops, then the owner gets a virtual call
// through slot 0x2C), the array of four 0x170-byte objects at 0x168, the
// sub-object at 4, and finally frees self when freeIt is positive.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_020610.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed short s16;
typedef unsigned int u32;

struct Node {
    Node* next; // 0x0
    Node* prev; // 0x4
};

struct Obj {
    char pad000[0x4];
    char field004[0x164];  // 0x004: sub-object torn down through fn_1_22E7C
    char array168[0x5C0];  // 0x168: four 0x170-byte objects
    char pad728[0x10];     // 0x728
    Node* list738;        // 0x738
    void* field73C;       // 0x73C
    Node* field740;       // 0x740
    Node* field744;       // 0x744
    char pad748[0x4];      // 0x748
    int field74C;         // 0x74C
    char pad750[0x4];      // 0x750
    char field754[0x6AA0]; // 0x754..0x71F4 (only the called sub-object matters)
    void* field71F4;      // 0x71F4 (after field754 in address order)
    void* field71F8;      // 0x71F8
};

extern "C" {
void fn_1_2513C(void* a, void* b);
void fn_1_2203C(void* p, int value);
void fn_1_20604(Node** out, Node** list);
void fn_1_205F8(Node** out, Node** list);
void fn_1_2197C(void* p);
void fn_1_22E7C(void* p, int value);
void fn_80006FAC(void* ptr, void (*ctor)(void*), u32 size, u32 count);
void fn_80006E00(void* p);

Obj* fn_1_20610(Obj* self, s16 freeIt) {
    if (self == 0)
        return self;

    fn_1_2513C(self->field71F4, self->field71F8);
    fn_1_2203C(self->field754, -1);

    {
        Node* node;
        Node* end;

        fn_1_20604(&node, &self->list738);
        for (;;) {
            fn_1_205F8(&end, &self->list738);
            if (node == end)
                break;
            {
                Node* next = node->next;
                if (node == self->field740)
                    self->field740 = next;
                node->prev->next = node->next;
                node->next->prev = node->prev;
                node->next = self->field744;
                node->prev = self->field744->prev;
                self->field744->prev->next = node;
                self->field744->prev = node;
                self->field744 = node;
                self->field74C--;
                node = next;
            }
        }
        {
            void** vt = *(void***)&self->list738;
            ((void (*)(void*, void*))vt[0x2C / 4])(self->list738, self->field73C);
        }
    }

    fn_80006FAC(self->array168, fn_1_2197C, 0x170, 4);
    fn_1_22E7C(self->field004, -1);

    if (freeIt > 0)
        fn_80006E00(self);
    return self;
}
} // extern "C"
