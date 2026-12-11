//@ group: fn_1_14DC7C
//@ reference: fn_1_14DC7C
// 212 B, 2 copies. Node builder: zeroes self->8->8->0x4C, allocates 0x10
// bytes through vtable +0x1C of self->0, and when the allocation succeeds
// fills the node (owner, three successive vtable stores at +4, the self->8
// pointer at +8, zero at +0xC). The node is installed at self->8->0x10.
// Returns 0x1A when the inner object's +0x14 byte and its +0x68 object's +8
// byte are both set, else 0x1E.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
}

struct Eq14DC7CNode {
    void* owner;   // 0x00
    void* vt;      // 0x04
    void* f8;      // 0x08
    u32 fC;        // 0x0C
};

extern "C" int ${name}(void* self) {
    void* inner = *(void**)((char*)self + 8);
    void* sub = *(void**)((char*)inner + 8);
    *(u32*)((char*)sub + 0x4C) = 0;
    TwinAllocator* a = *(TwinAllocator**)self;
    void* b = *(void**)((char*)self + 8);
    Eq14DC7CNode* node = (Eq14DC7CNode*)a->alloc(0x10);
    if (node != 0) {
        node->owner = a;
        node->vt = &${s1};
        node->vt = &${s2};
        node->vt = &${s3};
        node->f8 = b;
        node->fC = 0;
    }
    *(Eq14DC7CNode**)((char*)*(void**)((char*)self + 8) + 0x10) = node;
    void* d = *(void**)((char*)self + 8);
    void* e = *(void**)((char*)d + 8);
    if (*(u8*)((char*)e + 0x14) != 0) {
        void* f = *(void**)((char*)e + 0x68);
        if (*(u8*)((char*)f + 8) != 0) {
            return 0x1A;
        }
    }
    return 0x1E;
}
