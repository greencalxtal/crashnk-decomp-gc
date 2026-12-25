// REL unit .text 0x1303B0..0x1307BC: two post-race screen destructors.
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_177EC[];
extern "C" char lbl_1_data_1780C[];

#define ITEM(off) (*(Item**)((char*)self + (off)))

extern "C" Elem* fn_1_1303B0(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_177EC;
        destroyItem(ITEM(0x54));
        destroyItem(ITEM(0x70));
        dropItem(ITEM(0x58));
        clearRef(&self->unk48);
        refDtor(&self->unk48);
        midDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" Elem* fn_1_130624(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1780C;
        clearRef(&self->unk34);
        clearItem(&self->unk38);
        clearItem(&self->item3C);
        clearItem(&ITEM(0x40));
        refDtor(&self->unk34);
        rootDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
