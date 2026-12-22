// REL unit .text 0x1FF38..0x1FFA4: constructor of the camera mode that holds
// two matrices (slot 9 of fn_1_14298, 0x94 bytes): base fields and vtable, the
// derived vtable, two cleared "pending" bytes and both matrices set to
// identity.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): retail keeps a dead copy of
// `this` in r6, which shifts the first vtable address into r5.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Matrix {
    float m[4][4];
};

extern "C" {
extern void* lbl_1_data_23E8[]; // base vtable
extern void* lbl_1_data_2668[]; // this class's vtable
void fn_800A66FC(Matrix* m);    // identity
}

struct Cam {
    void* pool;    // 0x00
    void* vtable;  // 0x04
    u32 f8;        // 0x08
    u32 fC;        // 0x0C, not set here
    u8 pendingA;   // 0x10
    u8 pendingB;   // 0x11
    Matrix a;      // 0x14
    Matrix b;      // 0x54
};

extern "C" Cam* fn_1_1FF38(Cam* self, void* pool) {
    self->pool = pool;
    self->vtable = lbl_1_data_23E8;
    self->f8 = 0;
    self->vtable = lbl_1_data_2668;
    self->pendingA = 0;
    self->pendingB = 0;
    fn_800A66FC(&self->a);
    fn_800A66FC(&self->b);
    return self;
}
