// main_rel unit .text 0x1313C0-0x131630
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_178EC[];
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x2C];
    Ref* unk34;
    char pad38[0x4];
    Item* item3C;
    Item* item40;
    Item* item44;
    Item* item48;
    Item* item4C;
    Item* item50;
    Item* item54;
};

extern "C" Self* fn_1_1313C0(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_178EC;
        clearRef(&self->unk34);
        dropItem(self->item3C);
        dropItem(self->item40);
        dropItem(self->item44);
        dropItem(self->item48);
        dropItem(self->item4C);
        dropItem(self->item50);
        dropItem(self->item54);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
