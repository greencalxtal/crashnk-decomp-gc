// REL unit .text 0xD119C..0xD1484 (weapons/items: item trail/particle
// position integrator; auto unit tu_0d119c).
//
// fn_1_D119C(self, delta) runs a damped spring: when self+0x41 is set,
// +0x80 is decremented by delta (clamped at 0), turned into a fraction of
// 1000 and used to blend the +0x50..+0x58 accelerations and +0x60..+0x68
// velocities with its square, integrated into the +0x0C/+0x10/+0x14
// position. When self+0x88 is set it rebuilds a quaternion from +0x20
// (fn_1_D1484), makes its matrix (fn_800A66FC/fn_800AAF98) and pulls the
// position back along the matrix row scaled by delta * 0.001 * 20. The
// +0x84 timer is the last countdown, clamped at 0.
//
// Retail converts the integer deltas with the xoris/2^52 double idiom; the
// plain signed-to-float conversion is written here. Dead stack stores are
// omitted.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d119c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Self {
    u8 pad0[0xC];
    f32 f0C;  // 0x0C
    f32 f10;  // 0x10
    f32 f14;  // 0x14
    u8 pad18[8];
    u8 q20[0x20];  // 0x20..0x40
    u8 pad40;      // 0x40
    u8 b41;        // 0x41
    u8 pad42[0xE];
    f32 f50;  // 0x50
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    u8 pad7C[4];
    s32 f80;  // 0x80
    s32 f84;  // 0x84
    u8 b88;   // 0x88
};

extern "C" {
extern f32 lbl_1_rodata_15610;
extern f32 lbl_1_rodata_15614;
extern f32 lbl_1_data_11E38;

void fn_1_D1484(Vec4* out, void* src);
void fn_800A66FC(f32* mtx);
void fn_800AAF98(const Vec4* q, f32* out);
}

extern "C" void fn_1_D119C(Self* self, s32 delta) {
    if (self->b41) {
        self->f80 -= delta;
        if (self->f80 < 0) {
            self->f80 = 0;
        }
        f32 f = (f32)self->f80 / lbl_1_rodata_15610;
        f32 f2 = f * f;
        f32 a = self->f50 * f2 + self->f60 * f;
        f32 b = self->f54 * f2 + self->f64 * f;
        f32 c = self->f58 * f2 + self->f68 * f;
        self->f0C = a + self->f70;
        self->f10 = b + self->f74;
        self->f14 = c + self->f78;
    }
    if (self->b88) {
        Vec4 q;
        fn_1_D1484(&q, self->q20);
        f32 mtx[16];
        fn_800A66FC(mtx);
        fn_800AAF98(&q, mtx);
        f32 scale =
            ((f32)delta * lbl_1_rodata_15614) * lbl_1_data_11E38;
        f32 x = mtx[8] * scale;
        f32 y = mtx[9] * scale;
        f32 z = mtx[10] * scale;
        self->f0C -= x;
        self->f10 -= y;
        self->f14 -= z;
    }
    if (self->f84 > 0) {
        self->f84 -= delta;
        if (self->f84 < 0) {
            self->f84 = 0;
        }
    }
}
