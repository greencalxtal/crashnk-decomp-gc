// REL unit .text 0x1CDBC..0x1CE1C: constructor of a one-float camera parameter
// block and the reset of its value.
// Names are local placeholders: only offsets and call targets are verified.

typedef float f32;

struct Params {
    void* pool;  // 0x00
    void* vtbl;  // 0x04
    f32 value;   // 0x08
};

extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2598[];
extern "C" const f32 lbl_1_rodata_13EE0;  // 200.0f

extern "C" void fn_1_1CE0C(Params* self);

static inline Params* baseInit(Params* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;
    return self;
}

extern "C" Params* fn_1_1CDBC(Params* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2598;
    fn_1_1CE0C(self);
    return self;
}

extern "C" void fn_1_1CE0C(Params* self) {
    self->value = lbl_1_rodata_13EE0;
}
