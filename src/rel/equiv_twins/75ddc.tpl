//@ group: fn_1_75DDC
//@ reference: fn_1_75DDC
// 148 B, 2 copies. Flagged destructor: install the +4 vtable, release the +0xC
// member through its +8 slot with -1, let the +0 member free the +0xC one
// through slot +0x2C, run the base teardown with 0 and delete when the short
// flag is positive; returns self.
#include "rel/twins.h"

typedef void (*Eq75DDCFn)(void*, void*);

struct Eq75DDCInner {
    Eq75DDCFn* vt;
};

struct Eq75DDCSelf {
    Eq75DDCInner* f0;   // 0x00
    void* f4;           // 0x04
    char pad[4];        // 0x08
    Eq75DDCInner* fC;   // 0x0C
};

extern "C" {
extern char ${s1}[];   // installed vtable
extern void ${s2}(void* self, int n);
extern void ${s3}(void* self);
}

extern "C" void* ${name}(Eq75DDCSelf* self, short flags) {
    if (self != 0) {
        self->f4 = ${s1};
        self->fC->vt[2](self->fC, (void*)-1);
        self->f0->vt[11](self->f0, self->fC);
        ${s2}(self, 0);
        if (flags > 0) {
            ${s3}(self);
        }
    }
    return self;
}
