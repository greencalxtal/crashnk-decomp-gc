#ifndef REL_VV_LIGHT_H
#define REL_VV_LIGHT_H

// Shared helpers of the VV light state classes (REL .text 0x22BAE0..0x22CC40).
// Names are placeholders: only offsets, vtable addresses and call targets are
// verified from the retail code.

#include "rel/vv_particle.h"

// Meta registry pool of these classes (same guard pattern as Pool5F900).
struct Pool604D8 {
    u8 pad0[0x449];
    u8 flag;    // 0x449
    s8 guard;   // 0x44A
    u8 pad44B[0x470 - 0x44B];
    Rt* slots[16];    // 0x470
};
extern "C" Pool604D8 lbl_1_bss_604D8;
static inline void metaOnce604D8(Pool604D8* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

// Handle to a block with a {memory, refcount} header 8 bytes before the data.
struct ArrHdr {
    void* mem;
    s32 rc;
};
extern "C" {
ArrHdr* fn_1_19FE2C(void* handle);
void fn_8006BD54(void* mem, void* header);
extern void* lbl_1_data_1E2F8[];
}

static inline ArrHdr* arrHdr(u8* p) { return (ArrHdr*)(p - 8); }
static inline void arrRelease(ArrHdr* h) {
    if (--h->rc == 0) fn_8006BD54(h->mem, h);
}

struct ArrHandle {
    u8* p;
    ~ArrHandle() {
        if (p) arrRelease(arrHdr(p));
    }
};
// Same handle where retail calls the header getter out of line.
struct ArrHandleOut {
    u8* p;
    ~ArrHandleOut() {
        if (p) arrRelease(fn_1_19FE2C(this));
    }
};

#endif
