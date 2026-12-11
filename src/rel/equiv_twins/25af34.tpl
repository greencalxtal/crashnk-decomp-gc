//@ group: fn_1_25AF34
//@ reference: fn_1_25AF34
// 128 B, 4 copies. Element release: takes the pointer out of the reference
// argument, and if it is the cached pointer at +0xC it re-resolves the
// reference (fn_1_23A7E4) and refreshes the cache from it. Then detaches the
// pointer from the owner (fn_1_23AEB0 with the +4 word), releases it
// (fn_1_236D24) and decrements the count at +0.
#include "rel/twins.h"

struct Eq25AF34Self {
    u32 f0;         // 0x00 count
    void* f4;       // 0x04
    u8 pad8[4];
    void* fC;       // 0x0C cached pointer
};

struct Eq25AF34Ref {
    void* f0;       // 0x00
};

extern "C" {
extern void ${s1}(Eq25AF34Ref* ref);
extern void ${s2}(void* p, void* owner);
extern void ${s3}(void* p);
}

extern "C" void ${name}(Eq25AF34Self* self, Eq25AF34Ref* ref) {
    void* p = ref->f0;
    if (p == self->fC) {
        ${s1}(ref);
        self->fC = ref->f0;
    }
    ${s2}(p, self->f4);
    ${s3}(p);
    self->f0--;
}
