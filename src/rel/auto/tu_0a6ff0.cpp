// main_rel unit .text 0xA6FF0-0xA70C0

#include "rel/evt_a6560.h"

struct FallAction : Action {
    f32 unk8;       // 0x08
};
struct Game {
    u8 pad0[0x50];
    s32 unk50;
};
extern "C" Game* lbl_1_bss_27C0;
extern "C" f32 lbl_1_rodata_14ECC;
extern "C" void fn_1_943D8(Kart* kart, f32 t);
extern "C" void fn_1_574B4(Ent* ent, s32 hits);

extern "C" s32 fn_1_A6FF0(FallAction* self, Event* event) {
    Effects* effects = event->kart->ent->effects;
    for (s32 i = 0; i < 22; i++) {
        if (fn_1_C15BC(effects, i)) {
            fn_1_C1604(effects, i, 0);
        }
    }
    if (event->entered) {
        fn_1_943D8(event->kart, self->unk8);
        if (lbl_1_bss_27C0->unk50 == 12) {
            fn_1_574B4(event->kart->ent, (s32)(lbl_1_rodata_14ECC * self->unk8));
        }
    }
    return 1;
}
