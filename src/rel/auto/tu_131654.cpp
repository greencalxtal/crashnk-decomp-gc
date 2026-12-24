// main_rel unit .text 0x131654-0x1317BC
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1790C[];
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x20];
    Ref* unk28;
    char pad2C[0xC];
    Item* unk38;
    Item* item3C;
    Item* item40;
};

extern "C" Self* fn_1_131654(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1790C;
        clearRef(&self->unk28);
        destroyItem(self->unk38);
        destroyItem(self->item3C);
        destroyItem(self->item40);
        refDtor(&self->unk28);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
