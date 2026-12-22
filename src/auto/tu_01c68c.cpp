// REL unit .text 0x1C68C..0x1C6BC: constructor of the rail camera (size 0x18).
// Names are local placeholders: only offsets and stores are verified.

struct RailCam {
    void* pool;    // 0x00
    void** vtbl;   // 0x04
    int f8;        // 0x08
    void* params;  // 0x0C
    void* path;    // 0x10
    int point;     // 0x14
};

extern "C" void* lbl_1_data_23E8[];
extern "C" void* lbl_1_data_2548[];

static inline void initBase(RailCam* self, void* pool) {
    self->pool = pool;
    self->vtbl = lbl_1_data_23E8;
    self->f8 = 0;
}

extern "C" RailCam* fn_1_1C68C(RailCam* self, void* pool) {
    initBase(self, pool);
    self->vtbl = lbl_1_data_2548;
    self->path = 0;
    self->point = 0;
    return self;
}
