// main_rel unit .text 0xA73D0-0xA7448

#include "rel/evt_a6560.h"

struct GroupItem {
    u8 pad0[0x54];
    u8 unk54;       // 0x54
    u8 unk55;
    u8 unk56;       // 0x56
};
struct GroupAction : Action {
    s32 count;          // 0x08
    GroupItem** items;  // 0x0C
};
extern "C" void fn_1_A3960(GroupItem* item, u8 flag);

extern "C" s32 fn_1_A73D0(GroupAction* self, Event* event) {
    if (event->entered) {
        for (s32 i = 0; i < self->count; i++) {
            fn_1_A3960(self->items[i], self->items[i]->unk54 == 0);
        }
    }
    return 1;
}
