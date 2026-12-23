// REL unit: the create-read-delete of the 0x50-byte class and its destructor.
#include "rel/vv_obj_20ac40.h"

extern "C" u32 fn_1_20AC40() {
    Obj_20ac40* obj = new Obj_20ac40;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    fn_1_20AD64(obj, 1);
    return value;
}

extern "C" Obj_20ac40* fn_1_20AD64(Obj_20ac40* self, short flag) {
    if (self != 0) {
        self->vt = (void**)lbl_1_data_2EAE4;
        fn_80006FAC(self->a48, (void*)fn_1_40C9C, 4, 2);
        fn_80006FAC(self->a40, (void*)fn_1_1F1348, 4, 2);
        fn_1_20AE10(self, 0);
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
