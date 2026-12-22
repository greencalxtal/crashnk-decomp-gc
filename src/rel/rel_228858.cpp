// REL unit .text 0x228858..0x228AD0 (VV texture animator: reset and per-frame update).
// Objects are reached through raw vtable slots (offset/4), as in retail.
#include "rel/vv_particle.h"

typedef long long s64;

struct VObj {
    void** vt;
    u8 pad4[0x4C];
    short mode;     // 0x50
    u8 pad52;       // 0x52
};

struct Frame {
    u8 pad0[0x20];
    s32 cols;       // 0x20
    s32 rows;       // 0x24
    float speed;    // 0x28
    u8 pad2C[0xC];
    VObj* t38;
    VObj* t3C;
    VObj* t40;
};

extern "C" {
void fn_8011CE18(void*, void*);
void fn_800A6E80(void* dst, float* uv);
extern Glob* lbl_8023973C;
}

#define VCALL1(o, off, a) ((void (*)(void*, s32))(o)->vt[(off) / 4])((o), (a))

extern "C" void fn_1_228858(Frame* self, void* arg) {
    fn_8011CE18(self, arg);
    VCALL1(self->t38, 0x58, 0);
    ((u8*)self->t38)[0x52] = 0;
    self->t38->mode = 2;
    VCALL1(self->t3C, 0x58, 0);
    VCALL1(self->t40, 0x58, 0);
    VCALL1(self->t40, 0x74, 1);
}

// Time-driven frame selection: wraps the animation clock into the cols*rows
// frame range and writes the (u, v) offset of the current cell.
extern "C" void fn_1_2288FC(Frame* self, VObj* timer) {
    s32 cols = self->cols;
    s32 rows = self->rows;
    s32 total = cols * rows;
    // The retail call returns a 64-bit tick count; only r4 (low word) is read.
    s32 ticks = (s32)((s64(*)(void*))timer->vt[0x5C / 4])(timer);
    float t = 1e-9f * (float)ticks * self->speed;
    float wrapped;
    if (t < 0.0f) {
        wrapped = t + (float)(((s32)(-t / (float)total) + 1) * total);
    } else {
        wrapped = t - (float)((s32)(t / (float)total) * total);
    }
    s32 idx = (s32)wrapped;
    s32 row = idx / cols;
    s32 col = idx - row * cols;
    float uv[3];
    uv[0] = (float)col / (float)cols;
    uv[1] = -(float)row / (float)rows;
    uv[2] = 0.0f;
    fn_800A6E80((char*)self->t38 + lbl_8023973C->off8, uv);
}
