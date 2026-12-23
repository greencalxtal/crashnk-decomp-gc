// REL unit .text 0x1F2C5C..0x1F2E10: create function of vvParticleArray
// (vtable lbl_1_data_2BD00, size 0xF4). Names are local placeholders.
#include "rel/vv_fx_obj.h"

extern "C" {
extern void* lbl_80210424[];
extern void* lbl_1_data_2BD00[];
extern const float lbl_1_rodata_17470;
}

struct ArrayBase : ObjBase {
    RefT r8;                     // 0x08
    u32 padC[7];
    RefT r28, r2C, r30;          // 0x28
    u32 pad34[4];
    RefT r44;                    // 0x44
    u32 pad48[(0x70 - 0x48) / 4];
    ArrayBase() {
        vt = lbl_80210424;
        r8.p = 0;
        r28.p = 0;
        r2C.p = 0;
        r30.p = 0;
        r44.p = 0;
    }
    ~ArrayBase() { vt = lbl_80210424; }
};
struct ParticleArray : ArrayBase {
    float f70;  // 0x70
    u32 pad74[(0xF4 - 0x74) / 4];
    ParticleArray() {
        vt = lbl_1_data_2BD00;
        f70 = lbl_1_rodata_17470;
    }
    ~ParticleArray() { vt = lbl_1_data_2BD00; }
};

VV_CREATE(fn_1_1F2C5C, ParticleArray)
