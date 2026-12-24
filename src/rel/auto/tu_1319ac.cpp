// main_rel unit .text 0x1319AC-0x131B68
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1796C[];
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
};

extern "C" Self* fn_1_1319AC(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1796C;
        clearRef(&self->unk34);
        dropItem(self->item3C);
        dropItem(self->item40);
        dropItem(self->item44);
        dropItem(self->item48);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
