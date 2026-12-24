// REL unit .text 0x136A8C..0x136B4C: frees mem from whichever heap in the
// global list claims it. The owner whose vt58 accepts mem is the candidate;
// a later match with a greater key at +0xC replaces it.
#include "rel/block_heap.h"

extern "C" {
extern void* lbl_1_bss_48BA8;

void fn_1_136A8C(void* mem) {
    Heap* best = 0;
    for (Heap* n = (Heap*)lbl_1_bss_48BA8; n != 0; n = n->mNext) {
        if (!HEAP_VCALL(u8 (*)(void*, void*), n, 0x58)(n, mem)) continue;
        if (best == 0) {
            best = n;
            continue;
        }
        if (HEAP_VCALL(u8 (*)(void*, void*), best, 0x58)(best, n->mMem)) best = n;
    }
    if (best != 0) HEAP_VCALL(void (*)(void*, void*), best, 0x2C)(best, mem);
}
}
