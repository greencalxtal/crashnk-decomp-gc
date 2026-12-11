//@ group: fn_1_2787CC
//@ reference: fn_1_2787CC
// 1228 B, 2 copies. Introsort over 24-byte elements (six words; the swaps
// move only words 0, 8, 0xC and 0x10, the other two are padding mwcc skips).
// The key of an element is the first word of the object its first word points
// to. Small ranges (<= 0x14 elements) go to the insertion sort; a static
// counter cycling -4..4 jitters the two median-of-three probes at count/4 and
// 3*count/4. The partition is descending (elements whose key is above the
// pivot move to the front); when the left side comes out empty it first swaps
// the pivot to the front and rescans for the equal run. The smaller side is
// recursed into and the other is handled by the outer loop.
#include "rel/twins.h"

struct Eq2787CCElem {
    void* obj;   // 0x00: points to an object whose first word is the key
    u32 pad4;    // 0x04
    u32 f8;      // 0x08
    u32 fC;      // 0x0C
    u32 f10;     // 0x10
    u32 pad14;   // 0x14
};

extern "C" {
extern u8 ${s1};     // depth-limit initialised flag
extern s32 ${s2};    // depth-limit jitter counter
extern void ${s3}(Eq2787CCElem* begin, Eq2787CCElem* end, u8* threshold);
extern void ${s4}(Eq2787CCElem* a, Eq2787CCElem* b, Eq2787CCElem* c,
                  u8 threshold);
}

static u32 eq2787cc_key(Eq2787CCElem* e) {
    return *(u32*)*(void**)e;
}

static void eq2787cc_swap(Eq2787CCElem* a, Eq2787CCElem* b) {
    void* t0 = a->obj;
    u32 t8 = a->f8;
    u32 tC = a->fC;
    u32 t10 = a->f10;
    a->obj = b->obj;
    a->f8 = b->f8;
    a->fC = b->fC;
    a->f10 = b->f10;
    b->obj = t0;
    b->f8 = t8;
    b->fC = tC;
    b->f10 = t10;
}

extern "C" void ${name}(Eq2787CCElem* begin, Eq2787CCElem* end,
                        u8* threshold) {
    for (;;) {
        s32 count = end - begin;
        if (count <= 1) {
            return;
        }
        if (count <= 0x14) {
            u8 t = *threshold;
            ${s3}(begin, end, &t);
            return;
        }
        if (${s1} == 0) {
            ${s2} = -4;
            ${s1} = 1;
        }
        s32 c1 = ${s2};
        ${s2} = c1 + 1;
        if (${s2} >= 5) {
            ${s2} = -4;
        }
        s32 i1 = count / 4 + c1 % 5;
        s32 c2 = ${s2};
        ${s2} = c2 + 1;
        if (${s2} >= 5) {
            ${s2} = -4;
        }
        s32 i2 = (3 * count) / 4 + c2 % 5;
        u8 t = *threshold;
        ${s4}(begin + i1, begin + i2, end - 1, t);

        Eq2787CCElem* pivot = end - 1;
        u32 pk = eq2787cc_key(pivot);
        Eq2787CCElem* l = begin;
        Eq2787CCElem* r = pivot;
        while (pk < eq2787cc_key(l)) {
            l++;
        }
        do {
            r--;
            if (r == l) {
                break;
            }
        } while (pk >= eq2787cc_key(r));
        for (;;) {
            if (l >= r) {
                break;
            }
            eq2787cc_swap(l, r);
            l++;
            pk = eq2787cc_key(pivot);
            while (pk < eq2787cc_key(l)) {
                l++;
            }
            do {
                r--;
            } while (pk >= eq2787cc_key(r));
        }

        if (l == begin) {
            eq2787cc_swap(l, pivot);
            l++;
            u32 firstKey = eq2787cc_key(begin);
            u32 lastKey = eq2787cc_key(end - 1);
            if (lastKey >= firstKey) {
                while (l != end && eq2787cc_key(l) >= firstKey) {
                    l++;
                }
                if (l < r) {
                    eq2787cc_swap(l, r);
                }
            }
            if (l < r) {
                for (;;) {
                    u32 fk = eq2787cc_key(begin);
                    while (eq2787cc_key(l) >= fk) {
                        l++;
                    }
                    do {
                        r--;
                    } while (eq2787cc_key(r) < fk);
                    if (l >= r) {
                        break;
                    }
                    eq2787cc_swap(l, r);
                }
            }
            begin = l;
        } else {
            s32 left = l - begin;
            s32 right = end - l;
            if (left < right) {
                u8 t2 = *threshold;
                ${s5}(begin, l, &t2);
                begin = l;
            } else {
                u8 t2 = *threshold;
                ${s5}(l, end, &t2);
                end = l;
            }
        }
    }
}
