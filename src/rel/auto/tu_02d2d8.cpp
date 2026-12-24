// main_rel unit .text 0x2D2D8-0x2D414
// Slot manager: release by object or release all; maps a mode id.

#include "rel/slot_mgr.h"

extern "C" {
void fn_1_2CDF4(SlotMgr* self, s32 index, u8 computer, s32 type);
s32 fn_1_59B08(s32 id);
}

extern "C" void fn_1_2D2D8(SlotMgr* self, Object* object) {
    for (s32 i = 0; i < 8; i++) {
        if (self->slots[i].used && self->slots[i].object == object) {
            fn_1_2CDF4(self, i, 1, 0xff);
        }
    }
}

extern "C" void fn_1_2D354(SlotMgr* self) {
    for (s32 i = 0; i < 8; i++) {
        fn_1_2CDF4(self, i, 0, 0xff);
    }
}

extern "C" s32 fn_1_2D3A8(s32 id) {
    switch (fn_1_59B08(id)) {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 0;
    }
}
