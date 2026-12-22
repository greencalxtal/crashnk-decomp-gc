// REL unit .text 0x1EEC0..0x1EFB8: constructor of the target camera parameters
// (used by fn_1_1F0F4).
// Names are local placeholders: only offsets are verified from retail.

typedef signed int s32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Params {
    void* pool;   // 0x00
    void* vtbl;   // 0x04
    Vec3 eye;     // 0x08
    Vec3 target;  // 0x14
    f32 radius;   // 0x20
    f32 pushOut;  // 0x24
    f32 follow;   // 0x28
    f32 minDist;  // 0x2C
    f32 maxDist;  // 0x30
    f32 raise;    // 0x34
};

struct Game {
    char pad0[0x4C];
    s32 mode4C;  // 0x4C
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2658[];
extern "C" Game* lbl_1_bss_28B0;
extern "C" const f32 lbl_1_rodata_13FD0;  // 0.0f
extern "C" const f32 lbl_1_rodata_13FD4;  // 3.0f
extern "C" const f32 lbl_1_rodata_13FD8;  // 1.5f
extern "C" const f32 lbl_1_rodata_13FDC;  // 1.75f
extern "C" const f32 lbl_1_rodata_13FE0;  // 0.5f
extern "C" const f32 lbl_1_rodata_13FE4;  // 0.05f
extern "C" const f32 lbl_1_rodata_13FE8;  // 7.0f
extern "C" const f32 lbl_1_rodata_13FEC;  // 25.0f
extern "C" const f32 lbl_1_rodata_13FF0;  // 0.1f

static inline void baseInit(Params* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
}

extern "C" Params* fn_1_1EEC0(Params* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2658;
    self->eye.x = lbl_1_rodata_13FD0;
    self->eye.y = lbl_1_rodata_13FD4;
    self->eye.z = lbl_1_rodata_13FD8;
    self->target.x = lbl_1_rodata_13FD0;
    self->target.y = lbl_1_rodata_13FD0;
    self->target.z = lbl_1_rodata_13FDC;
    self->radius = lbl_1_rodata_13FE0;
    self->pushOut = lbl_1_rodata_13FE0;
    self->follow = lbl_1_rodata_13FE4;
    self->minDist = lbl_1_rodata_13FE8;
    self->maxDist = lbl_1_rodata_13FEC;
    self->raise = lbl_1_rodata_13FF0;
    if (lbl_1_bss_28B0->mode4C == 2) {
        self->eye.z *= lbl_1_rodata_13FE0;
        self->target.z *= lbl_1_rodata_13FE0;
        self->raise *= lbl_1_rodata_13FE0;
    }
    return self;
}
