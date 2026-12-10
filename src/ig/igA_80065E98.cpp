// Engine unit .text 0x80065E98..0x8006619C: constructor and destructor of a
// 0x48-byte igObject subclass (2 functions). fn_80065E98 allocates the object,
// constructs the igObject base, installs the vtable, clears eleven fields,
// takes the default-value slot and destroys the temporary; fn_80065F34 is the
// destructor, releasing the fields in reverse order and deleting the object
// when the flag is positive. Reconstructed from the retail disassembly; every
// call's arguments were traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FBC58[];
}

class Sub : public igObject {
public:
    void* f08;         // 8
    void* f0C;         // 0xC
    igStringRef f10;   // 0x10
    igStringRef f14;   // 0x14
    void* f18;         // 0x18
    void* f1C;         // 0x1C
    void* f20;         // 0x20
    void* f24;         // 0x24
    void* f28;         // 0x28
    void* f2C;         // 0x2C
    void* f30;         // 0x30
    void* f34;         // 0x34
    void* f38;         // 0x38
    void* f3C;         // 0x3C
};

extern "C" void* fn_80065F34(Sub* self, int flags);

extern "C" void* fn_80065E98() {
    Sub* o = (Sub*)igObject::operator new(0x48, 0);
    if (o) {
        o = (Sub*)::new ((void*)o) igObject();
        *(void**)o = lbl_801FBC58;
        o->f08 = 0;
        o->f0C = 0;
        o->f10._p = 0;
        o->f14._p = 0;
        o->f1C = 0;
        o->f20 = 0;
        o->f28 = 0;
        o->f2C = 0;
        o->f34 = 0;
        o->f38 = 0;
        o->f3C = 0;
    }
    void* v = *(void**)((char*)o + lbl_802329D0->_390);
    fn_80065F34(o, 1);
    return v;
}

extern "C" void* fn_80065F34(Sub* self, int flags) {
    if (self) {
        *(void**)self = lbl_801FBC58;
        if (self->f3C)
            ((igObject*)self->f3C)->release();
        if (self->f38)
            ((igObject*)self->f38)->release();
        if (self->f34)
            ((igObject*)self->f34)->release();
        if (self->f2C)
            ((igObject*)self->f2C)->release();
        if (self->f28)
            ((igObject*)self->f28)->release();
        if (self->f20)
            ((igObject*)self->f20)->release();
        if (self->f1C)
            ((igObject*)self->f1C)->release();
        self->f14.~igStringRef();
        self->f10.~igStringRef();
        if (self->f0C)
            ((igObject*)self->f0C)->release();
        if (self->f08)
            ((igObject*)self->f08)->release();
        if ((short)flags > 0)
            igObject::operator delete(self);
    }
    return self;
}
