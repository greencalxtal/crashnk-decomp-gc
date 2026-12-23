// main_rel unit .text 0x28FD4C-0x28FDD8
// Constructs the object's element array from a source range of 8-byte
// records. The retail code also stores a byte in the caller frame and passes
// its address to fn_1_293C20; that callee never reads its fourth argument, so
// the byte is dropped.

struct Arr8 {
    int cap;
    int size;
    void* data;
};

struct Src28FD4C {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    int count;     // 0x0C
    unsigned char* records;   // 0x10
};

struct Obj28FD4C {
    void* vt;      // 0x00
    unsigned int w4;        // 0x04
    Arr8 arr;      // 0x08
};

extern "C" {
extern char lbl_1_data_33E84;
extern char lbl_1_data_3CF0;
void fn_1_293C20(void* arr, const void* begin, const void* end);
}

extern "C" Obj28FD4C* fn_1_28FD4C(Obj28FD4C* self, const Src28FD4C* src) {
    // Retail stores the base vtable first; the overwrite is kept to match it.
    self->vt = &lbl_1_data_3CF0;
    self->vt = &lbl_1_data_33E84;
    self->w4 = src->w4;
    self->arr.cap = 0;
    self->arr.size = 0;
    self->arr.data = 0;
    fn_1_293C20(&self->arr, src->records, src->records + src->count * 8);
    return self;
}
