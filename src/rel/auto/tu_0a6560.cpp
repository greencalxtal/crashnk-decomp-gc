// main_rel unit .text 0xA6560-0xA6584

#include "rel/evt_a6560.h"

struct SetAction : Action {
    void* target;   // 0x08
};
extern "C" void* lbl_1_data_10538[];

extern "C" SetAction* fn_1_A6560(SetAction* self, Allocator* allocator, void* target) {
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10538;
    self->allocator = allocator;
    self->target = target;
    return self;
}
