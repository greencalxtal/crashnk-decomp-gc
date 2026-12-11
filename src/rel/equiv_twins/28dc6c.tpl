//@ group: fn_1_28DC6C
//@ reference: fn_1_28DC6C
// 224 B, 4 copies. Destructor chain: three vtable installs, fn_1_2A6B1C(self, 1),
// a fourth vtable install with the same call again, the +8 subobject
// destruction (three identical null tests collapsed to one), the final vtable
// and, for a positive short flag, the finaliser with the +4 word and 8.
// Returns self.
#include "rel/twins.h"

struct Eq28DC6CObj {
    void* vt;       // 0x00
    void* f4;       // 0x04
    u8 pad8[8];
};

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern void ${s4}(Eq28DC6CObj* self, int one);
extern char ${s5};
extern void ${s6}(void* p, int zero);
extern char ${s7};
extern void ${s8}(Eq28DC6CObj* self, void* p, int n);
}

extern "C" Eq28DC6CObj* ${name}(Eq28DC6CObj* self, short flag) {
    if (self != 0) {
        self->vt = &${s1};
        self->vt = &${s2};
        self->vt = &${s3};
        ${s4}(self, 1);
        if (self != 0) {
            self->vt = &${s5};
            ${s4}(self, 1);
            if ((u8*)self + 8 != 0) {
                ${s6}((u8*)self + 8, 0);
            }
            self->vt = &${s7};
        }
        if (flag > 0) {
            ${s8}(self, self->f4, 8);
        }
    }
    return self;
}
