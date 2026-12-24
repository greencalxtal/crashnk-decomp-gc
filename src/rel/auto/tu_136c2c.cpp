// REL unit .text 0x136C2C..0x136EB4: heap destructor (unlink from the global
// list at lbl_1_bss_48BA8, release the lock handle at +0x14), the heap's
// Init and Alloc/Free wrappers, the 0x18 state-flag accessors and the bit-mask
// field setter.
#include "rel/block_heap.h"

extern "C" {
extern void* lbl_1_data_18AFC;
extern Heap* lbl_1_bss_48BA8;
void fn_1_138E64(void** handle, s32 flag);
void fn_80006E00(void* p);

// 0x18 is a flag byte at +0x18 (bit 0x80 = lock enabled, 0x40, 0x20, 0x10),
// followed by the 5-bit field at 0x18..0x19 (value bits 7..11 of the big-endian half).
static inline u8* flagByte(Heap* self) { return (u8*)self + 0x18; }

Heap* fn_1_136C2C(Heap* self, s32 flags) {
    if (self != 0) {
        *(void**)self = &lbl_1_data_18AFC;
        HEAP_VCALL(void (*)(void*), self, 0x54)(self);
        if (lbl_1_bss_48BA8 == self) {
            lbl_1_bss_48BA8 = self->mNext;
        } else {
            Heap* cur = lbl_1_bss_48BA8;
            while (cur->mNext != self) cur = cur->mNext;
            cur->mNext = self->mNext;
        }
        fn_1_138E64((void**)((u8*)self + 0x14), -1);
        if ((short)flags > 0) fn_80006E00(self);
    }
    return self;
}

void fn_1_136CDC(Heap* self, Heap* parent, u32 size) {
    self->Init(parent->Alloc(size), size, 1);
}

void fn_1_136D48(Heap* self, void* mem, u32 size, u32 flag) {
    self->mMem = (u8*)mem;
    self->mSize = size;
    u8* f = flagByte(self);
    *f = (u8)((*f & ~0x20) | ((flag & 1) << 5));
    HEAP_VCALL(void (*)(void*, u32), self, 0x18)(self, 0);
}

s32 fn_1_136D8C(Heap* self, u32 p) {
    u32 start = (u32)self->mMem;
    if (p < start) return 0;
    if (p >= start + self->mSize) return 0;
    return 1;
}

void* fn_1_136DB8(Heap* self, u32 a) {
    return HEAP_VCALL(void* (*)(void*, void*, u32, u32), self, 0x40)(self, self->mMem, self->mSize, a);
}

void* fn_1_136DF0(Heap* self) {
    return HEAP_VCALL(void* (*)(void*, void*, u32), self, 0x44)(self, self->mMem, self->mSize);
}

void fn_1_136E24(Heap* self) {
    *flagByte(self) |= 0x80;
}

void fn_1_136E38(Heap* self) {
    *flagByte(self) &= ~0x80;
}

void fn_1_136E4C(Heap* self, u32 x) {
    u8* f = flagByte(self);
    *f = (u8)((*f & ~0x40) | ((x & 1) << 6));
}

// Stores the index of the lowest set bit of mask (1 for mask 0) in the 5-bit
// field: bit 0 of the field is bit 7 of byte 0x19, bits 1..4 are bits 0..3 of 0x18.
void fn_1_136E5C(Heap* self, u32 mask) {
    u32 idx = 1;
    if (mask != 0) {
        for (idx = 0; !(mask & (1u << idx)); idx++) {
        }
    }
    u8* f = flagByte(self);
    f[0] = (u8)((f[0] & ~0x0F) | ((idx >> 1) & 0x0F));
    f[1] = (u8)((f[1] & ~0x80) | ((idx & 1) << 7));
}
}
