// REL unit .text 0x1380C0..0x138148 (tu_1380c0).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): allocator helper.
// Asks the object's allocator slot (vtable +0x1C) for 0x38 bytes, and when
// it succeeds installs the class vtable, runs fn_1_136B4C and clears the
// seven words at +0x1C.

typedef unsigned int u32;

struct Allocator_1380c0 {
    void** vtable;
};

extern "C" void fn_1_136B4C(void*, void*);
extern char lbl_1_data_18C38;

extern "C" void* fn_1_1380C0(Allocator_1380c0* self) {
    void* p = ((void* (*)(void*, u32))self->vtable[0x1C / 4])(self, 0x38);
    if (p == 0) {
        return 0;
    }
    fn_1_136B4C(p, self);
    u32* w = (u32*)p;
    w[0] = (u32)&lbl_1_data_18C38;
    w[0x20 / 4] = 0;
    w[0x1C / 4] = 0;
    w[0x24 / 4] = 0;
    w[0x28 / 4] = 0;
    w[0x2C / 4] = 0;
    w[0x30 / 4] = 0;
    w[0x34 / 4] = 0;
    return p;
}
