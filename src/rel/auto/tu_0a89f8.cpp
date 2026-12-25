// main_rel unit .text 0xA89F8-0xA8A98

#include "rel/evt_a6560.h"

struct SpringAction : Action {
    f32 speed;      // 0x08
};
extern "C" f32 lbl_1_rodata_14F84;
extern "C" void* lbl_1_bss_43CDC;
extern "C" char lbl_1_data_10760[];
extern "C" void fn_1_1031B8(void* audio, const char* name, void* position, s32 a, s32 b, f32 c, f32 d);
extern "C" void fn_1_948CC(Kart* kart, f32 speed);
extern "C" void fn_1_92038(Kart* kart, s32 idx, f32 t);

extern "C" s32 fn_1_A89F8(SpringAction* self, Event* event) {
    if (event->entered) {
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_10760, event->kart->ent->position, 0, 0, lbl_1_rodata_14F84,
                    lbl_1_rodata_14F84);
        fn_1_948CC(event->kart, self->speed);
        fn_1_92038(event->kart, 6, lbl_1_rodata_14F84);
    }
    return 1;
}
