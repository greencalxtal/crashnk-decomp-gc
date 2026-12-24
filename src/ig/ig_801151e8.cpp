// Engine unit .text 0x801151E8..0x801152A8: allocates the object held at +0x34
// and resets the traversal. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Ref : igRef<igObject> {
    Ref& operator=(const Ref& o) {
        igObject* p = o._p;
        if (p)
            p->addRef();
        if (_p)
            _p->release();
        _p = p;
        return *this;
    }
};

struct Self {
    igU8 _00[0x34];
    Ref _34;
};

extern "C" {
void fn_80058A54(void* self);
void* fn_8005A8B4(void* self);
Ref fn_800B0918(void* pool);
void fn_801152A8(void* self);
}

extern "C" void fn_801151E8(Self* self) {
    fn_80058A54(self);
    self->_34 = fn_800B0918(fn_8005A8B4(self));
    fn_801152A8(self);
}
