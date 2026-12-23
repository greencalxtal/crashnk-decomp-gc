#include "dolphin/types.h"

// Havok class constructor (main_rel .text 0x2B50E8-0x2B511C). Two vtable stores
// (the first one is overwritten, as in retail), then zeroed fields and two args.
extern "C" char lbl_1_data_38B14[];
extern "C" char lbl_1_data_38AF0[];

struct HkPairCtor {
    void* vtbl;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
};

extern "C" void fn_1_2B50E8(HkPairCtor* self, u32 a, u32 b) {
    self->vtbl = lbl_1_data_38B14;
    self->vtbl = lbl_1_data_38AF0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0C = 0;
    self->unk10 = a;
    self->unk14 = b;
}
