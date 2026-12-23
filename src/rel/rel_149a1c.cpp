// main_rel unit .text 0x149A1C-0x14A5D8
// State handlers of a memory-card style menu: each one builds a small node
// tree (or a single node) through the allocator and installs it at
// self->node->next.
#include "rel/twins.h"

#define V(n) virtual void v##n();

// vtable pointer at +4 (a member precedes the first virtual)
struct Dev149A1C {
    u32 pad0;
    V(08)
    virtual bool vC(u32 a, u32 b);
    virtual bool v10();
    V(14) V(18) V(1C) V(20) V(24) V(28) V(2C) V(30) V(34) V(38)
    V(3C) V(40) V(44) V(48) V(4C) V(50) V(54) V(58) V(5C)
    virtual bool v60();
    V(64) V(68) V(6C) V(70) V(74)
    virtual int v78();
    V(7C)
    virtual int v80();
    V(84) V(88) V(8C) V(90) V(94) V(98) V(9C) V(A0) V(A4) V(A8) V(AC) V(B0)
    virtual bool vB4();
};

struct Alloc149A1C {
    V(08) V(0C) V(10) V(14) V(18)
    virtual void* alloc(u32 size); // +0x1C
};

#undef V

struct Ctx149A1C {
    u8 pad0[0x1C];
    Dev149A1C* dev; // 0x1C
    u8 pad20[0xC];
    u32 f2C;
    u32 f30;
    u8 pad34[0x18];
    int f4C;
};

struct Node149A1C {
    Alloc149A1C* owner; // 0x00
    void* vt;           // 0x04
    void* parent;       // 0x08  (Ctx149A1C* in the root node)
    int fC;             // 0x0C
    Node149A1C* f10;    // 0x10
    Node149A1C* f14;    // 0x14
};

struct Root149A1C {
    u8 pad0[8];
    Ctx149A1C* ctx;   // 0x08
    u8 padC[4];
    Node149A1C* next; // 0x10
};

struct Self149A1C {
    Alloc149A1C* alloc; // 0x00
    u32 pad4;
    Root149A1C* node;   // 0x08
    int fC;             // 0x0C
};

extern "C" {
extern char lbl_1_data_1C844;
extern char lbl_1_data_1C858;
extern char lbl_1_data_1C93C;
extern char lbl_1_data_1CAFC;
extern char lbl_1_data_1CB10;
extern char lbl_1_data_1CB24;
extern char lbl_1_data_1CB38;
extern char lbl_1_data_1CB4C;
extern char lbl_1_data_1CB60;
}

static inline Node149A1C* MakeNode(Self149A1C* self, u32 size, void* vt, int fC) {
    Alloc149A1C* a = self->alloc;
    Root149A1C* parent = self->node;
    Node149A1C* n = (Node149A1C*)a->alloc(size);
    if (n != 0) {
        n->owner = a;
        n->vt = &lbl_1_data_1C858;
        n->parent = parent;
        n->fC = fC;
        n->vt = &lbl_1_data_1C844;
        n->vt = vt;
    }
    return n;
}

static inline Node149A1C* MakePair(Self149A1C* self, void* vt0, void* vt1) {
    Node149A1C* x = MakeNode(self, 0x10, vt0, 0);
    Node149A1C* y = MakeNode(self, 0x10, vt1, 0);
    Node149A1C* z = MakeNode(self, 0x18, &lbl_1_data_1C93C, 0);
    if (z != 0) {
        z->f10 = x;
        z->f14 = y;
    }
    return z;
}

extern "C" int fn_1_149A1C(Self149A1C* self) {
    self->node->ctx->f4C = 1;
    return 0;
}

extern "C" int fn_1_149A34(Self149A1C* self) {
    self->node->ctx->f4C = 0;
    return 0;
}

extern "C" int fn_1_149A4C(Self149A1C* self) {
    if (self->node->ctx->dev->v10()) {
        Node149A1C* n = MakePair(self, &lbl_1_data_1CB4C, &lbl_1_data_1CB60);
        self->node->next = n;
    } else {
        Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB60, 1);
        self->node->next = n;
    }
    return 1;
}

extern "C" int fn_1_149C30(Self149A1C* self, u32 msg) {
    if (msg == 5) {
        Node149A1C* n = MakePair(self, &lbl_1_data_1CB38, &lbl_1_data_1CB60);
        self->node->next = n;
        return 1;
    }
    switch (self->node->ctx->dev->v78()) {
    case 0:
        if (!self->node->ctx->dev->v60()) {
            self->node->ctx->dev->v10();
            Node149A1C* n = MakePair(self, &lbl_1_data_1CB60, &lbl_1_data_1CB60);
            self->node->next = n;
        }
        break;
    case -1: {
        self->node->ctx->dev->v10();
        Node149A1C* n = MakePair(self, &lbl_1_data_1CB60, &lbl_1_data_1CB60);
        self->node->next = n;
        break;
    }
    }
    return self->fC;
}

extern "C" int fn_1_14A074(Self149A1C* self) {
    switch (self->node->ctx->dev->v78()) {
    case 1:
        break;
    case 0: {
        Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB24, 1);
        self->node->next = n;
        break;
    }
    case -1:
        if (self->node->ctx->dev->v80() == 10) {
            Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB24, 0xE);
            self->node->next = n;
        } else {
            Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB60, 1);
            self->node->next = n;
        }
        break;
    }
    return 1;
}

extern "C" int fn_1_14A23C(Self149A1C* self) {
    if (self->node->ctx->dev->vB4()) {
        Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB24, 1);
        self->node->next = n;
    } else {
        Ctx149A1C* ctx = self->node->ctx;
        if (ctx->dev->vC(ctx->f2C, ctx->f30)) {
            Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB10, 1);
            self->node->next = n;
        } else if (self->node->ctx->dev->v80() == 10) {
            Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB24, 0xE);
            self->node->next = n;
        } else {
            Node149A1C* n = MakeNode(self, 0x10, &lbl_1_data_1CB60, 1);
            self->node->next = n;
        }
    }
    return 1;
}

extern "C" int fn_1_14A480(Self149A1C* self) {
    Node149A1C* n = MakePair(self, &lbl_1_data_1CAFC, &lbl_1_data_1CB60);
    self->node->next = n;
    return 1;
}
