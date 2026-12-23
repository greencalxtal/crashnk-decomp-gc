// REL unit .text 0x1DC894..0x1DCA70 (VV rendering: ripple storage instantiate).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/vv_sortable.h"

extern "C" {
extern void* lbl_1_data_28874[];
}

// Self-referencing list sentinel; needs no destructor.
struct ListHead {
    void* next;
    void* prev;
    void init() {
        next = 0;
        prev = 0;
        void* self = this;
        next = self;
        prev = self;
    }
};

struct RippleStorage : ChainC<StrFlat> {
    u8 pad20[0x44 - 0x20];
    ListHead a;    // 0x44
    ListHead b;    // 0x4C
    u8 pad54[0x5C - 0x54];
    RippleStorage() {
        vt = lbl_1_data_28874;
        a.init();
        b.init();
    }
    ~RippleStorage() {
        vt = lbl_1_data_28874;
        a.init();
        b.init();
    }
};

INSTANTIATE(fn_1_1DC894, RippleStorage)
