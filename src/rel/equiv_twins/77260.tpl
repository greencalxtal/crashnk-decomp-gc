//@ group: fn_1_77260
//@ reference: fn_1_77260
// 172 B, 2 copies. Destructor: install the ${s1} vtable pair (+0xC and +4 =
// ${s1}+8), release the +0x24 and +0x28 members through the allocator's vtable
// +0x2C slot, tear the +4 base down with ${s2}(&this->4, 0), and free the
// object with ${s3} when the short flags argument is positive.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
void ${s2}(void* p, int flag);
void ${s3}(void* p);
}

struct Eq77260Alloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void release(void* p);   // vtable +0x2C
};

struct Eq77260 {
    Eq77260Alloc* alloc;  // 0x00
    void* vt4;            // 0x04
    void* f8;             // 0x08
    void* vtC;            // 0x0C
    char pad[0x24 - 0x10];
    void* f24;            // 0x24
    void* f28;            // 0x28
};

extern "C" Eq77260* ${name}(Eq77260* self, short flags) {
    if (self != 0) {
        self->vtC = &${s1};
        self->vt4 = (char*)&${s1} + 8;
        if (self->f24 != 0) {
            self->alloc->release(self->f24);
        }
        if (self->f28 != 0) {
            self->alloc->release(self->f28);
        }
        ${s2}(&self->vt4, 0);
        if (flags > 0) {
            ${s3}(self);
        }
    }
    return self;
}
