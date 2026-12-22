// REL unit .text 0x1D4E8..0x1D55C: constructor of the orbit camera
// (updated by fn_1_1D5B8).
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

struct Mtx {
    f32 m[16];
};

struct OrbitCam {
    void* pool;      // 0x00
    void* vtbl;      // 0x04
    s32 player;      // 0x08
    void* params;    // 0x0C
    f32 angle;       // 0x10
    u8 clockwise;    // 0x14
    u8 hasMtx;       // 0x15
    u8 pad16[2];
    Mtx mtx;         // 0x18
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_25A8[];
extern "C" const f32 lbl_1_rodata_13F10;  // 0.0f
extern "C" void fn_800A66FC(Mtx* m);

static inline OrbitCam* baseInit(OrbitCam* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->player = 0;
    return self;
}

extern "C" OrbitCam* fn_1_1D4E8(OrbitCam* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_25A8;
    self->angle = lbl_1_rodata_13F10;
    self->clockwise = 1;
    self->hasMtx = 0;
    fn_800A66FC(&self->mtx);
    return self;
}
