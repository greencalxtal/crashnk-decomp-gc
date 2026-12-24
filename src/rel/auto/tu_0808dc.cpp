// REL unit .text 0x808DC..0x80B14: records a new award for event `a`.

#include "rel/progress_state.h"

extern "C" {
int fn_1_84288(void* self, int row, int column);
u8 fn_1_8468C(void* p, s32 a, s32 kind);
u32 fn_1_846CC(void* p, int kind);
void fn_1_84658(void* p, s32 a, s32 kind);
void fn_1_87878(void* a);

void fn_1_808DC(Self* self, s32 a, s32 type, s32 kind) {
    s32 award = fn_1_84288(self->x4, a, type);
    if (!award) {
        return;
    }
    if (!fn_1_8468C(self->x8, a, award)) {
        self->x188 = award;
    }
    if (self->x188 == 2 && !fn_1_846CC(self->x8, award)) {
        self->x184 = 1;
    }
    self->x182 = 1;
    if (award >= 3 && award <= 5) {
        switch (kind) {
        case 3:
        default:
            if (fn_1_8468C(self->x8, a, 3) || fn_1_8468C(self->x8, a, 4) ||
                fn_1_8468C(self->x8, a, 5)) {
                self->x182 = 0;
                award = 0;
            } else {
                award = 3;
            }
            self->x1A4 = 4;
            break;
        case 4:
            if (fn_1_8468C(self->x8, a, 4) || fn_1_8468C(self->x8, a, 5)) {
                self->x182 = 0;
                award = 0;
            } else {
                award = 4;
            }
            self->x1A4 = 5;
            break;
        case 5:
            if (fn_1_8468C(self->x8, a, 5)) {
                self->x182 = 0;
                award = 0;
            } else {
                award = 5;
            }
            self->x1A4 = 5;
            break;
        }
        self->x188 = award;
        self->x183 = award != 0;
        self->x1A0 = award;
    }
    if (award) {
        fn_1_84658(self->x8, a, award);
    }
    fn_1_87878(self->x38);
    self->xB0 = fn_1_846CC(self->x8, 1);
    self->xB1 = fn_1_846CC(self->x8, 2);
    s32 n4 = fn_1_846CC(self->x8, 4);
    s32 n3 = fn_1_846CC(self->x8, 3);
    s32 n5 = fn_1_846CC(self->x8, 5);
    self->xB2 = n3 + (n4 + n5);
}
}
