// main_rel unit .text 0xA92A4-0xA92D8

#include "rel/evt_a6560.h"

extern "C" void fn_1_94A14(Kart* kart);

extern "C" s32 fn_1_A92A4(Action* self, Event* event) {
    if (event->entered) {
        fn_1_94A14(event->kart);
    }
    return 1;
}
