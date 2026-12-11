// REL unit .text 0x258AA8..0x258B54 (tu_258a30).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): small constructor.
// Stores the value, then allocates one 4-byte refcount word when it is
// non-zero; the retail exception cleanup is unreachable (the allocator does
// not throw).

typedef unsigned int u32;

struct Obj_258aa8 {
    u32 value;
    u32* refcount;
};

extern "C" void* fn_80006E4C(u32);

extern "C" Obj_258aa8* fn_1_258AA8(Obj_258aa8* self, u32 value) {
    self->value = value;
    self->refcount = 0;
    if (self->value != 0) {
        u32* p = (u32*)fn_80006E4C(4);
        if (p != 0) {
            *p = 1;
        }
        self->refcount = p;
    }
    return self;
}
