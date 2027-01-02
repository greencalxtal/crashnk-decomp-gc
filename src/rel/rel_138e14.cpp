// REL unit .text 0x138E14..0x138E64 (inside auto/tu_138d64): creates the
// default object through fn_8006666C and calls its virtual slot 0x50 on a
// stack temporary, then returns self.
//
// The slot returns a 16-byte struct, so the caller passes the temporary's
// address in r3 and the object in r4.

#include "ig/ig_vtable_header.h"

typedef unsigned int u32;

extern "C" {
void* fn_8006666C(int);
}

struct Tmp {
    u32 w[4];
};

struct Obj {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual Tmp slot50(); // +0x50
};

extern "C" void* fn_1_138E14(char* self) {
    *(void**)self = fn_8006666C(0);
    Obj* obj = *(Obj**)self;
    obj->slot50();
    return self;
}
