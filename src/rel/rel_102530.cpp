// REL unit .text 0x102530..0x10267C (carved from auto/tu_102288).
//
// Destructor of a boot object (fn_1_102530, 0x14C bytes): it runs the base
// destructor, releases the refcounted object at +0x294 (vtable slot 0x54,
// then the refcount at +4 frees it through fn_800590E4 at zero), resets the
// object at +0x2A4, unlinks it through the owner at +0, walks the ring buffer
// at +0x2A8 (cursor wraps at its stride) releasing its data and itself, drops
// the refcounted pointer at +0x2D8, and frees the object through fn_80006E00
// when the signed 16-bit argument is positive. It returns self.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_102288.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct RefCounted {
    void** vt; // 0x00
    s32 ref;   // 0x04
};

struct RingBuffer {
    void** owner; // 0x00: object owning the storage
    void* data;   // 0x04
    u32 stride;   // 0x08
    u32 cursor;   // 0x0C
    u32 end;      // 0x10
};

struct BootObject {
    void** owner;         // 0x000
    char pad004[0x290];
    RefCounted* field294; // 0x294
    char pad298[0x0C];
    void* field2A4;       // 0x2A4
    RingBuffer* field2A8; // 0x2A8
    char pad2AC[0x2C];
    RefCounted* field2D8; // 0x2D8
};

extern "C" {
void fn_1_1030E0(BootObject*);
void fn_800590E4(void*);
void fn_80006E00(void*);
}

extern "C" BootObject* fn_1_102530(BootObject* self, s16 freeIt) {
    RingBuffer* t;

    if (self != 0) {
        fn_1_1030E0(self);

        ((void (*)(void*))self->field294->vt[0x54 / 4])(self->field294);
        self->field294->ref = self->field294->ref - 1;
        if ((self->field294->ref & 0x7FFFFF) == 0)
            fn_800590E4(self->field294);

        ((void (*)(void*, s32))((void**)*(void**)self->field2A4)[0x08 / 4])(self->field2A4, -1);
        ((void (*)(void*, void*))((void**)*(void**)self->owner)[0x2C / 4])(self->owner, self->field2A4);

        t = self->field2A8;
        if (t != 0) {
            while (t->cursor != t->end) {
                u32 n = t->stride;
                u32 c = t->cursor + 1;
                t->cursor = c - (c / n) * n;
            }
            ((void (*)(void*, void*))((void**)*t->owner)[0x2C / 4])(t->owner, t->data);
        }
        ((void (*)(void*, void*))((void**)*t->owner)[0x2C / 4])(t->owner, t);

        if (self->field2D8 != 0) {
            self->field2D8->ref = self->field2D8->ref - 1;
            if ((self->field2D8->ref & 0x7FFFFF) == 0)
                fn_800590E4(self->field2D8);
        }
        if (freeIt > 0)
            fn_80006E00(self);
    }
    return self;
}
