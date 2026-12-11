//@ group: fn_1_2431E8
//@ reference: fn_1_2431E8
// 84 B, 3 copies. Singleton release: if the global object exists, call its
// vtable slot +0x8 with 1, then clear the global pointer.
#include "rel/twins.h"

extern "C" {
extern char ${s1};   // storage: its first word is the singleton pointer
}

// mwcc puts two hidden slots (the destructors) before the declared virtuals,
// so the first declared one is at vtable +0x08.
struct Eq2431E8Vt {
    virtual void release(int flag);   // vtable +0x08
};

struct Eq2431E8Obj {
    Eq2431E8Vt* vt;   // 0x00
};

extern "C" void ${name}() {
    Eq2431E8Obj* o = *(Eq2431E8Obj**)&${s1};
    if (o != 0) {
        o->vt->release(1);
        *(Eq2431E8Obj**)&${s1} = 0;
    }
}
