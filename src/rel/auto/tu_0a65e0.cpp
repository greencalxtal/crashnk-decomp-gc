// main_rel unit .text 0xA65E0-0xA661C

#include "rel/evt_a6560.h"

struct SetAction : Action {
    void* target;   // 0x08
};
extern "C" void fn_1_A3968(void* group, void* ent);

extern "C" s32 fn_1_A65E0(SetAction* self, Event* event) {
    if (event->entered) {
        fn_1_A3968(self->target, event->kart->ent);
    }
    return 1;
}
