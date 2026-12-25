//@ group: fn_1_27A2F4
//@ reference: fn_1_27A2F4
// 484 B, 2 copies. Three-element ordering helper on 0x14-byte elements whose
// first word points at a key: caches the three keys, compares c>a and b>c, and swaps
// whole elements (a,b), then (b,c) or (a,c), with one early-out; the compare
// results are the cached ones, not re-read after a swap. No symbol references.
#include "rel/twins.h"

struct Eq27A2F4Elem {
    u32* key;   // 0x00 points at the sort key
    u32 f4;     // 0x04 not swapped by retail
    u32 f8;     // 0x08
    u32 fC;     // 0x0C
    u32 f10;    // 0x10
};

static inline void Eq27A2F4Swap(Eq27A2F4Elem* a, Eq27A2F4Elem* b) {
    u32* key = a->key;
    u32 f8 = a->f8;
    u32 fC = a->fC;
    u32 f10 = a->f10;
    a->key = b->key;
    a->f8 = b->f8;
    a->fC = b->fC;
    a->f10 = b->f10;
    b->key = key;
    b->f8 = f8;
    b->fC = fC;
    b->f10 = f10;
}

extern "C" void ${name}(Eq27A2F4Elem* pa, Eq27A2F4Elem* pb, Eq27A2F4Elem* pc) {
    u32 ka = *pa->key;
    u32 kb = *pb->key;
    u32 kc = *pc->key;
    int c1 = kc > ka;
    int c2 = kb > kc;
    if (c1 == 0 && c2 == 0) {
        return;
    }
    if (c1 != 0 && c2 != 0) {
        Eq27A2F4Swap(pa, pb);
        return;
    }
    if (ka < kb) {
        Eq27A2F4Swap(pa, pb);
    }
    if (c1 == 0) {
        Eq27A2F4Swap(pb, pc);
    } else {
        Eq27A2F4Swap(pa, pc);
    }
}
