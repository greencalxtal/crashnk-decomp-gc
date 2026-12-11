//@ group: fn_1_B9448
//@ reference: fn_1_B9448
// 156 B, 4 copies. Flagged destructor: install two vtables (+4 and +0x30 =
// +4+0x10), call slot +0x30 on the +0x70 member, deregister the +0x74 member
// from the global manager, clear it, run the base teardown with 0 and delete
// when the short flag is positive; returns self.
#include "rel/twins.h"

typedef void (*EqB9448Fn)(void*, void*);

struct EqB9448Self {
    char pad[4];
    void* f4;       // 0x04
    char pad2[0x28];
    void* f30;      // 0x30
    char pad3[0x3C];
    void* f70;      // 0x70
    void* f74;      // 0x74
};

extern "C" {
extern char ${s1}[];   // installed vtable
extern char ${s3}[];   // global manager
extern void ${s2}(void* mgr, void* item);
extern void ${s4}(void* self, int n);
extern void ${s5}(void* self);
}

extern "C" void* ${name}(EqB9448Self* self, short flags) {
    if (self != 0) {
        self->f4 = ${s1};
        self->f30 = ${s1} + 0x10;
        ((EqB9448Fn*)*(void**)self->f70)[12](self->f70, 0);
        ${s2}(${s3}, self->f74);
        self->f74 = 0;
        ${s4}(self, 0);
        if (flags > 0) {
            ${s5}(self);
        }
    }
    return self;
}
