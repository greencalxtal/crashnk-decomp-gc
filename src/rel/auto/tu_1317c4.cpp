// main_rel unit .text 0x1317C4-0x131988
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1792C[];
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
};

extern "C" Self* fn_1_1317C4(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1792C;
        clearRef(&self->unk34);
        dropItem(self->item40);
        dropItem(self->item44);
        dropItem(self->item48);
        clearItem(&self->item4C);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
