//@ group: fn_1_268CD4
//@ reference: fn_1_268CD4
// 208 B, 2 copies. Flagged destructor: the repeated non-null tests on +0xC are
// the inlined member destructors (all on the same address); when +0x14 is live
// the +0xC subobject is torn down around it and the +0x14 object is freed,
// then the base teardown with 0 and the sized delete when the short flag is
// positive; returns self.
#include "rel/twins.h"

struct Eq268CD4Self {
    char pad[0xC];
    void* fC;    // 0x0C
    void* f10;   // 0x10
    void* f14;   // 0x14
};

extern "C" {
extern void ${s1}(void* p);
extern void ${s2}(void* p);
extern void ${s3}(void* p);
extern void ${s4}(void* self, int n);
extern void ${s5}(void* self, int size, int align);
}

extern "C" void* ${name}(Eq268CD4Self* self, short flags) {
    if (self != 0) {
        if (self->f14 != 0) {
            ${s1}(&self->fC);
            void* p = self->f14;
            ${s2}(&self->fC);
            ${s3}(p);
        }
        ${s4}(self, 0);
        if (flags > 0) {
            ${s5}(self, 0x1C, 0xD);
        }
    }
    return self;
}
