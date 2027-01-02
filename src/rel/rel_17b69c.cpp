// REL unit .text 0x17B69C..0x17B6DC (fn_1_17B69C): calls vtable slot
// 0x50 on the object and returns whether its signed result is <= 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef signed long s32;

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
    virtual s32 slot50(); // +0x50
};

extern "C" bool fn_1_17B69C(Obj* obj) {
    return obj->slot50() <= 1;
}
