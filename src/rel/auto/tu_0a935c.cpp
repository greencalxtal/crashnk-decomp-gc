// main_rel unit .text 0xA935C-0xA943C

#include "rel/evt_a6560.h"

struct NamedAction : Action {
    void* object;   // 0x08
    s32 unkC;       // 0x0C
    s32 unk10;      // 0x10
};
struct Loader {
    u8 pad0[8];
    u32 key;        // 0x08
};
extern "C" void* lbl_1_data_10858[];
extern "C" Loader* lbl_1_bss_B130;
extern "C" void* lbl_1_bss_60E68;
extern "C" void* fn_1_2312F0(void* self, u32 key, char* name, u8 flag);

extern "C" NamedAction* fn_1_A935C(NamedAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    char name[0x100];
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10858;
    self->allocator = allocator;
    self->object = 0;
    self->unkC = 1;
    self->unk10 = 0;
    fn_1_179B38(src, line, column, name, 0x100);
    self->object = fn_1_2312F0(lbl_1_bss_60E68, lbl_1_bss_B130->key, name, 1);
    column++;
    if (!fn_1_179E94(src, line, column)) {
        self->unkC = fn_1_179780(src, line, column);
    }
    return self;
}
