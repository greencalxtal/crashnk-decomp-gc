// main_rel unit .text 0xA9070-0xA9110

#include "rel/evt_a6560.h"

struct TimeAction : Action {
    u32 time;       // 0x08
};
extern "C" void* lbl_1_data_10808[];
extern "C" f32 lbl_1_rodata_14FC0;

extern "C" TimeAction* fn_1_A9070(TimeAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10808;
    self->allocator = allocator;
    self->time = 0;
    if (!fn_1_179E94(src, line, column)) {
        self->time = (u32)(lbl_1_rodata_14FC0 * fn_1_1798B0(src, line, column));
    }
    return self;
}
