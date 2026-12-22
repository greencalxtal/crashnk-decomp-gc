//@ group: fn_1_20E1D0
//@ reference: fn_1_20E1D0
// 9 copies, 184 B. Calls ${s1}, takes a reference from ${s2}, makes sure the
// global ${s3} is initialised (state bit 2 of +0x24), hands the reference, the
// global and ${s5} to ${s6}, then releases the reference (count at +4, low 23
// bits) through ${s7} and clears it. Retail also has an unreachable release
// tail at 0x20E264..0x20E270 (a folded second temporary): it is never branched
// to and is not reproduced.
#include "rel/twins.h"

struct Eq20E1D0Global {
    u8 pad0[0x24];
    u32 state;      // 0x24
};

struct Eq20E1D0Ref {
    u32 pad0;       // 0x00
    u32 refs;       // 0x04
};

extern "C" {
extern void* ${s3};
extern void* ${s1}();
extern void* ${s2}(void*);
extern void ${s4}();
extern void ${s5}();
extern void ${s6}(void*, void*, void*);
extern void ${s7}(void*);
}

extern "C" void ${name}() {
    Eq20E1D0Ref* h;
    h = (Eq20E1D0Ref*)${s2}(${s1}());
    if (${s3} == 0 || (((Eq20E1D0Global*)${s3})->state & 4) == 0) {
        ${s4}();
    }
    ${s6}(h, ${s3}, (void*)${s5});
    if (h != 0) {
        u32 refs = h->refs - 1;
        h->refs = refs;
        if ((refs & 0x7FFFFF) == 0) {
            ${s7}(h);
        }
    }
    h = 0;
}
