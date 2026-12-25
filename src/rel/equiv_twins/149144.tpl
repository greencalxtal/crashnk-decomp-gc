//@ group: fn_1_149144
//@ reference: fn_1_149144
// 360 B, 2 copies (adjacent functions of one auto unit). Node builder: clears
// the +0x34 word of self->8->8, then allocates three nodes (0x10, 0x10, 0x18)
// through the allocator vtable +0x1C. Each node gets its allocator, a vtable
// word rewritten twice, the middle object and a counter; the first two end in
// ${s3}, the 0x18 node in ${s4} and holds the first two at +0x10/+0x14, then it
// is installed at mid+0x10. Always returns 1.
#include "rel/twins.h"

struct Eq149144Inner {
    u8 pad0[0x34];
    u32 f34;                    // 0x34
};

struct Eq149144Mid {
    u32 f0;                     // 0x00
    u32 f4;                     // 0x04
    Eq149144Inner* f8;          // 0x08
    u32 fC;                     // 0x0C
    void* f10;                  // 0x10
};

struct Eq149144Self {
    void** f0;                  // 0x00 allocator, vtable at 0
    u32 f4;                     // 0x04
    Eq149144Mid* f8;            // 0x08
};

struct Eq149144Node {
    u32 f0, f4, f8, fC, f10, f14;
};

typedef void* (*Eq149144Alloc)(void* self, u32 size);

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
}

extern "C" u32 ${name}(Eq149144Self* self) {
    self->f8->f8->f34 = 0;
    void** alloc = self->f0;
    Eq149144Mid* mid = self->f8;
    Eq149144Node* n1 = (Eq149144Node*)((Eq149144Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
    if (n1 != 0) {
        n1->f0 = (u32)alloc;
        n1->f4 = (u32)&${s1};
        n1->f8 = (u32)mid;
        n1->fC = 0;
        n1->f4 = (u32)&${s2};
        n1->f4 = (u32)&${s3};
    }
    alloc = self->f0;
    mid = self->f8;
    Eq149144Node* n2 = (Eq149144Node*)((Eq149144Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
    if (n2 != 0) {
        n2->f0 = (u32)alloc;
        n2->f4 = (u32)&${s1};
        n2->f8 = (u32)mid;
        n2->fC = 0;
        n2->f4 = (u32)&${s2};
        n2->f4 = (u32)&${s3};
    }
    alloc = self->f0;
    mid = self->f8;
    Eq149144Node* n3 = (Eq149144Node*)((Eq149144Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x18);
    if (n3 != 0) {
        n3->f0 = (u32)alloc;
        n3->f4 = (u32)&${s1};
        n3->f8 = (u32)mid;
        n3->fC = 0;
        n3->f4 = (u32)&${s2};
        n3->f4 = (u32)&${s4};
        n3->f10 = (u32)n1;
        n3->f14 = (u32)n2;
    }
    self->f8->f10 = n3;
    return 1;
}
