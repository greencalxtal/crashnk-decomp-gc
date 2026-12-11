//@ group: fn_1_239A38
//@ reference: fn_1_239A38
// 208 B, 5 copies. Four-level destructor chain: each base installs its vtable
// (retail re-tests self after every store, always true), then the level-4
// body calls fn_1_2A6B1C(self, 1), destroys the +8 subobject through three
// more identical null tests (collapsed to one), installs the final vtable and,
// for a positive short flag, calls the finaliser with the +4 word and 0x11.
// Returns self.
#include "rel/twins.h"

struct Eq239A38Obj {
    void* vt;       // 0x00
    void* f4;       // 0x04
    u8 pad8[8];
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern char ${s4};
extern void ${s5}(Eq239A38Obj* self, int one);
extern void ${s6}(void* p, int zero);
extern char ${s7};
extern void ${s8}(Eq239A38Obj* self, void* p, int n);
}

extern "C" Eq239A38Obj* ${name}(Eq239A38Obj* self, short flag) {
    if (self != 0) {
        self->vt = &${s1};
        self->vt = &${s2};
        self->vt = &${s3};
        self->vt = &${s4};
        ${s5}(self, 1);
        if ((u8*)self + 8 != 0) {
            ${s6}((u8*)self + 8, 0);
        }
        self->vt = &${s7};
        if (flag > 0) {
            ${s8}(self, self->f4, 0x11);
        }
    }
    return self;
}
