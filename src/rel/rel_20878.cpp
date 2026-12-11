// REL unit .text 0x20878..0x209D8 (inside auto/tu_0207e4): move the first
// node of the +0x744 list to the tail at +0x740 with a new value, and bump the
// element count at +0x74C.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct ListNode {
    ListNode* next;
    ListNode* prev;
    int value;
    int pad;
};

struct ListOwner {
    char pad[0x740];
    ListNode* last;
    ListNode* first;
    int pad2;
    int count;
};

extern "C" void fn_1_20878(ListOwner* self, int value) {
    ListNode* node = self->first;
    self->first = node->next;
    node->next->prev = node->prev;
    node->prev->next = node->next;
    node->value = value;
    node->next = self->last;
    node->prev = self->last->prev;
    self->last->prev->next = node;
    self->last->prev = node;
    self->last = node;
    self->count = self->count + 1;
}
