// REL unit .text 0x1E670..0x1E704: constructor of a camera parameter block
// (read by fn_1_1E858).
// Names are local placeholders: only offsets and call targets are verified.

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
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2628[];
extern "C" const f32 lbl_1_rodata_13F88;  // 0.0f
extern "C" const f32 lbl_1_rodata_13F8C;  // 0.5f
extern "C" const f32 lbl_1_rodata_13F90;  // 1.25f
extern "C" const f32 lbl_1_rodata_13F94;  // 1.5f
extern "C" const f32 lbl_1_rodata_13F98;  // 1.0f
extern "C" const f32 lbl_1_rodata_13F9C;  // 0.75f
extern "C" const f32 lbl_1_rodata_13FA0;  // 0.2f

static inline void baseInit(Params* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
}

extern "C" Params* fn_1_1E670(Params* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2628;
    self->eye.x = lbl_1_rodata_13F88;
    self->eye.y = lbl_1_rodata_13F8C;
    self->eye.z = lbl_1_rodata_13F90;
    self->target.x = lbl_1_rodata_13F88;
    self->target.y = lbl_1_rodata_13F94;
    self->target.z = lbl_1_rodata_13F98;
    self->radius = lbl_1_rodata_13F8C;
    self->pushOut = lbl_1_rodata_13F9C;
    self->follow = lbl_1_rodata_13FA0;
    return self;
}
