// REL unit .text 0x1C4E8..0x1C5DC: constructor of the rail-camera parameter
// block: two floats from rows 1 and 2, column 0 of the named CSV; the second
// (height factor) is halved when the game mode word at +0x4C is 2.
// Names are local placeholders: only offsets and call targets are verified.

typedef signed int s32;
typedef float f32;

struct Handler {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C(void* reader);
};

struct Reader {
    Handler* handler;  // 0x00
};

struct Params {
    void* pool;    // 0x00
    void* vtbl;    // 0x04
    f32 radius;    // 0x08
    f32 height;    // 0x0C
};

struct Game {
    unsigned char pad0[0x4C];
    s32 mode;  // 0x4C
};

extern "C" void* lbl_1_bss_E78;
extern "C" Game* lbl_1_bss_28B0;
extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2568[];
extern "C" Reader* fn_1_6EE4(void* g, const char* name);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

extern "C" Params* fn_1_1C4E8(Params* self, void* pool, const char* name) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2568;
    Reader* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    fn_1_179780(reader, 0, 0);
    self->radius = fn_1_1798B0(reader, 1, 0);
    self->height = fn_1_1798B0(reader, 2, 0);
    if (lbl_1_bss_28B0->mode == 2) {
        self->height *= 0.5f;
    }
    fn_1_179630(reader, -1);
    reader->handler->v2C(reader);
    return self;
}
