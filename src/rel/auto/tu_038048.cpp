// main_rel unit .text 0x38048-0x38170
#include "dolphin/types.h"
#include "fake_tgmath.h"

struct Obj {
    void* vtable;  // 0x00
    u32 size;      // 0x04
};

extern "C" {
extern char lbl_1_data_3CF0[];
void fn_1_236F64(void* p, u32 size, int n);
}

extern "C" Obj* fn_1_38048(Obj* self, s16 flags) {
    if (self != 0) {
        self->vtable = lbl_1_data_3CF0;
        if (flags > 0) {
            fn_1_236F64(self, self->size, 0);
        }
    }
    return self;
}

// Normalizes the vector in place and returns its former length (0 for a null vector).
extern "C" f32 fn_1_38098(f32* v) {
    f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.0f) {
        f32 s = 1.0f / len;
        v[0] *= s;
        v[1] *= s;
        v[2] *= s;
        return len;
    }
    return 0.0f;
}
