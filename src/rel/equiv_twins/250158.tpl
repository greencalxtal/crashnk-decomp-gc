//@ group: fn_1_250158
//@ reference: fn_1_250158
// 968 B, 2 copies. Recursive binary-tree teardown: for each of the node's two
// child slots, if present, it kills the child's two children through the same
// function, then calls the release pair (${s2}, ${s4}) on self, ${s6} on the
// child, finalises self (${s7}, ${s8} on self+4) and frees the child with
// ${s9}; finally frees the node itself. No mode switch, no vtable: every call
// argument and store is reproduced.
#include "rel/twins.h"

struct Eq250158Self {
    void* f0;   // 0x00
    void* f4;   // 0x04
};

struct Eq250158Node {
    Eq250158Node* f0;   // 0x00
    Eq250158Node* f4;   // 0x04
    u8 pad8[4];
    void* fC;           // 0x0C
};

extern "C" {
void ${s1}(Eq250158Self* self, Eq250158Node* node);
void ${s2}(Eq250158Self* self);
void ${s3}(Eq250158Self* self, void* p);
void ${s4}(Eq250158Self* self);
void ${s5}(Eq250158Self* self, Eq250158Node* node, int one);
void ${s6}(Eq250158Node* node);
void ${s7}(Eq250158Self* self);
void ${s8}(void* p);
void ${s9}(Eq250158Node* node);
}

static void Eq250158Kill(Eq250158Self* self, Eq250158Node* p) {
    if (p->f0 != 0) {
        ${s1}(self, p->f0);
    }
    if (p->f4 != 0) {
        ${s1}(self, p->f4);
    }
    ${s2}(self);
    ${s3}(self, (u8*)p + 0xC);
    ${s4}(self);
    ${s5}(self, p, 1);
}

extern "C" void ${name}(Eq250158Self* self, Eq250158Node* node) {
    Eq250158Node* a = node->f0;
    if (a != 0) {
        Eq250158Node* b = a->f0;
        if (b != 0) {
            Eq250158Kill(self, b->f0);
            Eq250158Kill(self, b->f4);
            ${s2}(self);
            ${s4}(self);
            ${s6}(b);
        }
        b = a->f4;
        if (b != 0) {
            Eq250158Kill(self, b->f0);
            Eq250158Kill(self, b->f4);
            ${s2}(self);
            ${s4}(self);
            ${s6}(b);
        }
        ${s7}(self);
        ${s8}((u8*)self + 4);
        ${s9}(a);
    }
    a = node->f4;
    if (a != 0) {
        Eq250158Node* b = a->f0;
        if (b != 0) {
            Eq250158Kill(self, b->f0);
            Eq250158Kill(self, b->f4);
            ${s2}(self);
            ${s4}(self);
            ${s6}(b);
        }
        b = a->f4;
        if (b != 0) {
            Eq250158Kill(self, b->f0);
            Eq250158Kill(self, b->f4);
            ${s2}(self);
            ${s4}(self);
            ${s6}(b);
        }
        ${s7}(self);
        ${s8}((u8*)self + 4);
        ${s9}(a);
    }
    ${s9}(node);
}
