// main_rel unit .text 0x1E3118-0x1E32C4

#include "rel/vv_particle.h"

extern "C" {
extern char lbl_1_data_297D0[];
extern char lbl_1_data_29780[];
}

// Three handles (+8 +C +10) plus two in the derived class (+28 +2C).
struct AspectBase : ObjBase {
    RefT r8, rC, r10;
    AspectBase() {
        vt = (void**)lbl_1_data_297D0;
        r8.p = 0;
        rC.p = 0;
        r10.p = 0;
    }
    ~AspectBase() { vt = (void**)lbl_1_data_297D0; }
};

struct DefaultAspect : AspectBase {
    u8 pad14[0x14];
    RefT r28, r2C;
    DefaultAspect() {
        vt = (void**)lbl_1_data_29780;
        r28.p = 0;
        r2C.p = 0;
    }
    ~DefaultAspect() { vt = (void**)lbl_1_data_29780; }
};

extern "C" u32 fn_1_1E3118() {
    DefaultAspect* obj = new DefaultAspect;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
