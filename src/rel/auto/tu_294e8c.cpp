// REL unit .text 0x294E8C..0x2950A0 (Havok physics: shape transform helpers).
//
// fn_1_294E8C..fn_1_294EAC are this-adjusting tail calls. The vtable that
// reaches them belongs to a subobject 0x14 bytes into the object, so each
// subtracts 0x14 and jumps to the primary implementation. fn_1_294EB4
// constructs a shape (base init, vptr, transform block) and fn_1_294FF4
// expands the 8-float transform block around a centre by half extents.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail (build/GCNE7D/main_rel/asm/auto/tu_294e8c.s).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

// The shape: vptr at 0, the 8-float transform block at +0x20 (min in 0..2,
// max in 4..6), a cleared word at +0x1D0 and a scale at +0x1E0.
struct HkShape {
    void* vt;         // 0x00
    u8 pad04[0x1C];   // 0x04..0x1F
    f32 xform[8];     // 0x20..0x3F
    u8 pad40[0x190];  // 0x40..0x1CF
    s32 f1D0;         // 0x1D0
    u8 pad1D4[0xC];   // 0x1D4..0x1DF
    f32 f1E0;         // 0x1E0
};

// Eight-float transform block passed by value to fn_1_294FF4.
struct Xform8 {
    f32 v[8];
};

extern "C" {
extern void* lbl_1_data_36BCC;
extern void* lbl_1_data_36C0C;
extern f32 lbl_1_rodata_1B248;
extern f32 lbl_1_rodata_1B24C;
void fn_1_293E20(void* self, void*);
void fn_1_2942C0(void* self, void*);
void fn_1_29435C(void* self, void*);
void fn_1_2944D4(void* self, void*, void*, void*);
void fn_1_294574(void* self, void*);
void fn_1_28EB44(void* self, u32 size, s32 a1, s32 a2, f32 f);
void fn_1_294FF4(f32* minmax, f32* centre, f32 scale);
}

// Thunks to the primary implementations of the base at -0x14.
extern "C" void fn_1_294E8C(void* self, void* a2) { fn_1_294574((char*)self - 0x14, a2); }
extern "C" void fn_1_294E94(void* self, void* a2, void* a3, void* a4) { fn_1_2944D4((char*)self - 0x14, a2, a3, a4); }
extern "C" void fn_1_294E9C(void* self, void* a2) { fn_1_2942C0((char*)self - 0x14, a2); }
extern "C" void fn_1_294EA4(void* self, void* a2) { fn_1_29435C((char*)self - 0x14, a2); }
extern "C" void fn_1_294EAC(void* self, void* a2) { fn_1_293E20((char*)self - 0x14, a2); }

// Shape constructor: run the base initialiser, install the vptr (the base
// one first, then the derived one), keep the scale and normalise the
// transform block through fn_1_294FF4 with twice the scale on every axis.
extern "C" HkShape* fn_1_294EB4(HkShape* self, s32 a1, s32 a2, f32 f0, f32 f1) {
    fn_1_28EB44(self, 0x1000, a1, a2, f1);
    *(void**)self = &lbl_1_data_36C0C;
    *(void**)self = &lbl_1_data_36BCC;
    self->f1E0 = f0;
    f32 s = 2.0f * f0;
    Xform8 block;
    block.v[0] = self->xform[0];
    block.v[1] = self->xform[1];
    block.v[2] = self->xform[2];
    block.v[3] = self->xform[3];
    block.v[4] = self->xform[4];
    block.v[5] = self->xform[5];
    block.v[6] = self->xform[6];
    block.v[7] = self->xform[7];
    f32 v[3];
    v[0] = s;
    v[1] = s;
    v[2] = s;
    fn_1_294FF4(block.v, v, s);
    self->xform[0] = block.v[0];
    self->xform[1] = block.v[1];
    self->xform[2] = block.v[2];
    self->xform[3] = block.v[3];
    self->xform[4] = block.v[4];
    self->xform[5] = block.v[5];
    self->xform[6] = block.v[6];
    self->xform[7] = block.v[7];
    self->f1D0 = 0;
    return self;
}

// Expand minmax around the centre of its min/max pair by the half extents in
// centre, which is overwritten with the computed centre. The w components
// are written from an uninitialised FPR in retail; a defined value is used
// here (the retail value is undefined either way).
extern "C" void fn_1_294FF4(f32* minmax, f32* centre, f32 scale) {
    f32 cx = 0.5f * (minmax[4] + minmax[0]);
    f32 cy = 0.5f * (minmax[5] + minmax[1]);
    f32 cz = 0.5f * (minmax[6] + minmax[2]);
    f32 ex = 0.5f * centre[0];
    f32 ey = 0.5f * centre[1];
    f32 ez = 0.5f * centre[2];
    f32 w = 0.0f;
    minmax[0] = cx - ex;
    minmax[1] = cy - ey;
    minmax[2] = cz - ez;
    minmax[3] = w;
    minmax[4] = cx + ex;
    minmax[5] = cy + ey;
    minmax[6] = cz + ez;
    minmax[7] = w;
    centre[0] = cx;
    centre[1] = cy;
    centre[2] = cz;
}
