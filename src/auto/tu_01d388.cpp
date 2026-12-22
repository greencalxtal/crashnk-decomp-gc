// REL unit .text 0x1D388..0x1D438: constructor of the orbit camera parameters
// (used by fn_1_1D5B8).
// Names are local placeholders: only offsets are verified from retail.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Params {
    void* pool;    // 0x00
    void* vtbl;    // 0x04
    Vec3 eye;      // 0x08
    Vec3 target;   // 0x14
    f32 radius;    // 0x20
    f32 pushOut;   // 0x24
    f32 spin;      // 0x28, degrees per second
};

struct Game {
    u8 pad0[0x4C];
    s32 mode4C;  // 0x4C
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_25C8[];
extern "C" Game* lbl_1_bss_28B0;
extern "C" const f32 lbl_1_rodata_13F10;  // 0.0f
extern "C" const f32 lbl_1_rodata_13F14;  // 2.5f
extern "C" const f32 lbl_1_rodata_13F18;  // 1.75f
extern "C" const f32 lbl_1_rodata_13F1C;  // 1.25f
extern "C" const f32 lbl_1_rodata_13F20;  // 0.5f
extern "C" const f32 lbl_1_rodata_13F24;  // 75.0f

static inline void baseInit(Params* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
}

extern "C" Params* fn_1_1D388(Params* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_25C8;
    self->eye.x = lbl_1_rodata_13F10;
    self->eye.y = lbl_1_rodata_13F14;
    self->eye.z = lbl_1_rodata_13F18;
    self->target.x = lbl_1_rodata_13F10;
    self->target.y = lbl_1_rodata_13F10;
    self->target.z = lbl_1_rodata_13F1C;
    self->radius = lbl_1_rodata_13F20;
    self->pushOut = lbl_1_rodata_13F20;
    self->spin = lbl_1_rodata_13F24;
    if (lbl_1_bss_28B0->mode4C == 2) {
        self->target.z *= lbl_1_rodata_13F20;
    }
    return self;
}
