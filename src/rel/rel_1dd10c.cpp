// REL unit .text 0x1DD10C..0x1DD144: self-links the two intrusive list
// heads at +0x44 and +0x4C (each head's next/prev point at the head itself),
// then forwards to fn_8011CE18.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Node {
    void* next;  // 0x0
    void* prev;  // 0x4
};

struct Obj {
    u8 pad00[0x44];
    Node head1;  // 0x44
    Node head2;  // 0x4C
};

extern "C" {
void fn_8011CE18(void* self, void* arg);

void fn_1_1DD10C(Obj* self, void* arg) {
    self->head1.next = &self->head1;
    self->head1.prev = &self->head1;
    self->head2.next = &self->head2;
    self->head2.prev = &self->head2;
    fn_8011CE18(self, arg);
}
}
