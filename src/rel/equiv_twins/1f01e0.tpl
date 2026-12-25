//@ group: fn_1_1F01E0
//@ reference: fn_1_1F01E0
// 480 B, 3 copies. Destructor with a chain of five base-destructor blocks:
// each installs its vtable, drops the reference of its member (+0x28, +0x20,
// +0x1C, +0x10, +0xC), the last one releases the string header returned by
// ${s8}(+8), then a positive short flag deletes the object.
#include "rel/twins.h"

struct Eq1F01E0Ref {
    u32 f0;     // 0x00
    u32 refs;   // 0x04
};

struct Eq1F01E0Obj {
    u32 vt;                  // 0x00
    u32 pad4;                // 0x04
    Eq1F01E0Ref* f8;         // 0x08
    Eq1F01E0Ref* fC;         // 0x0C
    Eq1F01E0Ref* f10;        // 0x10
    u32 pad14;               // 0x14
    u32 pad18;               // 0x18
    Eq1F01E0Ref* f1C;        // 0x1C
    Eq1F01E0Ref* f20;        // 0x20
    u32 pad24;               // 0x24
    Eq1F01E0Ref* f28;        // 0x28
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern void ${s3}(void* obj);
extern char ${s4};
extern char ${s5};
extern char ${s6};
extern char ${s7};
extern void* ${s8}(void* slot);
extern void ${s9}(void* block, void* chunk);
extern void ${s10}(void* obj);
}

static void eq1f01e0_release(Eq1F01E0Ref* r) {
    if (r != 0) {
        u32 n = r->refs - 1;
        r->refs = n;
        if ((n & 0x7FFFFF) == 0) {
            ${s3}(r);
        }
    }
}

extern "C" void* ${name}(void* self_, short flags) {
    Eq1F01E0Obj* self = (Eq1F01E0Obj*)self_;
    if (self == 0) {
        return 0;
    }
    self->vt = (u32)&${s1};
    if (self != 0) {
        self->vt = (u32)&${s2};
        if ((char*)self + 0x28 != 0) {
            eq1f01e0_release(self->f28);
        }
        if (self != 0) {
            self->vt = (u32)&${s4};
            if ((char*)self + 0x20 != 0) {
                eq1f01e0_release(self->f20);
            }
            if (self != 0) {
                self->vt = (u32)&${s5};
                if ((char*)self + 0x1C != 0) {
                    eq1f01e0_release(self->f1C);
                }
                if (self != 0) {
                    self->vt = (u32)&${s6};
                    if ((char*)self + 0x10 != 0) {
                        eq1f01e0_release(self->f10);
                    }
                    if ((char*)self + 0xC != 0) {
                        eq1f01e0_release(self->fC);
                    }
                    if (self != 0) {
                        self->vt = (u32)&${s7};
                        if ((char*)self + 8 != 0 && self->f8 != 0) {
                            Eq1F01E0Ref* h = (Eq1F01E0Ref*)${s8}(&self->f8);
                            u32 n = h->refs - 1;
                            h->refs = n;
                            if (n == 0) {
                                ${s9}((void*)h->f0, h);
                            }
                        }
                    }
                }
            }
        }
    }
    if (flags > 0) {
        ${s10}(self);
    }
    return self;
}
