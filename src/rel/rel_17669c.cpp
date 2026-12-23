// REL unit .text 0x17669C..0x17695C (card 758, cold, VV core).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): two {heap, data} slots at
// self+0x14 and self+0x18 are freed through the heap vtable (slot 0x2C) and
// refilled with two bit-sized blocks by fn_1_176764. Retail's null tests on
// the function's own pointers are the same checks; register colouring differs.

typedef unsigned char u8;
typedef unsigned long u32;

#define B(p, off) ((u8*)(p) + (off))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" void* memset(void*, int, unsigned long);

// vtable slots: 0x1C = alloc(this, size), 0x2C = free(this, ptr)
static inline void* heapAlloc(void* h, u32 n) {
    return ((void* (*)(void*, u32))A<void*>(*(void**)h, 0x1C))(h, n);
}
static inline void heapFree(void* h, void* p) {
    ((void (*)(void*, void*))A<void*>(*(void**)h, 0x2C))(h, p);
}

// Frees the {heap, data} block at self+off and clears the slot.
static void freeSlot(void* self, u32 off) {
    void* o = A<void*>(self, off);
    if (o != 0) {
        heapFree(A<void*>(o, 0), A<void*>(o, 4));
        heapFree(A<void*>(o, 0), o);
        A<void*>(self, off) = 0;
    }
}

extern "C" void fn_1_17669C(void* self) {
    freeSlot(self, 0x14);
    freeSlot(self, 0x18);
}

// Bit-count sized block: {heap, data, bits, ...}. Data is rounded up to whole
// bytes and zeroed, as retail does.
static void* makeBits(void* heap, u32 bits) {
    void* n = heapAlloc(heap, 0x14);
    if (n == 0) {
        return 0;
    }
    A<void*>(n, 0) = heap;
    A<u32>(n, 0x8) = bits;
    u32 r = bits & 7;
    if (r != 0) {
        bits += 8 - r;
    }
    A<void*>(n, 0x4) = heapAlloc(heap, bits >> 3);
    u32 bits2 = A<u32>(n, 0x8);
    r = bits2 & 7;
    if (r != 0) {
        bits2 += 8 - r;
    }
    memset(A<void*>(n, 0x4), 0, bits2 >> 3);
    A<u32>(n, 0xC) = 0;
    A<u32>(n, 0x10) = 0;
    return n;
}

extern "C" void fn_1_176764(void* self, u32 sizeA, u32 sizeB) {
    fn_1_17669C(self);
    A<void*>(self, 0x14) = makeBits(A<void*>(self, 0), sizeA << 3);
    A<void*>(self, 0x18) = makeBits(A<void*>(self, 0), sizeB << 3);
}
