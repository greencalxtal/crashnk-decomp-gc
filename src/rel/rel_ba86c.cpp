// REL unit .text 0xBA86C..0xBAD08 (weapons/items: item effect transform
// update; auto unit tu_0ba86c).
//
// fn_1_BA86C updates one item effect's transform. When self+0xB8 is set it
// builds a rotation quaternion from the kart matrix (+0x70 -> +0x2C -> +0),
// the race progress ratio ((+0x90 - manager+0x4BC) / (+0x4B8 - +0x4BC)) and
// the frame fraction (frame counter / 1000), scales it by the +0xB0 speed and
// the +0x4D8/+0x4C0/+0x4C8 steering constants, turns it into a matrix
// (fn_1_BAD08), applies it to the position (fn_800AAF98/fn_800A8D9C) and
// integrates +0xA0..+0xAC; otherwise it derives +0xA0.. from +0x80..+0x8C.
// +0x90 is then accelerated or damped by the +0xB4 speed against the
// manager's +0x4B0/+0x4B4 rates and clamped to +0x4B8/+0x4BC. The +0xBC
// timer finally decides when the effect is done (0x1F4 seed, frame delta).
//
// Retail converts the frame counter with the xoris/2^52 double idiom; the
// plain unsigned-to-float conversion is written here. Dead stack stores of
// matrix columns that retail keeps are omitted.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ba86c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct Mtx {
    u8 pad0[0x10];
    f32 f10;  // 0x10
    f32 f14;
    f32 f18;
    f32 pad1C;  // 0x1C
    f32 f20;  // 0x20
    f32 f24;
    f32 f28;
    f32 f2C;
};

struct Sub70 {
    u8 pad0[0x2C];
    Mtx** f2C;
};

struct TimerHolder {
    u8 pad0[4];
    void* f4;
};

struct Timer {
    u8 pad0[8];
    u32 f8;  // 0x08
};

struct Engine {
    u8 pad0[0x4B0];
    f32 f4B0;  // 0x4B0
    f32 f4B4;
    f32 f4B8;
    f32 f4BC;
    f32 f4C0;  // 0x4C0
    f32 pad4C4;
    f32 f4C8;  // 0x4C8
    f32 pad4CC[3];
    f32 f4D8;  // 0x4D8
};

struct Self {
    u8 pad0[0x10];
    f32 x10;  // 0x10
    f32 y14;
    f32 z18;
    u8 pad1C[0x28];
    u8 b44;  // 0x44
    u8 pad45[0x2B];
    void* f70;  // 0x70
    u8 pad74[0xC];
    f32 f80;  // 0x80
    f32 f84;
    f32 f88;
    f32 f8C;
    f32 f90;  // 0x90
    u8 pad94[0xC];
    f32 fA0;  // 0xA0
    f32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;  // 0xB0
    f32 fB4;  // 0xB4
    u8 bB8;   // 0xB8
    u8 padB9[3];
    s32 fBC;  // 0xBC
};

extern "C" {
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_3ECE4;
extern f32 lbl_1_rodata_1524C;
extern f32 lbl_1_rodata_15254;
extern f32 lbl_1_rodata_15258;
extern f32 lbl_1_rodata_1525C;

void fn_800A66FC(f32* mtx);
void fn_800AAF98(f32* mtx, f32* vec);
void fn_800A8D9C(f32* mtx, f32* in, f32* out, s32 n);
void fn_1_BAD08(f32* out, f32* quat);
u8 fn_1_B79AC(void* self);
double cos(double);
double sin(double);
}

extern "C" int fn_1_BA86C(Self* self) {
    Engine* eng = (Engine*)lbl_1_bss_3ECE4;
    Timer* timer = (Timer*)((TimerHolder*)lbl_1_bss_84C0)->f4;

    if (self->bB8) {
        f32 range = eng->f4B8 - eng->f4BC;
        f32 ratio = (self->f90 - eng->f4BC) / range;
        f32 frac = (f32)(s32)timer->f8 / lbl_1_rodata_15254;
        Mtx* mtx = *((Sub70*)self->f70)->f2C;
        f32 qx = mtx->f20, qy = mtx->f24, qz = mtx->f28, qw = mtx->f2C;
        f32 angle =
            frac * (((-ratio) * eng->f4D8 +
                     (self->b44 ? eng->f4C8 : eng->f4C0)) *
                    self->fB0);
        angle *= lbl_1_rodata_1524C;
        f32 mtxBuf[16];
        fn_800A66FC(mtxBuf);
        f32 ax = mtx->f10, ay = mtx->f14, az = mtx->f18;
        f32 quat[8] = {0.0f};
        quat[0] = (f32)cos(angle);
        f32 s = (f32)sin(angle);
        quat[4] = qx * s;
        quat[5] = qy * s;
        quat[6] = qz * s;
        quat[7] = qw;
        f32 rot[4];
        fn_1_BAD08(rot, quat);
        fn_800AAF98(rot, mtxBuf);
        f32 out[3];
        out[0] = ax;
        out[1] = ay;
        out[2] = az;
        fn_800A8D9C(mtxBuf, out, out, 1);
        self->fA0 = out[0];
        self->fA4 = out[1];
        self->fA8 = out[2];
        self->fAC = lbl_1_rodata_15258;
        self->fA0 *= lbl_1_rodata_15254;
        self->fA4 *= lbl_1_rodata_15254;
        self->fA8 *= lbl_1_rodata_15254;
        self->fA0 += self->x10;
        self->fA4 += self->y14;
        self->fA8 += self->z18;
        eng = (Engine*)lbl_1_bss_3ECE4;
        f32 up = frac * (self->fB4 * eng->f4B0);
        f32 down = frac * eng->f4B4;
        if (up > lbl_1_rodata_1525C) {
            self->f90 += up;
            self->f90 = (eng->f4B8 < self->f90) ? eng->f4B8 : self->f90;
        } else {
            self->f90 -= down;
            self->f90 = (eng->f4BC > self->f90) ? eng->f4BC : self->f90;
        }
    } else {
        self->fA0 = self->f80;
        self->fA4 = self->f84;
        self->fA8 = self->f88;
        self->fAC = self->f8C;
        self->fA0 *= lbl_1_rodata_15254;
        self->fA4 *= lbl_1_rodata_15254;
        self->fA8 *= lbl_1_rodata_15254;
        self->fA0 += self->x10;
        self->fA4 += self->y14;
        self->fA8 += self->z18;
    }

    int done = 0;
    if (fn_1_B79AC(self) || self->fBC != 0) {
        if (self->fBC == 0) {
            self->fBC = 0x1F4;
        } else {
            self->fBC -= ((Timer*)((TimerHolder*)lbl_1_bss_84C0)->f4)->f8;
            if (self->fBC <= 0) {
                done = 1;
            }
        }
    }
    return done;
}
