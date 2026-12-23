// REL unit .text 0x201218..0x2017F4: explosion effect group with sparks: stop,
// two start variants, spark update and the broadcast to every live group.
#include "rel/vv_exp_group.h"

extern "C" {
VvNode* fn_1_1FBAFC(void* pool);
void fn_1_1FD6F4(VvNode* sparks, void* params);
void fn_1_1FD7F8(VvNode* sparks, void* params);
void fn_8011318C(VvNode* child, VvNode* parent);
igU8 fn_8005A5AC(void* object, void* meta);
extern void* lbl_1_bss_5B5BC;

struct SparkParams {
    igU8 enabled;     // 0x00
    igU32 data[1];    // 0x04, size unknown
};

void fn_1_201218(ExpGroup* self) {
    if (self->sparks) self->sparks->release();
    self->sparks = 0;
    self->stop();
}

igS32 fn_1_20138C(ExpGroup* self, ExpParams* params) {
    self->start(params);
    if (self->sparks) self->sparks->release();
    self->sparks = 0;
    self->sparksOn = 1;
    return 1;
}

igS32 fn_1_2014F0(ExpGroup* self, ExpParams* params) {
    self->start(params);
    if (params->hasSparks) {
        void* pool = fn_8005A8B4(self);
        if (self->sparks) self->sparks->release();
        self->sparks = fn_1_1FBAFC(pool);
        fn_1_1FD6F4(self->sparks, params->sparks);
    }
    self->sparksOn = params->sparksOn;
    return 1;
}

igS32 fn_1_201680(ExpGroup* self, SparkParams* params) {
    if (self->sparks && self->active && self->sparksOn) {
        if (params->enabled) {
            fn_1_1FD7F8(self->sparks, params->data);
        } else {
            for (igS32 i = self->sparks->childCount() - 1; i >= 0; i--) {
                VvNode* child = self->sparks->child(i);
                fn_8011318C(child, self->sparks);
            }
        }
    }
    return 1;
}

static inline VvNode* expCast(VvNode* node) {
    if (node && fn_8005A5AC(node, lbl_1_bss_5B5BC)) return node;
    return 0;
}

igS32 fn_1_201734(void* arg) {
    if (lbl_1_bss_5B608) {
        for (igS32 i = 0; i < lbl_1_bss_5B608->_08; i++) {
            VvNode* node = expCast(lbl_1_bss_5B608->items[i]);
            if (node) node->v94(arg);
        }
    }
    return 1;
}
}
