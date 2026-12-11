//@ group: fn_1_268BFC
//@ reference: fn_1_268BFC
// 216 B, 2 copies. Destructor: installs ${s1}, tears down the member at +0x30
// through ${s2} (only when +0x34 is set), the container at +0x24 through
// ${s3}(..., 0), the sub-object at +8 through ${s4}(..., -1), installs ${s5},
// and a positive short flag deletes the object through ${s6}(self, self+4,
// 0xD). Returns self.
#include "rel/twins.h"

struct Eq268BFCObj {
    u32 vt;     // 0x00
    u32 f4;     // 0x04
    u8 pad8[0x2C];
    u32 f34;    // 0x34
};

extern "C" {
extern char ${s1};
extern void ${s2}(void* tree, void* node);
extern void ${s3}(void* p, int v);
extern void ${s4}(void* p, int v);
extern char ${s5};
extern void ${s6}(void* self, void* arg, int v);
}

extern "C" void* ${name}(Eq268BFCObj* self, short flags) {
    if (self == 0) {
        return self;
    }
    self->vt = (u32)&${s1};
    if (self->f34 != 0) {
        ${s2}((char*)self + 0x30, *(void**)((char*)self + 0x34));
    }
    ${s3}((char*)self + 0x24, 0);
    ${s4}((char*)self + 8, -1);
    if (self != 0) {
        self->vt = (u32)&${s5};
    }
    if (flags > 0) {
        ${s6}(self, (void*)self->f4, 0xD);
    }
    return self;
}
