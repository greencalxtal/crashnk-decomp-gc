//@ group: fn_1_61130
//@ reference: fn_1_61130
// 156 B, 2 copies. Clear two ref members at +0xCC and +0xD0 of the object
// reached through the argument: release each (low 23 bits of +4 decide the
// delete), zero it, reload the owner before the second one; returns 1. The
// first argument is unused.
#include "rel/twins.h"

struct Eq61130Ref {
    u32 f0;     // 0x00
    u32 refs;   // 0x04
};

struct Eq61130Self {
    char pad[0xCC];
    Eq61130Ref* fCC;   // 0xCC
    Eq61130Ref* fD0;   // 0xD0
};

extern "C" {
extern void ${s1}(void* p);
}

static void eq61130_release(Eq61130Ref* r) {
    r->refs--;
    if ((r->refs & 0x7FFFFF) == 0) {
        ${s1}(r);
    }
}

extern "C" int ${name}(void* unused, Eq61130Self** owner) {
    Eq61130Self* s = *owner;
    if (s->fCC != 0) {
        eq61130_release(s->fCC);
    }
    s->fCC = 0;
    s = *owner;
    if (s->fD0 != 0) {
        eq61130_release(s->fD0);
    }
    s->fD0 = 0;
    return 1;
}
