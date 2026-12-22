// REL unit .text 0x1E7B4..0x1E7FC: constructor of the smoothed follow camera
// (updated by fn_1_1E858).
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct SmoothCam {
    void* pool;    // 0x00
    void* vtbl;    // 0x04
    s32 player;    // 0x08
    void* params;  // 0x0C
    Vec3 dir;      // 0x10
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_2608[];
extern "C" const f32 lbl_1_rodata_13F88;  // 0.0f
extern "C" const f32 lbl_1_rodata_13F98;  // 1.0f

static inline void baseInit(SmoothCam* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->player = 0;
}

extern "C" SmoothCam* fn_1_1E7B4(SmoothCam* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2608;
    self->dir.x = lbl_1_rodata_13F88;
    self->dir.y = lbl_1_rodata_13F98;
    self->dir.z = lbl_1_rodata_13F88;
    return self;
}
