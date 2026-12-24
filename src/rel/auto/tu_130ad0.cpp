// main_rel unit .text 0x130AD0-0x130C70
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_1784C[];
struct Self : Elem {
    char pad40[8];
    Ref* unk48;
};

extern "C" Self* fn_1_130AD0(Self* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_1784C;
        refDtor(&self->unk48);
        midDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
