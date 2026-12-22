// REL unit .text 0x1DF64..0x1E010: constructor of a camera parameter block
// (read by fn_1_1E14C); mode 2 halves the target height.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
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
};

struct Game {
    u8 pad0[0x4C];
    s32 mode;  // 0x4C
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_25F8[];
extern "C" const f32 lbl_1_rodata_13F58;  // 0.75f
extern "C" const f32 lbl_1_rodata_13F5C;  // 2.0f
extern "C" const f32 lbl_1_rodata_13F60;  // 1.5f
extern "C" const f32 lbl_1_rodata_13F64;  // 0.4f
extern "C" const f32 lbl_1_rodata_13F68;  // 0.0f
extern "C" const f32 lbl_1_rodata_13F6C;  // 0.5f
extern "C" Game* lbl_1_bss_28B0;

static inline void baseInit(Params* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
}

extern "C" Params* fn_1_1DF64(Params* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_25F8;
    self->eye.x = lbl_1_rodata_13F58;
    self->eye.y = lbl_1_rodata_13F5C;
    self->eye.z = lbl_1_rodata_13F60;
    self->target.x = lbl_1_rodata_13F64;
    self->target.y = lbl_1_rodata_13F68;
    self->target.z = lbl_1_rodata_13F60;
    self->radius = lbl_1_rodata_13F6C;
    self->pushOut = lbl_1_rodata_13F6C;
    if (lbl_1_bss_28B0->mode == 2) {
        self->target.z *= lbl_1_rodata_13F6C;
    }
    return self;
}
