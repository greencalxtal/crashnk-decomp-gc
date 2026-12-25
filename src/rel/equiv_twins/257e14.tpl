//@ group: fn_1_257E14
//@ reference: fn_1_257E14
// 244 B, 3 copies. Destructor chain: first vtable install, a virtual call
// through slot 0xC of that vtable, fn_1_2A6B1C(self, 1), then three more
// vtable installs, the same call again, the +8 subobject destruction (three
// identical null tests collapsed to one), the final vtable and the flagged
// finaliser with 0x11. Returns self.
#include "rel/twins.h"

struct Eq257E14Vt {
    virtual void v0();
    virtual void v1();      // vtable +0x0C (mwcc puts 2 entries before the first)
};

struct Eq257E14Obj {
    Eq257E14Vt* vt; // 0x00
    void* f4;       // 0x04
    u8 pad8[8];
};

extern "C" {
extern char ${s1};
extern void ${s2}(Eq257E14Obj* self, int one);
extern char ${s3};
extern char ${s4};
extern char ${s5};
extern void ${s6}(void* p, int zero);
extern char ${s7};
extern void ${s8}(Eq257E14Obj* self, void* p, int n);
}

extern "C" Eq257E14Obj* ${name}(Eq257E14Obj* self, short flag) {
    if (self != 0) {
        self->vt = (Eq257E14Vt*)&${s1};
        ((Eq257E14Vt*)self)->v1(); // self holds the vtable itself, one load
        ${s2}(self, 1);
        if (self != 0) {
            self->vt = (Eq257E14Vt*)&${s3};
            self->vt = (Eq257E14Vt*)&${s4};
            self->vt = (Eq257E14Vt*)&${s5};
            ${s2}(self, 1);
            if ((u8*)self + 8 != 0) {
                ${s6}((u8*)self + 8, 0);
            }
            self->vt = (Eq257E14Vt*)&${s7};
        }
        if (flag > 0) {
            ${s8}(self, self->f4, 0x11);
        }
    }
    return self;
}
