// REL unit .text 0x1BD3C..0x1BD98: constructor of the camera director (the
// object driven by fn_1_1BE50; size 0x44).
// Names are local placeholders: only offsets and stores are verified.

typedef signed int s32;

struct Director {
    void* pool;           // 0x00
    void** vtbl;          // 0x04
    s32 f8;               // 0x08
    s32 lastUsed[10];     // 0x0C
    void* params;         // 0x34
    s32 current;          // 0x38
    float timer;          // 0x3C
    unsigned char b40;    // 0x40
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_2514[];
extern "C" const float lbl_1_rodata_13EA0;  // 0.0f, owned by the retail pool

static inline void initBase(Director* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->f8 = 0;
}

extern "C" Director* fn_1_1BD3C(Director* self, void* pool) {
    initBase(self, pool);
    self->vtbl = lbl_1_data_2514;
    self->current = 1;
    self->timer = lbl_1_rodata_13EA0;
    self->b40 = 0;
    for (int i = 0; i < 10; i++) {
        self->lastUsed[i] = 0;
    }
    return self;
}
