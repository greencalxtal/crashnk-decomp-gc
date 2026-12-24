// main_rel unit .text 0x130C78-0x130FF0
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1786C[];
extern "C" void* fn_1_1243CC(void* self, s32 flags);
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x54];
    Ref* unk5C;
    Item* items60[9];
    Item* items84[9];
    Item* itemA8;
    char padAC[0x1C];
    Item* itemC8;
    Item* itemCC;
};

extern "C" Self* fn_1_130C78(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1786C;
        for (s32 i = 0; i < 9; i++) {
            clearItem(&self->items60[i]);
            clearItem(&self->items84[i]);
        }
        clearItem(&self->itemA8);
        clearItem(&self->itemC8);
        clearItem(&self->itemCC);
        refDtor(&self->unk5C);
        fn_1_1243CC(self, 0);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" char lbl_1_data_1788C[];
extern "C" char lbl_1_data_178AC[];

struct Self2 {
    void* unk0;
    void* vtbl;
    char pad8[0x2C];
    Ref* unk34;
    char pad38[4];
    Ref* unk3C;
    char pad40[0x30];
    Item* item70;
};

// Class with vtable lbl_1_data_178AC.
static inline void baseDtor(Self2* self) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_178AC;
        clearRef(&self->unk34);
        refDtor(&self->unk34);
        rootDtor((Elem*)self);
    }
}

extern "C" Self2* fn_1_130E7C(Self2* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1788C;
        clearRef(&self->unk3C);
        destroyItem(self->item70);
        refDtor(&self->unk3C);
        baseDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
