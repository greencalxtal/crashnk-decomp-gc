// main_rel unit .text 0x131FA8-0x132270
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_179CC[];

extern "C" Elem* fn_1_131FA8(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_179CC;
        clearRef(&self->unk28);
        clearRef(&self->unk2C);
        refDtor(&self->unk30);
        refDtor(&self->unk2C);
        refDtor(&self->unk28);
        rootDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" char lbl_1_data_17A0C[];

extern "C" Elem* fn_1_132104(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_17A0C;
        midDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
