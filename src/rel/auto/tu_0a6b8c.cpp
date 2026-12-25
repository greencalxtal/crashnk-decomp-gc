// main_rel unit .text 0xA6B8C-0xA6D44

#include "rel/evt_a6560.h"

struct BoostAction : Action {
    f32 unk8;       // 0x08
};
extern "C" f32 lbl_1_rodata_14EC4;
extern "C" void fn_1_8C9C8(Kart* kart, s32 a, s32 b);
extern "C" void fn_1_574AC(Ent* ent, s32 a);
extern "C" Ids13 lbl_1_rodata_14E88;

extern "C" s32 fn_1_A6B8C(BoostAction* self, Event* event) {
    if (event->entered) {
        if (!beginHit(event->kart->ent->effects, lbl_1_rodata_14E88)) {
            return 1;
        }
        fn_1_8C9C8(event->kart, 7, 0);
        fn_1_574AC(event->kart->ent, (s32)(lbl_1_rodata_14EC4 * self->unk8));
        fn_1_573D4(event->kart->ent, 3);
        fn_1_560B0(event->kart->ent, 0, 3);
    }
    return 1;
}
