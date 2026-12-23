// REL unit .text 0x176C14..0x1770B4 (card 758, cold, VV core / ref list).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the pool node moves between
// the free and in-use rings of the object at mgr+4 (fn_1_176C14 pops a free
// node and pushes it on the in-use ring; fn_1_176C7C / fn_1_176AC8 move
// matches back), fn_1_176D70 searches by a {u32, u16} key, fn_1_176E10 and
// fn_1_176F78 create and tear down the payload's 0x10 / 0x578-byte blocks.
// Ring walks use the twin iterators fn_1_176C08 / fn_1_176BFC. Retail frees
// without a null test; this unit skips frees of null pointers (retail faults).

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;

#define B(p, off) ((u8*)(p) + (off))
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern char lbl_1_data_1E228;
extern char lbl_1_data_1E288;
extern void* lbl_1_bss_49068;

extern "C" {
void fn_1_176C08(void* out, void* list);
void fn_1_176BFC(void* out, void* list);
void* fn_1_176AC8(void* mgr, s16 flag);
void fn_80006E00(void* p);
void* memset(void*, int, unsigned long);
void* fn_1_17698C(void* self, void* heap);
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

// Pops a free node from mgr+4 and pushes it on the in-use ring with data node.
extern "C" void fn_1_176C14(void* mgr, void* node) {
    void* T = A<void*>(mgr, 4);
    void* n = A<void*>(T, 0xC);
    A<void*>(T, 0xC) = A<void*>(n, 0);
    A<void*>(A<void*>(T, 0xC), 4) = A<void*>(n, 4);
    void* f = A<void*>(T, 0xC);
    A<void*>(A<void*>(f, 4), 0) = f;
    A<void*>(n, 8) = node;
    void* b = A<void*>(T, 8);
    A<void*>(n, 0) = b;
    A<void*>(n, 4) = A<void*>(b, 4);
    A<void*>(A<void*>(b, 4), 0) = n;
    A<void*>(b, 4) = n;
    A<void*>(T, 8) = n;
    A<u32>(T, 0x14) += 1;
}

// Releases every in-use node whose data is key.
extern "C" void fn_1_176C7C(void* mgr, void* key) {
    void* T = A<void*>(mgr, 4);
    void* cur = iterBegin(T);
    while (cur != iterEnd(T)) {
        if (A<void*>(cur, 8) == key) {
            cur = moveToFree(T, cur);
        } else {
            cur = A<void*>(cur, 0);
        }
    }
}

// Finds the in-use node whose data has the {u32, u16} key at key.
extern "C" void* fn_1_176D70(void* mgr, const void* key) {
    void* T = A<void*>(mgr, 4);
    u32 k0 = *(const u32*)key;
    u16 k4 = *(const u16*)((const u8*)key + 4);
    for (void* cur = iterBegin(T); cur != iterEnd(T); cur = A<void*>(cur, 0)) {
        void* node = A<void*>(cur, 8);
        if (A<u32>(node, 0x8C) == k0 && A<u16>(node, 0x90) == k4) {
            return node;
        }
    }
    return 0;
}

// Creates the payload's pool link: mgr (shared, created on first use), the
// 0x10 object and the 0x578-byte block it points at.
extern "C" void* fn_1_176E10(void* self, void* heap, const void* addr) {
    A<void*>(self, 0) = heap;
    A<void*>(self, 4) = &lbl_1_data_1E228;  // overwritten below, as retail
    A<void*>(self, 4) = &lbl_1_data_1E288;
    A<u8>(self, 0x88) = 0;
    A<u32>(self, 0x8C) = *(const u32*)addr;
    A<u16>(self, 0x90) = *(const u16*)((const u8*)addr + 4);

    if (lbl_1_bss_49068 == 0) {
        void* m = heapAlloc(heap, 8);
        if (m != 0) {
            m = fn_1_17698C(m, heap);
        }
        lbl_1_bss_49068 = m;
    }
    fn_1_176C14(lbl_1_bss_49068, self);

    void* o16 = heapAlloc(heap, 0x10);
    if (o16 != 0) {
        A<void*>(o16, 0) = heap;
        A<u32>(o16, 0x8) = 0;
        A<u32>(o16, 0xC) = 0;
        void* o12 = heapAlloc(heap, 0xC);
        if (o12 != 0) {
            A<void*>(o12, 0) = heap;
            A<u32>(o12, 0x8) = 0x578;
            A<void*>(o12, 4) = heapAlloc(heap, 0x578);
            memset(A<void*>(o12, 4), 0, 0x578);
        }
        A<void*>(o16, 4) = o12;
    }
    A<void*>(self, 0x94) = o16;
    return self;
}

// Tears down the payload's pool link; drops the shared mgr when it is empty.
extern "C" void* fn_1_176F78(void* self, s16 flag) {
    if (self == 0) {
        return 0;
    }
    A<void*>(self, 4) = &lbl_1_data_1E288;
    void* o16 = A<void*>(self, 0x94);
    if (o16 != 0) {
        void* o12 = A<void*>(o16, 4);
        if (o12 != 0) {
            heapFree(A<void*>(o12, 0), A<void*>(o12, 4));
            heapFree(A<void*>(o12, 0), o12);
        }
        heapFree(A<void*>(o16, 0), o16);
    }
    void* mgr = lbl_1_bss_49068;
    fn_1_176C7C(mgr, self);
    if (A<u32>(A<void*>(mgr, 4), 0x14) == 0) {
        void* m = lbl_1_bss_49068;
        if (m != 0) {
            void* heap = A<void*>(m, 0);
            fn_1_176AC8(m, -1);  // result unused, as retail
            heapFree(heap, m);
            lbl_1_bss_49068 = 0;
        }
    }
    A<void*>(self, 4) = &lbl_1_data_1E228;
    if (flag > 0) {
        fn_80006E00(self);
    }
    return self;
}
