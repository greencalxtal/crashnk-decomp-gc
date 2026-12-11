//@ group: fn_1_2483C0
//@ reference: fn_1_2483C0
// 164 B, 2 copies. Constructor: install a vtable then a second one over it,
// clear +8/+0xC/+0x10, then push two values (one per factory call) through the
// +8 vector with count at +0xC and array at +0x10; returns self.
#include "rel/twins.h"

struct Eq2483C0Self {
    void* f0;    // 0x00
    void* f4;    // 0x04
    void* f8;    // 0x08
    s32 fC;      // 0x0C
    u32* f10;    // 0x10
};

extern "C" {
extern char ${s1}[];   // first vtable
extern char ${s2}[];   // second vtable
extern u32 ${s3}();
extern void ${s4}(void* vec, u32* slot, int n, u32* value);
extern u32 ${s5}();
}

extern "C" Eq2483C0Self* ${name}(Eq2483C0Self* self) {
    self->f0 = ${s1};
    self->f0 = ${s2};
    self->f8 = 0;
    self->fC = 0;
    self->f10 = 0;
    u32 v = ${s3}();
    ${s4}(&self->f8, self->f10 + self->fC * 4, 1, &v);
    u32 w = ${s5}();
    ${s4}(&self->f8, self->f10 + self->fC * 4, 1, &w);
    return self;
}
