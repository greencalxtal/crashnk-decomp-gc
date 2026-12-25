// main_rel unit .text 0xA6A60-0xA6B30

#include "rel/evt_a6560.h"

struct BoostAction : Action {
    f32 unk8;       // 0x08
    f32 unkC;       // 0x0C
};
extern "C" void* lbl_1_data_105B0[];
extern "C" f32 lbl_1_rodata_14EBC;
extern "C" f32 lbl_1_rodata_14EC0;

extern "C" BoostAction* fn_1_A6A60(BoostAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_105B0;
    self->allocator = allocator;
    self->unk8 = lbl_1_rodata_14EBC;
    self->unkC = lbl_1_rodata_14EC0;
    if (!fn_1_179E94(src, line, column)) {
        self->unk8 = fn_1_1798B0(src, line, column);
    }
    column++;
    if (!fn_1_179E94(src, line, column)) {
        self->unkC = fn_1_1798B0(src, line, column);
    }
    return self;
}
