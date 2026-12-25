// main_rel unit .text 0xA778C-0xA7880

#include "rel/evt_a6560.h"

struct MessageAction : Action {
    s32 unk8;       // 0x08
    s32 unkC;       // 0x0C
    u8 unk10;       // 0x10
};
extern "C" void* lbl_1_data_106C0[];
extern "C" char* lbl_1_bss_2B3D4;
extern "C" s32 fn_1_AAAC0(char* self, char* name);

extern "C" MessageAction* fn_1_A778C(MessageAction* self, Allocator* allocator, Source* src, s32 line, u32 column) {
    char name[0x100];
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_106C0;
    self->allocator = allocator;
    self->unk10 = 0;
    fn_1_179B38(src, line, column, name, 0x100);
    self->unk8 = fn_1_AAAC0(lbl_1_bss_2B3D4, name);
    self->unkC = fn_1_179780(src, line, column + 1);
    u32 count = fn_1_179734(src);
    column += 2;
    if (column < count && !fn_1_179E94(src, line, column)) {
        self->unk10 = fn_1_179780(src, line, column) == 1;
    }
    return self;
}
