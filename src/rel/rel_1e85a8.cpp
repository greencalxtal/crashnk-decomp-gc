// REL unit .text 0x1E85A8..0x1E861C: applies a material colour setup, the
// object's own values or the global defaults.
#include "rel/vv_particle.h"

extern "C" {
void fn_800E6224(void* material, s32 idx, s32 a, s32 b, s32 c, s32 d);
extern s32 lbl_1_bss_56BA0;
extern s32 lbl_1_data_2A3B0[];
}

struct Setup1E85A8 {
    u8 pad0[0xC];
    s32 v[4];      // +0x0C
    u8 useOwn;     // +0x1C
};

extern "C" void fn_1_1E85A8(Setup1E85A8* self, void* material) {
    s32* defaults = lbl_1_data_2A3B0;
    if (self->useOwn) {
        fn_800E6224(material, 0, self->v[0], self->v[1], self->v[2], self->v[3]);
    } else {
        fn_800E6224(material, 0, lbl_1_bss_56BA0, defaults[0], defaults[1], defaults[2]);
    }
}
