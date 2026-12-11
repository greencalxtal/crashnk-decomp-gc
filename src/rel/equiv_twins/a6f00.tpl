//@ group: fn_1_A6F00
//@ reference: fn_1_A6F00
// 148 B, 3 copies. Constructor: two vtable installs (the second wins), the
// second argument at +4 and the rodata float at +8; then a three-argument
// probe, and when it reports false the +8 float is recomputed by the second
// helper. Returns self.
#include "rel/twins.h"

struct EqA6F00Self {
    void* vt;       // 0x00
    void* f4;       // 0x04
    float f8;       // 0x08
};

extern "C" {
extern char ${s1};
extern float ${s2};
extern char ${s3};
extern int ${s4}(void* a, void* b, void* c);
extern float ${s5}(void* a, void* b, void* c);
}

extern "C" EqA6F00Self* ${name}(EqA6F00Self* self, void* a2, void* a3,
                               void* a4, void* a5, void* a6, void* a7) {
    self->vt = &${s1};
    self->vt = &${s3};
    self->f4 = a2;
    self->f8 = ${s2};
    if ((u8)${s4}(a3, a4, a5) == 0) {
        self->f8 = ${s5}(a3, a4, a5);
    }
    return self;
}
