// main_rel unit .text 0xA671C-0xA68A8

#include "rel/evt_a6560.h"

extern "C" void fn_1_8C9C8(Kart* kart, s32 a, s32 b);
extern "C" Ids13 lbl_1_rodata_14E48;

extern "C" s32 fn_1_A671C(Action* self, Event* event) {
    if (event->entered) {
        if (!beginHit(event->kart->ent->effects, lbl_1_rodata_14E48)) {
            return 1;
        }
        fn_1_8C9C8(event->kart, 7, 0);
        fn_1_573D4(event->kart->ent, 3);
        fn_1_560B0(event->kart->ent, 0, 3);
    }
    return 1;
}
