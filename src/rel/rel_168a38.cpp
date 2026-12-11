// REL unit .text 0x168A38..0x168A9C (inside auto/tu_168c04): move the current
// node of a doubly linked list to the tail and store a value on it.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Node {
    Node* next;
    Node* prev;
    int value;
};

struct List {
    char pad[0x18];
    Node* tail;
    Node* cur;
    char pad20[4];
    int count;
};

extern "C" {
void fn_1_168A38(List* self, int value);
}

void fn_1_168A38(List* self, int value) {
    Node* node = self->cur;
    self->cur = node->next;
    node->next->prev = node->prev;
    node->next->prev->next = node->next;
    node->value = value;
    node->next = self->tail;
    node->prev = self->tail->prev;
    self->tail->prev->next = node;
    self->tail->prev = node;
    self->tail = node;
    self->count++;
}
