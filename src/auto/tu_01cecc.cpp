// REL unit .text 0x1CECC..0x1CF00: constructor of the camera of tu_01cfb8.
// Names are local placeholders: only offsets are verified from retail.

typedef unsigned char u8;
typedef signed int s32;

struct Camera {
    void* pool;    // 0x00
    void* vtbl;    // 0x04
    s32 player;    // 0x08
    void* params;  // 0x0C
    void* target;  // 0x10
    u8 first;      // 0x14
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_2578[];

static inline void baseInit(Camera* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->player = 0;
}

extern "C" Camera* fn_1_1CECC(Camera* self, void* pool) {
    baseInit(self, pool);  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2578;
    self->target = 0;
    self->first = 1;
    return self;
}
