// main_rel unit .text 0xA85F4-0xA87B0

#include "rel/evt_a6560.h"

struct PathAction : Action {
    f32 unk8;       // 0x08
    f32 unkC;       // 0x0C
    f32 point[4];   // 0x10
};
extern "C" void* lbl_1_data_10738[];
extern "C" f32 lbl_1_rodata_14F70;
extern "C" f32 lbl_1_rodata_14F74;
extern "C" f32 lbl_1_rodata_14F78;

// Retail never initialises point[3] (it stores a saved register).
extern "C" PathAction* fn_1_A85F4(PathAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    f32 w;
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10738;
    self->allocator = allocator;
    self->unk8 = lbl_1_rodata_14F70;
    self->unkC = lbl_1_rodata_14F74;
    self->point[0] = lbl_1_rodata_14F78;
    self->point[1] = lbl_1_rodata_14F78;
    self->point[2] = lbl_1_rodata_14F78;
    if (!fn_1_179E94(src, line, column)) {
        self->unk8 = fn_1_1798B0(src, line, column);
    }
    if (!fn_1_179E94(src, line, column + 1)) {
        self->unkC = fn_1_1798B0(src, line, column + 1);
    }
    if (!fn_1_179E94(src, line, column + 2) && !fn_1_179E94(src, line, column + 3) &&
        !fn_1_179E94(src, line, column + 4)) {
        f32 z = fn_1_1798B0(src, line, column + 4);
        f32 y = fn_1_1798B0(src, line, column + 3);
        self->point[0] = fn_1_1798B0(src, line, column + 2);
        self->point[1] = y;
        self->point[2] = z;
        self->point[3] = w;
    }
    return self;
}
