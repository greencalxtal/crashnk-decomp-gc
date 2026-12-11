//@ group: fn_1_2430B8
//@ reference: fn_1_2430B8
// 228 B, 3 copies. Container teardown: installs the vtable, walks the
// pointer array at +0xFC up to +0xF8 elements calling vtable slot +8 with
// (element, 1) on every non-null element (the bound is reloaded each
// iteration, as retail does), releases the array (four identical null tests
// of the +0xF4 subobject collapse to one), runs fn_1_23FC38(self, 0) and, for
// a positive short flag, the finaliser with the +4 word and 0x1A.
#include "rel/twins.h"

struct Eq2430B8ElemVt {
    virtual void v0();
    virtual void v1();
    virtual void v2(int one);   // vtable +0x08
};

struct Eq2430B8Elem {
    Eq2430B8ElemVt* vt;     // 0x00
};

struct Eq2430B8Self {
    void* vt;               // 0x00
    void* f4;               // 0x04
    u8 pad8[0xEC];
    u8 padF4[4];            // 0xF4 subobject
    u32 fF8;                // 0xF8 element count
    Eq2430B8Elem** fFC;     // 0xFC element array
};

extern "C" {
extern char ${s1};
extern void ${s2}(void* p);
extern void ${s3}(Eq2430B8Self* self, int zero);
extern void ${s4}(Eq2430B8Self* self, void* p, int n);
}

extern "C" Eq2430B8Self* ${name}(Eq2430B8Self* self, short flag) {
    if (self != 0) {
        self->vt = &${s1};
        Eq2430B8Elem** p = self->fFC;
        while (p < self->fFC + self->fF8) {
            Eq2430B8Elem* e = *p;
            if (e != 0) {
                e->vt->v2(1);
            }
            p++;
        }
        if ((u8*)self + 0xF4 != 0 && self->fFC != 0) {
            ${s2}(self->fFC);
        }
        ${s3}(self, 0);
        if (flag > 0) {
            ${s4}(self, self->f4, 0x1A);
        }
    }
    return self;
}
