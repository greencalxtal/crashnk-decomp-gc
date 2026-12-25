// main_rel unit .text 0xA916C-0xA91A4

#include "rel/evt_a6560.h"

struct ValueAction : Action {
    void* value;    // 0x08
};
struct ValueEvent {
    u8 pad0[8];
    void* target;   // 0x08
};
extern "C" void fn_1_DF674(void* target, void* value);

extern "C" s32 fn_1_A916C(ValueAction* self, ValueEvent* event) {
    if (event->target != 0) {
        fn_1_DF674(event->target, self->value);
    }
    return 1;
}
