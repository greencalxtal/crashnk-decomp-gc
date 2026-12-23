// main_rel unit .text 0x28FC98-0x28FD10
// Constructor-style copy: base init, vtable, then the 0x14..0x28 block copied
// from the source object (floats and words, bit-exact).

struct Obj28FC98 {
    void* vt;      // 0x00
    unsigned char pad04[0x10];
    float f14;     // 0x14
    unsigned int w18;       // 0x18
    unsigned int w1c;       // 0x1C
    float f20;     // 0x20
    unsigned int w24;       // 0x24
    unsigned int w28;       // 0x28
};

extern "C" {
extern char lbl_1_data_36454;
void fn_1_28FD10(void* self);
}

extern "C" Obj28FC98* fn_1_28FC98(Obj28FC98* self, const Obj28FC98* src) {
    fn_1_28FD10(self);
    self->vt = &lbl_1_data_36454;
    self->f14 = src->f14;
    self->w18 = src->w18;
    self->w1c = src->w1c;
    self->f20 = src->f20;
    self->w24 = src->w24;
    self->w28 = src->w28;
    return self;
}
