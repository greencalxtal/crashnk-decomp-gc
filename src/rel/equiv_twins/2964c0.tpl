//@ group: fn_1_2964C0
//@ reference: fn_1_2964C0
// 192 B, 2 copies. Destructor chain: stores three base vtables at +0 (each
// preceded by retail's redundant null test), runs the third base's destructor
// body with (this, 1), destroys the member at +8 with (member, 0), stores the
// final vtable, then frees with (this, this->4, 0xD) when (short)flags > 0.
// Returns this.
#include "rel/twins.h"

extern "C" {
extern char ${s1};
extern char ${s2};
extern char ${s3};
extern void ${s4}(void* self, int one);
extern void ${s5}(void* member, int zero);
extern char ${s6};
extern void ${s7}(void* self, u32 mem, int kind);
}

struct Eq2964C0 {
    void* vt;   // 0x00
    u32 f4;     // 0x04
    u8 f8;      // 0x08
};

extern "C" Eq2964C0* ${name}(Eq2964C0* self, short flags) {
    if (self != 0) {
        self->vt = &${s1};
        self->vt = &${s2};
        self->vt = &${s3};
        ${s4}(self, 1);
        ${s5}((char*)self + 8, 0);
        self->vt = &${s6};
        if (flags > 0) {
            ${s7}(self, self->f4, 0xD);
        }
    }
    return self;
}
