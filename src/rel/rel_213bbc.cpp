// REL unit .text 0x213BBC..0x213C78 (tu_213bbc).
//
// fn_1_213BBC: copies a 4x4 float matrix (4 vec4 rows) into self at +0x0C,
// in row order 0, -2, 1, 3 (row 2 negated), then sets bit 0 of the flags word
// at +0x08.
// fn_1_213C60: stores its pointer argument at +0x60 and sets bit 4 of the
// flags word at +0x08.
//
// Names are local placeholders: only offsets and the operations are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef float f32;

struct Src213bbc {
    f32 v[4][4];
};

struct Obj213bbc {
    char pad0[8];
    u32 flags;          // +0x08
    f32 blk0[4];        // +0x0C  copy of src row 0
    f32 blk1[4];        // +0x1C  negated copy of src row 2
    f32 blk2[4];        // +0x2C  copy of src row 1
    f32 blk3[4];        // +0x3C  copy of src row 3
    char pad1[0x60 - 0x4C];
    void* field60;      // +0x60
};

extern "C" void fn_1_213BBC(Obj213bbc* self, const Src213bbc* src) {
    self->blk0[0] = src->v[0][0];
    self->blk0[1] = src->v[0][1];
    self->blk0[2] = src->v[0][2];
    self->blk0[3] = src->v[0][3];
    self->blk1[0] = -src->v[2][0];
    self->blk1[1] = -src->v[2][1];
    self->blk1[2] = -src->v[2][2];
    self->blk1[3] = -src->v[2][3];
    self->blk2[0] = src->v[1][0];
    self->blk2[1] = src->v[1][1];
    self->blk2[2] = src->v[1][2];
    self->blk2[3] = src->v[1][3];
    self->blk3[0] = src->v[3][0];
    self->blk3[1] = src->v[3][1];
    self->blk3[2] = src->v[3][2];
    self->blk3[3] = src->v[3][3];
    self->flags = (self->flags & ~1u) | 1u;
}

extern "C" void fn_1_213C60(Obj213bbc* self, void* p) {
    self->field60 = p;
    self->flags = (self->flags & ~0x10u) | 0x10u;
}
