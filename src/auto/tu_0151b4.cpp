// REL unit .text 0x151B4..0x151DC: constructor of a camera object (base
// vtable and state, then the derived vtable).
// Names are local placeholders: only offsets and call targets are verified.

struct Camera {
    void* pool;  // 0x00
    void* vtbl;  // 0x04
    void* f8;    // 0x08
};

extern "C" void* lbl_1_data_23C8[];
extern "C" void* lbl_1_data_23E8[];

static inline void baseInit(Camera* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->f8 = 0;
}

extern "C" Camera* fn_1_151B4(Camera* self, void* pool) {
    baseInit(self, pool);
    self->vtbl = lbl_1_data_23C8;
    return self;
}
