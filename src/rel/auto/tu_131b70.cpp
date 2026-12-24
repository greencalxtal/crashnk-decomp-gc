// main_rel unit .text 0x131B70-0x131F84
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1798C[];
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x2C];
    Ref* unk34;
    char pad38[4];
    Item* items[5];
    Item* item50;
    Item* item54;
    Item* item58;
    Item* item5C;
    Item* item60;
};

extern "C" Self* fn_1_131B70(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1798C;
        clearRef(&self->unk34);
        for (s32 i = 0; i < 5; i++) {
            clearItem(&self->items[i]);
        }
        clearItem(&self->item50);
        clearItem(&self->item54);
        clearItem(&self->item58);
        clearItem(&self->item5C);
        clearItem(&self->item60);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" char lbl_1_data_179AC[];
struct Self2 {
    void* unk0;
    void* vtbl;
    char pad8[0x2C];
    Ref* unk34;
    char pad38[0x4];
    Item* item3C;
    Item* item40;
    Item* item44;
};

extern "C" Self2* fn_1_131DEC(Self2* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_179AC;
        clearRef(&self->unk34);
        clearItem(&self->item3C);
        clearItem(&self->item40);
        clearItem(&self->item44);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
