//@ group: fn_1_14D760
//@ reference: fn_1_14D760
// 26 copies, 320 B. Builds a three-object chain through the allocator at
// vtable+0x1C: a 0x14-byte node (vtable ${s1} then ${s2}, back pointer, the
// argument, -1), a second 0x14-byte node (vtable ${s3} then ${s4}, cleared
// fields) and a 0x10-byte leaf (vtable ${s1}, ${s5} then ${s6}) installed at
// node2+0xC. node1+0x10 = node2 and node2+8 = argument+8; returns node1. The
// allocator is the first argument; every copy has its own six vtable symbols.
#include "rel/twins.h"

struct Eq14D760Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void* alloc(u32 size);   // vtable +0x1C
};

struct Eq14D760Node {       // 0x14 bytes
    void* owner;            // 0x00
    void* vt;               // 0x04
    void* f8;               // 0x08
    void* fC;               // 0x0C
    void* f10;              // 0x10
};

struct Eq14D760Leaf {       // 0x10 bytes
    void* owner;            // 0x00
    void* vt;               // 0x04
    void* f8;               // 0x08
    void* fC;               // 0x0C
};

struct Eq14D760Arg {
    u8 pad0[8];
    void* f8;               // 0x08
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern char ${s6};
}

extern "C" void* ${name}(Eq14D760Allocator* self, Eq14D760Arg* arg) {
    Eq14D760Node* a = (Eq14D760Node*)self->alloc(0x14);
    if (a == 0) {
        return 0;
    }
    a->owner = self;
    a->vt = &${s1};
    a->f8 = arg;
    a->fC = (void*)-1;
    a->vt = &${s2};
    Eq14D760Node* b = (Eq14D760Node*)self->alloc(0x14);
    if (b != 0) {
        b->owner = self;
        b->vt = &${s3};
        b->f8 = 0;
        b->fC = 0;
        b->f10 = 0;
        b->vt = &${s4};
        Eq14D760Leaf* c = (Eq14D760Leaf*)self->alloc(0x10);
        if (c != 0) {
            c->owner = self;
            c->vt = &${s1};
            c->f8 = b;
            c->fC = 0;
            c->vt = &${s5};
            c->vt = &${s6};
        }
        b->fC = (void*)c;
    }
    a->f10 = b;
    b->f8 = arg->f8;        // retail reloads a->f10 here: faults if b is null
    return a;
}
