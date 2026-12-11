//@ group: fn_1_2734DC
//@ reference: fn_1_2734DC
// 504 B, 2 copies. Introspective sort over 8-byte elements: small ranges go to
// the insertion sort, otherwise two median candidates are picked with a shared
// %5 jitter counter (reset to -4 every five picks, guarded by a byte flag),
// the median of three is taken against the last element, and the partition is
// called with a key struct. When the pivot lands at the front the first and
// last elements are swapped and a second keyed partition runs; otherwise the
// smaller half is recursed and the loop continues on the larger one. The two
// key bytes are uninitialised stack bytes in retail (0xC(r1) and 8(r1)) and are
// reproduced as uninitialised locals.
#include "rel/twins.h"

struct Eq2734DCElem {
    u32 key;    // 0x0
    u32 val;    // 0x4
};

struct Eq2734DCKey {
    u8 flag;    // 0x0
    u32 ptr;    // 0x4
};

struct Eq2734DCBound {
    u32 f0;     // 0x0
    u8 flag;    // 0x4
    u32 f8;     // 0x8
};

extern "C" {
extern signed char ${s1};
extern s32 ${s2};
extern void ${s3}(Eq2734DCElem* first, Eq2734DCElem* last);
extern void ${s4}(Eq2734DCElem* a, Eq2734DCElem* b, Eq2734DCElem* c);
extern void* ${s5}(Eq2734DCElem* first, Eq2734DCElem* last, void* key);
extern void* ${s6}(Eq2734DCElem* first, Eq2734DCElem* last, void* key);
extern void ${s7}(Eq2734DCElem* first, Eq2734DCElem* last);
}

extern "C" void ${name}(Eq2734DCElem* first, Eq2734DCElem* last) {
    u8 junkA;   // retail reads 0xC(r1), never written
    u8 junkB;   // retail reads 8(r1), never written
    s32 n = last - first;
    while (n > 1) {
        if (n <= 20) {
            ${s3}(first, last);
            return;
        }
        if (${s1} == 0) {
            ${s2} = -4;
            ${s1} = 1;
        }
        s32 v = ${s2};
        ${s2} = v + 1;
        Eq2734DCElem* p1 = first + (n / 4 + v % 5);
        if (${s2} >= 5) {
            ${s2} = -4;
        }
        v = ${s2};
        ${s2} = v + 1;
        Eq2734DCElem* p2 = first + (3 * n / 4 + v % 5);
        if (${s2} >= 5) {
            ${s2} = -4;
        }
        Eq2734DCElem* piv = last - 1;
        ${s4}(p1, p2, piv);
        Eq2734DCKey key;
        key.flag = junkA;
        key.ptr = (u32)piv;
        Eq2734DCElem* mid = (Eq2734DCElem*)${s5}(first, piv, &key);
        if (mid == first) {
            Eq2734DCElem tmp = *mid;
            *mid = *piv;
            *piv = tmp;
            Eq2734DCBound k2;
            k2.f0 = (u32)first;
            k2.flag = junkB;
            k2.f8 = (u32)first;
            first = (Eq2734DCElem*)${s6}(mid + 1, last, &k2.flag);
        } else if (mid - first < last - mid) {
            ${s7}(first, mid);
            first = mid;
        } else {
            ${s7}(mid, last);
            last = mid;
        }
        n = last - first;
    }
}
