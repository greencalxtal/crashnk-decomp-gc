//@ group: fn_1_1470C4
//@ reference: fn_1_1470C4
// 372 B, 2 copies. Node builder like fn_1_1462E4 but with a single virtual call
// (vtable +0x3C on self->8->8->0x1C, no extra arguments): a zero result resets
// through fn_1_14582C(self, 0). Otherwise three nodes (0x10, 0x10, 0x18) come
// from the allocator vtable +0x1C, each with its allocator, a vtable word
// rewritten twice, the middle object and a counter; the 0x18 node holds the
// first two and lands at mid+0x10. Always returns 1.
#include "rel/twins.h"

struct Eq1470C4Inner {
    u32 f0;                     // 0x00
    void** vt;                  // 0x04
    u32 f8;                     // 0x08
    u8 padC[0x10];
    Eq1470C4Inner* f1C;         // 0x1C
};

struct Eq1470C4Mid {
    u32 f0;                     // 0x00
    u32 f4;                     // 0x04
    Eq1470C4Inner* f8;          // 0x08
    u32 fC;                     // 0x0C
    void* f10;                  // 0x10
};

struct Eq1470C4Self {
    void** f0;                  // 0x00 allocator, vtable at 0
    u32 f4;                     // 0x04
    Eq1470C4Mid* f8;            // 0x08
};

struct Eq1470C4Node {
    u32 f0, f4, f8, fC, f10, f14;
};

typedef u8 (*Eq1470C4Fn3C)(void* self);
typedef void* (*Eq1470C4Alloc)(void* self, u32 size);

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern void ${s6}(void* self, u32 arg);
}

extern "C" u32 ${name}(Eq1470C4Self* self) {
    Eq1470C4Inner* b = self->f8->f8->f1C;
    u8 ret = ((Eq1470C4Fn3C)b->vt[0x3C / 4])(b);
    if (ret == 0) {
        ${s6}(self, 0);
        return 1;
    }
    void** alloc = self->f0;
    Eq1470C4Mid* mid = self->f8;
    Eq1470C4Node* n1 = (Eq1470C4Node*)((Eq1470C4Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
    if (n1 != 0) {
        n1->f0 = (u32)alloc;
        n1->f4 = (u32)&${s1};
        n1->f8 = (u32)mid;
        n1->fC = 0;
        n1->f4 = (u32)&${s2};
    }
    alloc = self->f0;
    mid = self->f8;
    Eq1470C4Node* n2 = (Eq1470C4Node*)((Eq1470C4Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
    if (n2 != 0) {
        n2->f0 = (u32)alloc;
        n2->f4 = (u32)&${s1};
        n2->f8 = (u32)mid;
        n2->fC = 0;
        n2->f4 = (u32)&${s3};
    }
    alloc = self->f0;
    mid = self->f8;
    Eq1470C4Node* n3 = (Eq1470C4Node*)((Eq1470C4Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x18);
    if (n3 != 0) {
        n3->f0 = (u32)alloc;
        n3->f4 = (u32)&${s1};
        n3->f8 = (u32)mid;
        n3->fC = 0;
        n3->f4 = (u32)&${s4};
        n3->f4 = (u32)&${s5};
        n3->f10 = (u32)n1;
        n3->f14 = (u32)n2;
    }
    self->f8->f10 = n3;
    return 1;
}
