// fn_8013ED60/fn_8013EE54: push onto a matrix stack, combining with the previous top.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

struct Matrix {
    igF32 m[16];
};

struct MatrixStack {
    igU8 _00[8];
    igS32 count;    // 0x08
    igS32 cap;      // 0x0C
    Matrix* items;  // 0x10
};

extern "C" {
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void fn_800A6E3C(void* dst, void* src);
void fn_800A68D8(void* a, void* b);
void fn_800A67F4(void* out, void* a, void* b);
}

static inline void grow(MatrixStack* s, igS32 n) {
    if (n < s->cap)
        s->count++;
    else
        fn_800282F4(s, n + 1, sizeof(Matrix));
}

extern "C" igS32 fn_8013ED60(MatrixStack* self, Matrix* mtx) {
    igS32 n = self->count;
    if (n == 0) {
        grow(self, n);
        fn_800A6E3C(&self->items[n], mtx);
        return n;
    }
    grow(self, n);
    fn_800A6E3C(&self->items[n], &self->items[n - 1]);
    fn_800A68D8(&self->items[self->count - 1], mtx);
    return n;
}

extern "C" igS32 fn_8013EE54(MatrixStack* self, Matrix* mtx) {
    igS32 n = self->count;
    if (n == 0) {
        grow(self, n);
        fn_800A6E3C(&self->items[n], mtx);
        return n;
    }
    grow(self, n);
    fn_800A6E3C(&self->items[n], &self->items[n - 1]);
    Matrix* top = &self->items[self->count - 1];
    fn_800A67F4(top, top, mtx);
    return n;
}
