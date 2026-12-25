// main_rel unit .text 0xA8B98-0xA8D54

#include "rel/evt_a6560.h"

extern "C" void fn_1_C1010(void* effects, s32 id, u8 on, s32 time);
extern "C" Ids13 lbl_1_rodata_14F88;

extern "C" s32 fn_1_A8B98(Action* self, Event* event) {
    if (event->entered) {
        if (!beginHit(event->kart->ent->effects, lbl_1_rodata_14F88)) {
            return 1;
        }
        fn_1_C1010(event->kart->ent->effects, 11, 0, 0);
        event->kart->ent->v2C(0, 6, 0);
        fn_1_573D4(event->kart->ent, 1);
        fn_1_560B0(event->kart->ent, 0, 1);
    }
    return 1;
}
