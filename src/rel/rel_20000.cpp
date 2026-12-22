// REL unit .text 0x20000..0x20090: update of the two-matrix camera mode
// (vtable lbl_1_data_2668, slot 0xC). For each matrix: when its pending byte
// is set, copy the stored matrix out and clear the byte, otherwise store the
// caller's matrix.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Matrix {
    float m[4][4];
};

struct Cam {
    u8 pad0[0x10];
    u8 pendingA; // 0x10
    u8 pendingB; // 0x11
    Matrix a;    // 0x14
    Matrix b;    // 0x54
};

extern "C" void fn_800A6E3C(Matrix* dst, const Matrix* src);

extern "C" void fn_1_20000(Cam* self, Matrix* a, Matrix* b) {
    if (self->pendingA) {
        fn_800A6E3C(a, &self->a);
        self->pendingA = 0;
    } else {
        fn_800A6E3C(&self->a, a);
    }
    if (self->pendingB) {
        fn_800A6E3C(b, &self->b);
        self->pendingB = 0;
    } else {
        fn_800A6E3C(&self->b, b);
    }
}
