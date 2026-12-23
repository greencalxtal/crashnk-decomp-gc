// REL unit .text 0x200B2C..0x200FBC: explosion effect group: registration in
// the live list, stop, start and the per-frame flicker update.
#include "rel/vv_exp_group.h"

#pragma pool_data off

extern "C" {
void fn_8011CE18(void* self, igU8 flag);
ExpList* fn_1_1FFDEC(void* pool);
// The 0.0f is shared with fn_1_20105C, so the floats stay in the auto rodata
// unit; only the int conversion constant (0x175C0) belongs to this one.
extern const float lbl_1_rodata_175A8;    // 0.05f
extern const float lbl_1_rodata_175AC;    // 0.35f
extern const float lbl_1_rodata_175B0;    // 2147483648.0f
extern const float lbl_1_rodata_175B4;    // 0.5f
extern const float lbl_1_rodata_175B8;    // 1.5f
extern const float lbl_1_rodata_175BC;    // 0.0f

void fn_1_200B2C(ExpGroup* self, igU8 flag) {
    fn_8011CE18(self, flag);
    self->v64(0x40, 1);
    if (lbl_1_bss_5B608 == 0)
        lbl_1_bss_5B608 = fn_1_1FFDEC(fn_8005A8B4(self));
    lbl_1_bss_5B608->append(self);
}

void fn_1_200BE0(ExpGroup* self) {
    self->stop();
}

igS32 fn_1_200D24(ExpGroup* self, ExpParams* params) {
    return self->start(params);
}

static inline igS32 expNext(ExpRandom* r) { return r->next(); }
static inline float expRandom() { return (float)expNext(&lbl_1_bss_5B5FC) / lbl_1_rodata_175B0; }

// Alternates between a short on and a longer off interval.
igS32 fn_1_200E50(ExpGroup* self, float dt) {
    if (self->_20) {
        self->elapsed += dt;
        if (self->elapsed >= self->interval) {
            if (self->on == true) {
                self->_20->vB4();
                self->interval = lbl_1_rodata_175A8 + lbl_1_rodata_175AC * expRandom();
            } else {
                self->_20->vB0();
                self->interval = lbl_1_rodata_175B4 + lbl_1_rodata_175B8 * expRandom();
            }
            self->elapsed = lbl_1_rodata_175BC;
            self->on = !self->on;
        }
    }
    return 1;
}
}
