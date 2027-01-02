// REL unit .text 0x6C4C..0x6CD0 (inside auto/tu_6bd4): destructor of the boot
// object: release the +0x5DCC child through its vtable, notify and delete self
// when the flags are positive.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

// Placeholder class: v2C sits at vtable +0x2C (9 dummies before it).
#include "ig/ig_vtable_header.h"

struct ReleaseVt {
    IG_MWCC_VT_HEADER();
    virtual void vd08();
    virtual void vd0C();
    virtual void vd10();
    virtual void vd14();
    virtual void vd18();
    virtual void vd1C();
    virtual void vd20();
    virtual void vd24();
    virtual void vd28();
    virtual void v2C(char* object);
};

extern "C" {
void fn_1_7164(char*);
void fn_1_138C70(char* obj, int mode);
void fn_1_17A8F4();
void fn_1_6BDC();
void fn_1_12B4C();
void fn_80006E00(char* self);

char* fn_1_6C4C(char* self, int flags);
}

char* fn_1_6C4C(char* self, int flags) {
    if (self != 0) {
        fn_1_7164(self);
        char* obj = *(char**)(self + 0x5DCC);
        fn_1_138C70(obj, -1);
        ((ReleaseVt*)*(char**)obj)->v2C(obj);
        fn_1_17A8F4();
        fn_1_6BDC();
        fn_1_12B4C();
        if ((short)flags > 0)
            fn_80006E00(self);
    }
    return self;
}
