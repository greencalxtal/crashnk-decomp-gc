// REL unit .text 0x12FF74..0x1303A8: two post-race screen destructors.
#include "rel/postrace_dtor.h"

extern "C" char lbl_1_data_177AC[];
extern "C" char lbl_1_data_177CC[];

#define ITEM(off) (*(Item**)((char*)self + (off)))

extern "C" Elem* fn_1_12FF74(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_177AC;
        clearRef(&self->unk48);
        destroyItem(ITEM(0x58));
        destroyItem(ITEM(0x70));
        destroyItem(ITEM(0x74));
        refDtor(&self->unk48);
        midDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" Elem* fn_1_1301E0(Elem* self, short flag) {
    if (self != NULL) {
        self->vtbl = lbl_1_data_177CC;
        clearRef(&self->unk28);
        destroyItem(ITEM(0x58));
        destroyItem(ITEM(0x5C));
        destroyItem(ITEM(0x60));
        for (s32 i = 0; i < 8; i++) {
            clearItem(&ITEM(0x64 + i * 4));
        }
        refDtor(&self->unk28);
        rootDtor(self);
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
