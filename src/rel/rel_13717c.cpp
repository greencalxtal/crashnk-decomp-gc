// REL unit .text 0x13717C..0x1371FC (tu_13717c).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): allocator helper.
// Asks the object's allocator slot (vtable +0x1C) for 0x34 bytes, and when
// it succeeds installs the class vtable, runs fn_1_136B4C and clears the
// seven words at +0x1C.

typedef unsigned int u32;

struct Allocator_13717c {
    void** vtable;
};

extern "C" void fn_1_136B4C(void*, void*);
extern char lbl_1_data_18BB0;

extern "C" void* fn_1_13717C(Allocator_13717c* self) {
    void* p = ((void* (*)(void*, u32))self->vtable[0x1C / 4])(self, 0x34);
    if (p == 0) {
        return 0;
    }
    fn_1_136B4C(p, self);
    u32* w = (u32*)p;
    w[0] = (u32)&lbl_1_data_18BB0;
    w[0x1C / 4] = 0;
    w[0x20 / 4] = 0;
    w[0x24 / 4] = 0;
    w[0x28 / 4] = 0;
    w[0x2C / 4] = 0;
    return p;
}
