// main_rel unit .text 0xA880C-0xA8884

#include "rel/evt_a6560.h"

struct PathAction : Action {
    f32 unk8;       // 0x08
    f32 unkC;       // 0x0C
    f32 point[4];   // 0x10
};
extern "C" f32 lbl_1_rodata_14F78;
extern "C" void fn_1_94390(Kart* kart, void* callback, void* user, f32 x, f32 y, f32 z);
extern "C" void fn_1_A8860(PathAction* self, f32* out);

extern "C" s32 fn_1_A880C(PathAction* self, Event* event) {
    if (event->entered) {
        fn_1_94390(event->kart, (void*)fn_1_A8860, self, self->unkC, self->unk8, lbl_1_rodata_14F78);
    }
    return 1;
}

extern "C" void fn_1_A8860(PathAction* self, f32* out) {
    out[0] = self->point[0];
    out[1] = self->point[1];
    out[2] = self->point[2];
    out[3] = self->point[3];
}
