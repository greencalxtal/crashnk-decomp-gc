// main_rel unit .text 0xA7144-0xA7304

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

struct Level {
    u8 pad0[0x14];
    char* registry;     // 0x14
};
extern "C" void* lbl_1_data_10628[];
extern "C" Level* lbl_1_bss_23338;
extern "C" GroupItem* fn_1_A2378(char* registry, const char* name);

extern "C" GroupAction* fn_1_A7144(GroupAction* self, Allocator* allocator, Source* src, s32 line, s32 column) {
    char name[0x40];
    s32 i;
    self->vtbl = lbl_1_data_104C4;
    self->vtbl = lbl_1_data_10628;
    self->allocator = allocator;
    self->count = 0;
    self->items = 0;
    s32 end = fn_1_179734(src);
    for (i = column; i < end; i++) {
        if (fn_1_179E94(src, line, i)) {
            end = i;
            break;
        }
    }
    self->count = end - column;
    self->items = (GroupItem**)self->allocator->alloc(self->count * 4);
    char* registry = lbl_1_bss_23338->registry;
    for (i = column; i < column + self->count; i++) {
        fn_1_179B38(src, line, i, name, 0x40);
        self->items[i - column] = fn_1_A2378(registry, name);
    }
    return self;
}

extern "C" GroupAction* fn_1_A7278(GroupAction* self, short flags) {
    if (self != 0) {
        self->vtbl = lbl_1_data_10628;
        if (self->items != 0) {
            self->allocator->free(self->items);
        }
        if (self != 0) {
            self->vtbl = lbl_1_data_104C4;
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
