// main_rel unit .text 0xA78DC-0xA79B0

#include "rel/evt_a6560.h"

struct MessageAction : Action {
    s32 unk8;       // 0x08
    s32 unkC;       // 0x0C
    u8 unk10;       // 0x10
};
struct Message {
    Allocator* allocator;   // 0x00
    void* vtbl;             // 0x04
    u16 type;               // 0x08
    s32 unkC;
    s32 unk10;
    s32 unk14;
};
extern "C" void* lbl_1_data_1D70[];
extern "C" void* lbl_1_data_1D54[];
extern "C" void* lbl_1_data_3790[];
extern "C" void* lbl_1_bss_48F78;
extern "C" void fn_1_1698D0(void* manager, void* object);

extern "C" s32 fn_1_A78DC(MessageAction* self, Event* event) {
    if (event->entered) {
        s32 id = -1;
        if (self->unk10) {
            id = event->kart->ent->unkA;
        }
        Allocator* allocator = self->allocator;
        s32 a = self->unk8;
        s32 b = self->unkC;
        Message* msg = (Message*)allocator->alloc(sizeof(Message));
        if (msg != 0) {
            msg->allocator = allocator;
            msg->vtbl = lbl_1_data_1D70;
            msg->type = 14;
            msg->vtbl = lbl_1_data_1D54;
            msg->vtbl = lbl_1_data_3790;
            msg->unkC = a;
            msg->unk10 = b;
            msg->unk14 = id;
        }
        fn_1_1698D0(lbl_1_bss_48F78, msg);
    }
    return 1;
}
