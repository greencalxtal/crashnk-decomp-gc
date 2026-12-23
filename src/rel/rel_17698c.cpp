// REL unit .text 0x17698C..0x176BFC (card 758, cold, VV core / list pool).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): fn_1_17698C builds the pool
// object {heap, base, in-use head, free head, ...} with a 4-node ring in one
// block; fn_1_176AC8 drains the in-use ring into the free ring and frees the
// pool. Ring walks use the twin iterators fn_1_176C08 / fn_1_176BFC. Retail
// frees its pool without a null test; this unit skips the frees when the
// pointer is null (retail would fault).

typedef unsigned char u8;
typedef short s16;
typedef unsigned long u32;

#define B(p, off) ((u8*)(p) + (off))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
void fn_1_176C08(void* out, void* list);
void fn_1_176BFC(void* out, void* list);
void fn_80006E00(void* p);
}

// vtable slots: 0x1C = alloc(this, size), 0x2C = free(this, ptr)
static inline void* heapAlloc(void* h, u32 n) {
    return ((void* (*)(void*, u32))A<void*>(*(void**)h, 0x1C))(h, n);
}
static inline void heapFree(void* h, void* p) {
    ((void (*)(void*, void*))A<void*>(*(void**)h, 0x2C))(h, p);
}

static void* iterBegin(void* list) {
    void* it = 0;
    fn_1_176C08(&it, list);
    return it;
}

static void* iterEnd(void* list) {
    void* it = 0;
    fn_1_176BFC(&it, list);
    return it;
}

// Moves node from the in-use ring (list+8 is its head) to the free ring
// (list+0xC) and returns its successor.
static void* moveToFree(void* list, void* node) {
    void* next = A<void*>(node, 0);
    if (node == A<void*>(list, 8)) {
        A<void*>(list, 8) = next;
    }
    A<void*>(A<void*>(node, 0), 4) = A<void*>(node, 4);
    A<void*>(A<void*>(node, 4), 0) = A<void*>(node, 0);
    void* c = A<void*>(list, 0xC);
    A<void*>(node, 0) = c;
    A<void*>(node, 4) = A<void*>(c, 4);
    A<void*>(A<void*>(c, 4), 0) = node;
    A<void*>(c, 4) = node;
    A<void*>(list, 0xC) = node;
    A<u32>(list, 0x14) -= 1;
    return next;
}

extern "C" void* fn_1_17698C(void* self, void* heap) {
    A<void*>(self, 0) = heap;
    void* p = heapAlloc(heap, 0x1C);
    if (p != 0) {
        A<void*>(p, 0) = heap;
        A<u32>(p, 0x18) = 2;
        A<u32>(p, 0x14) = 0;
        u32 n = A<u32>(p, 0x18) + 2;
        A<void*>(p, 4) = heapAlloc(heap, n * 0xC);
        void* base = A<void*>(p, 4);
        A<void*>(p, 0x10) = base;
        A<void*>(base, 0) = base;
        A<void*>(base, 4) = base;
        A<void*>(p, 8) = base;

        // nodes 1 .. n-1: next = node + 12, prev = node - 12
        u32 off = 0xC;
        for (u32 i = 1; i < n; i++, off += 0xC) {
            A<void*>(base, off) = B(base, off + 0xC);
            A<void*>(base, off + 4) = B(base, off - 0xC);
        }
        // close the ring of the free nodes
        u32 last = A<u32>(p, 0x18);
        A<void*>(base, 0x10) = B(base, last * 0xC + 0xC);
        A<void*>(B(base, last * 0xC), 0xC) = B(base, 0xC);
        A<void*>(p, 0xC) = B(base, 0xC);
    }
    A<void*>(self, 4) = p;
    return self;
}

extern "C" void* fn_1_176AC8(void* self, s16 flag) {
    if (self == 0) {
        return 0;
    }
    void* list = A<void*>(self, 4);
    if (list != 0) {
        void* cur = iterBegin(list);
        while (cur != iterEnd(list)) {
            cur = moveToFree(list, cur);
        }
        heapFree(A<void*>(list, 0), A<void*>(list, 4));
        heapFree(A<void*>(list, 0), list);
    }
    if (flag > 0) {
        fn_80006E00(self);
    }
    return self;
}
