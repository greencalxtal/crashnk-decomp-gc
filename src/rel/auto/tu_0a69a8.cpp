// main_rel unit .text 0xA69A8-0xA69DC

#include "rel/evt_a6560.h"

extern "C" f32 lbl_1_rodata_14E80;
extern "C" void fn_1_92038(Kart* kart, s32 idx, f32 t);

extern "C" s32 fn_1_A69A8(Action* self, Event* event) {
    fn_1_92038(event->kart, 6, lbl_1_rodata_14E80);
    return 1;
}
