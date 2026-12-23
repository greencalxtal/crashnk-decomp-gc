// main_rel unit .text 0x212B14-0x212DD4
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#include "rel/vv_particle.h"

extern "C" {
extern char lbl_1_data_3070C[];
extern char lbl_1_data_308E4[];
}

#pragma always_inline on
struct ContextA : ObjBase {
    u32 f8;
    RefT rC, r10, r14, r18, r1C, r20, r24;
    u8 pad28[0x34 - 0x28];
    ContextA() {
        vt = (void**)lbl_1_data_3070C;
        f8 = 0;
        rC.p = 0;
        r10.p = 0;
        r14.p = 0;
        r18.p = 0;
        r1C.p = 0;
        r20.p = 0;
        r24.p = 0;
    }
    ~ContextA() { vt = (void**)lbl_1_data_3070C; }
};

struct ContextB : ContextA {
    RefT r34, r38;
    u8 pad3C[0x411C - 0x3C];
    ContextB() {
        vt = (void**)lbl_1_data_308E4;
        r34.p = 0;
        r38.p = 0;
    }
    ~ContextB(); // out of line: retail __dt at 0x212BB8
};

extern "C" s32 fn_1_212B14() {
    ContextB* p = new ContextB;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}

ContextB::~ContextB() { vt = (void**)lbl_1_data_308E4; }
