// Engine unit .text 0x8001E15C..0x8001E1E4: releases the owned sub-objects of
// a node and then itself (1 function). Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// The two optional sub-objects at +0x30/+0x34 are released inner first, then
// the mandatory one at +0x28, then the node.

struct Inner {
    char _00[8];
    void* p;
};

struct Node {
    char _00[0x28];
    Inner* a; // 0x28
    char _2C[4];
    Inner* b; // 0x30
    Inner* c; // 0x34
};

extern "C" void fn_8004B2E0(void* p);
extern "C" void fn_8004B0A8(void* p);
extern "C" void fn_800564E0(void* self, int flag);

extern "C" void fn_8001E15C(Node* self) {
    if (self->c) {
        fn_8004B2E0(self->c->p);
        fn_8004B0A8(self->c);
    }
    if (self->b) {
        fn_8004B2E0(self->b->p);
        fn_8004B0A8(self->b);
    }
    fn_800564E0(self, 0);
    fn_8004B2E0(self->a->p);
    fn_8004B0A8(self->a);
    fn_8004B0A8(self);
}
