// REL unit .text 0x21F9B8..0x21FA24: fn_1_21F9B8 visits one child of list 0x68
// per entry of list 0x64, then chains to the engine base fn_80112FA0.
#include "rel/vv_ref.h"

struct VvEffect {
    u8 pad0[0x64];
    VList* src;   // 0x64
    VList* kids;  // 0x68
};

extern "C" {
void fn_1_21E788(void* obj);
void fn_80112FA0(void* self);
}

extern "C" void fn_1_21F9B8(VvEffect* self) {
    for (s32 i = 0; i < self->src->count; i++) fn_1_21E788(self->kids->data[i]);
    fn_80112FA0(self);
}
