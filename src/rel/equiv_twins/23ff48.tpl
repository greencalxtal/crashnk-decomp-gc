//@ group: fn_1_23FF48
//@ reference: fn_1_23FF48
// 164 B, 7 copies. Destructor-like teardown: installs the first vtable, runs
// four identical inlined base-destructor null tests on the virtual-base
// pointer at +8 (retail emits the check once per base, all on the same
// address, so they collapse to one), releases the +0x10 object, stores the
// second vtable and, for a positive short flag, calls the finaliser with the
// +4 word and 0x1A. Returns self.
#include "rel/twins.h"

struct Eq23FF48Obj {
    void* vt;       // 0x00
    void* f4;       // 0x04
    u8 pad8[8];
    void* f10;      // 0x10
};

extern "C" {
extern char ${s1};
extern void ${s2}(void* p);
extern char ${s3};
extern void ${s4}(Eq23FF48Obj* self, void* p, int n);
}

extern "C" Eq23FF48Obj* ${name}(Eq23FF48Obj* self, short flag) {
    if (self != 0) {
        self->vt = &${s1};
        if ((u8*)self + 8 != 0) {
            if (self->f10 != 0) {
                ${s2}(self->f10);
            }
        }
        self->vt = &${s3};
        if (flag > 0) {
            ${s4}(self, self->f4, 0x1A);
        }
    }
    return self;
}
