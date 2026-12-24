// main_rel unit .text 0x1312C8-0x1313B8
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_178CC[];
extern "C" void* lbl_1_bss_16CB0[];
extern "C" void fn_1_69010(void* pool, void* p);
struct Self {
    void* unk0;
    void* vtbl;
    char pad8[0x20];
    Ref* unk28;
    char pad2C[0xC];
    void* unk38;
};

extern "C" Self* fn_1_1312C8(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_178CC;
        clearRef(&self->unk28);
        if (self->unk38 != NULL) {
            fn_1_69010(lbl_1_bss_16CB0[0], self->unk38);
            self->unk38 = NULL;
        }
        refDtor(&self->unk28);
        rootDtor((Elem*)self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
