//@ reference: fn_1_B76BC
// Destructor of a derived object: when self is non-null, installs the vtable
// at +4 (${s1}) and runs the base destructor ${s2}(self, 0); then releases
// the object owned at +0 through virtual slot 0x2C with self as argument
// (8 more copies).
#include "rel/twins.h"
struct TwinDtorBase;
struct TwinOwnedVt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void release(TwinDtorBase* self);  // 0x2C
};
struct TwinDtorBase {
    TwinOwnedVt* f0;    // 0x00
    void** vt;          // 0x04
};
extern "C" char ${s1};
extern "C" void ${s2}(TwinDtorBase* self, s32 flags);
extern "C" void ${name}(TwinDtorBase* self) {
    if (self != 0) {
        self->vt = (void**)&${s1};
        ${s2}(self, 0);
    }
    self->f0->release(self);
}
