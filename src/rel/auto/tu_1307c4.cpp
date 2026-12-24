// main_rel unit .text 0x1307C4-0x130AAC
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1782C[];
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x2C];
    Ref* unk34;
    char pad38[0x8];
    Item* item40;
    Item* item44;
    Item* item48;
    Item* item4C;
    Item* item50;
    Item* item54;
    Item* item58;
    Item* item5C;
    Item* item60;
};

extern "C" Self* fn_1_1307C4(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1782C;
        clearRef(&self->unk34);
        dropItem(self->item40);
        dropItem(self->item44);
        dropItem(self->item48);
        dropItem(self->item4C);
        dropItem(self->item50);
        dropItem(self->item54);
        dropItem(self->item58);
        dropItem(self->item5C);
        dropItem(self->item60);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
