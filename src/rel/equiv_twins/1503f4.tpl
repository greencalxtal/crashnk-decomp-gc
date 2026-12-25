//@ group: fn_1_1503F4
//@ reference: fn_1_1503F4
// 268 B, 2 copies. Mode-select node builder: when the inner object's +0x34
// word is 0x12 allocates a 0x10-byte node through the allocator vtable +0x1C
// with counter 0xA and vtable ${s3}; otherwise the same node with counter 9
// and vtable ${s4}. Every node gets its allocator, ${s1}, the middle object,
// the counter and ${s2} before the final vtable. Installs it at mid+0x10 and
// returns 1.
#include "rel/twins.h"

struct Eq1503F4Inner {
    u8 pad0[0x34];
    u32 f34;                    // 0x34
};

struct Eq1503F4Mid {
    u32 f0;                     // 0x00
    u32 f4;                     // 0x04
    Eq1503F4Inner* f8;          // 0x08
    u32 fC;                     // 0x0C
    void* f10;                  // 0x10
};

struct Eq1503F4Self {
    void** f0;                  // 0x00 allocator, vtable at 0
    u32 f4;                     // 0x04
    Eq1503F4Mid* f8;            // 0x08
};

struct Eq1503F4Node {
    u32 f0, f4, f8, fC;
};

typedef void* (*Eq1503F4Alloc)(void* self, u32 size);

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
}

extern "C" u32 ${name}(Eq1503F4Self* self) {
    Eq1503F4Mid* mid = self->f8;
    if (mid->f8->f34 == 0x12) {
        void** alloc = self->f0;
        Eq1503F4Node* n = (Eq1503F4Node*)((Eq1503F4Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
        if (n != 0) {
            n->f0 = (u32)alloc;
            n->f4 = (u32)&${s1};
            n->f8 = (u32)mid;
            n->fC = 0xA;
            n->f4 = (u32)&${s2};
            n->f4 = (u32)&${s3};
        }
        self->f8->f10 = n;
    } else {
        void** alloc = self->f0;
        Eq1503F4Node* n = (Eq1503F4Node*)((Eq1503F4Alloc)(*(void***)alloc)[0x1C / 4])(alloc, 0x10);
        if (n != 0) {
            n->f0 = (u32)alloc;
            n->f4 = (u32)&${s1};
            n->f8 = (u32)mid;
            n->fC = 9;
            n->f4 = (u32)&${s2};
            n->f4 = (u32)&${s4};
        }
        self->f8->f10 = n;
    }
    return 1;
}
