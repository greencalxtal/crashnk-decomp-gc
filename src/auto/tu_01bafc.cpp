// REL unit .text 0x1BAFC..0x1BC8C: constructor of the chase-camera parameter
// block. The twelve floats at +8..+0x34 come from rows 1..12, column 0 of the
// named CSV (reader calls as in tu_014934).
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
    void* pool;     // 0x00
    void* vtbl;    // 0x04
    f32 value[12];  // 0x08
};

extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_data_2270[];
extern "C" void* lbl_1_data_2534[];
extern "C" Reader* fn_1_6EE4(void* g, const char* name);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

extern "C" Params* fn_1_1BAFC(Params* self, void* pool, const char* name) {
    self->pool = pool;
    self->vtbl = lbl_1_data_2270;  // base class vtable, then the derived one
    self->vtbl = lbl_1_data_2534;
    Reader* reader = fn_1_6EE4(lbl_1_bss_E78, name);
    fn_1_179780(reader, 0, 0);
    self->value[0] = fn_1_1798B0(reader, 1, 0);
    self->value[1] = fn_1_1798B0(reader, 2, 0);
    self->value[2] = fn_1_1798B0(reader, 3, 0);
    self->value[3] = fn_1_1798B0(reader, 4, 0);
    self->value[4] = fn_1_1798B0(reader, 5, 0);
    self->value[5] = fn_1_1798B0(reader, 6, 0);
    self->value[6] = fn_1_1798B0(reader, 7, 0);
    self->value[7] = fn_1_1798B0(reader, 8, 0);
    self->value[8] = fn_1_1798B0(reader, 9, 0);
    self->value[9] = fn_1_1798B0(reader, 10, 0);
    self->value[10] = fn_1_1798B0(reader, 11, 0);
    self->value[11] = fn_1_1798B0(reader, 12, 0);
    fn_1_179630(reader, -1);
    reader->handler->v2C(reader);
    return self;
}
