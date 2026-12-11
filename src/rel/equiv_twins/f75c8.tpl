//@ group: fn_1_F75C8
//@ reference: fn_1_F75C8
// 148 B, 2 copies. Member teardown: release the +0xC ref (count at +4, low 23
// bits decide the delete), clear it, repeat the release on the cleared slot
// (retail re-tests after the store; the second release is unreachable), then
// run the base teardown.
#include "rel/twins.h"

struct EqF75C8Ref {
    u32 f0;     // 0x00
    u32 refs;   // 0x04
};

struct EqF75C8Self {
    char pad[0xC];
    EqF75C8Ref* fC;   // 0x0C
};

extern "C" {
extern void ${s1}(void* p);
extern void ${s2}(void* self);
}

extern "C" void ${name}(EqF75C8Self* self) {
    if (self != 0) {
        EqF75C8Ref** slot = &self->fC;
        if (*slot != 0) {
            EqF75C8Ref* r = *slot;
            r->refs--;
            if ((r->refs & 0x7FFFFF) == 0) {
                ${s1}(r);
            }
        }
        *slot = 0;
        if (*slot != 0) {
            EqF75C8Ref* r = *slot;
            r->refs--;
            if ((r->refs & 0x7FFFFF) == 0) {
                ${s1}(r);
            }
        }
        ${s2}(self);
    }
}
