// main_rel unit .text 0xA7B24-0xA7CCC

#include "rel/evt_a6560.h"

struct HitAction : Action {
    f32 unk8;       // 0x08
};
extern "C" f32 lbl_1_rodata_14F08;
extern "C" void fn_1_574B4(Ent* ent, s32 hits);
extern "C" Ids13 lbl_1_rodata_14ED0;

extern "C" s32 fn_1_A7B24(HitAction* self, Event* event) {
    if (event->entered) {
        if (!beginHit(event->kart->ent->effects, lbl_1_rodata_14ED0)) {
            return 1;
        }
        fn_1_574B4(event->kart->ent, (s32)(lbl_1_rodata_14F08 * self->unk8));
        fn_1_573D4(event->kart->ent, 5);
        fn_1_560B0(event->kart->ent, 0, 5);
    }
    return 1;
}
