//@ group: fn_1_27A72C
//@ reference: fn_1_27A72C
// 216 B, 2 copies. Selection sort over 0x18-byte elements, descending by the
// key reached through each element's word 0: n-1 passes, each scanning
// begin+1..end for the largest key and moving it to begin. The move copies
// only words 0, 8, 0xC and 0x10 (retail loads three doubles and stores their
// high words back), and it is skipped when the largest is already at begin.
// No symbol references.
#include "rel/twins.h"

struct Eq27A72CElem {
    u32* key;           // 0x00
    u8 pad4[0x14];
};

extern "C" void ${name}(Eq27A72CElem* begin, Eq27A72CElem* end) {
    if (begin == end) {
        return;
    }
    Eq27A72CElem* last = end - 1;
    u32 ctr = (u32)(((char*)end - 1 - (char*)begin) / 0x18);
    if (begin >= last) {
        return;
    }
    do {
        Eq27A72CElem* best = begin;
        if (begin != end) {
            Eq27A72CElem* it = begin + 1;
            while (it != end) {
                if (*best->key < *it->key) {
                    best = it;
                }
                it++;
            }
        }
        if (best != begin) {
            u32 t0 = *(u32*)((char*)best + 0);
            u32 t8 = *(u32*)((char*)best + 8);
            u32 tC = *(u32*)((char*)best + 0xC);
            u32 t10 = *(u32*)((char*)best + 0x10);
            *(u32*)((char*)best + 0) = *(u32*)((char*)begin + 0);
            *(u32*)((char*)best + 8) = *(u32*)((char*)begin + 8);
            *(u32*)((char*)best + 0xC) = *(u32*)((char*)begin + 0xC);
            *(u32*)((char*)best + 0x10) = *(u32*)((char*)begin + 0x10);
            *(u32*)((char*)begin + 0) = t0;
            *(u32*)((char*)begin + 8) = t8;
            *(u32*)((char*)begin + 0xC) = tC;
            *(u32*)((char*)begin + 0x10) = t10;
        }
        begin++;
    } while (--ctr);
}
