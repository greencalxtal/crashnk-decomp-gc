// main_rel unit .text 0xA6E44-0xA6E7C

#include "rel/evt_a6560.h"

extern "C" void fn_1_91FA8(Kart* kart, s32 a);

extern "C" s32 fn_1_A6E44(Action* self, Event* event) {
    if (event->entered) {
        fn_1_91FA8(event->kart, 0);
    }
    return 1;
}
