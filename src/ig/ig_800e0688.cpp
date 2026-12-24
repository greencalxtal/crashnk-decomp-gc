// ig unit .text 0x800E0688-0x800E0760: bound object getter and the matrix at
// +0x64 with its lazily inverted copy at +0xA4 (dirty flag at +0xE4).
#include "ig/ig_types.h"

#pragma auto_inline off

struct M44 {
    igF32 m[16];
};

struct Context {
    igU8 _00[0x64];
    M44 matrix;    // 0x64
    M44 inverse;   // 0xA4
    igU8 dirty;    // 0xE4
    igU8 _E5[3];
    void* bound[1];  // 0xE8, length unknown
};

extern "C" {
void fn_800A6E3C(M44* dst, M44* src);
void fn_800A82D4(igS32* status, M44* dst, const M44* src);

void* fn_800E0688(Context* self, igS32 index) {
    return self->bound[index];
}

void fn_800E0698(Context* self, M44* m) {
    fn_800A6E3C(&self->matrix, m);
    self->dirty = 1;
}

void fn_800E06D0(Context* self, M44* out) {
    fn_800A6E3C(out, &self->matrix);
}

void fn_800E06FC(Context* self, M44* out) {
    if (self->dirty) {
        igS32 status;
        fn_800A82D4(&status, &self->inverse, &self->matrix);
        self->dirty = 0;
    }
    fn_800A6E3C(out, &self->inverse);
}
}
