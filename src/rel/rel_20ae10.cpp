// REL unit: the two lower destructor levels of the 0x50-byte class.
#include "rel/vv_obj_20ac40.h"

#pragma always_inline on

extern "C" Obj_20ac40* fn_1_20AE10(Obj_20ac40* self, short flag) {
    if (self != 0) {
        self->vt = (void**)lbl_1_data_2E940;
        self->r3C.~RefT();
        self->r38.~RefT();
        self->r34.~RefT();
        fn_1_20AF04(self, 0);
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}

extern "C" Level4_20ac40* fn_1_20AF04(Level4_20ac40* self, short flag) {
    if (self != 0) {
        self->vt = (void**)lbl_8021B600;
        self->r30.~RefT();
        self->r2C.~RefT();
        self->r28.~RefT();
        self->r24.~RefT();
        self->Level3_20ac40::~Level3_20ac40();
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
