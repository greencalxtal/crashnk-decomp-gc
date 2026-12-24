// ig unit .text 0x800D8D14..0x800D9660 (12 functions): the per-channel weight tables
// (float and byte rows addressed through the flags word returned by slot 0x58), their
// renormalisation and the scalar scale helpers.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_named_chain.h"

extern "C" {
void* fn_8005A8B4(void* self);
void fn_8004B2E0(void* p);
void* fn_800D99AC(void* p);
void fn_800DE698(igU32* out, igU32 a, igU32* flags);
void fn_800D84C8(void* dst, igS32 arg1, void* src, igS32 arg3, igU32* flags);
extern void* lbl_8023AD18;
}

#define VFN(T, obj, off) ((T)(*(void**)((char*)*(void**)(obj) + (off))))
typedef igU32* (*VFlags)(void*);                 // slot 0x58: returns the flags word
typedef void* (*VAlloc1)(void*, igU32);          // (pool, size) -> block
typedef void* (*VAlloc2)(void*, igU32, igU32);   // (pool, size, align) -> block
typedef igU32 (*VNoArg)(void*);                  // (self) -> word

#define FIELD(p, off) (*(void**)((char*)(p) + (off)))
#define SLOT(p, i) (((void**)FIELD(p, 8))[i])

/* Takes a reference on the buffer from fn_8005A8B4 and drops the one held at +0x18. */
static void setSharedRef(void* self) {
    void* obj = fn_8005A8B4(self);
    if (obj != 0) {
        *(igS32*)((char*)obj + 4) += 1;
    }
    void* old = FIELD(self, 0x18);
    if (old != 0) {
        *(igS32*)((char*)old + 4) -= 1;
        if (!(*(igS32*)((char*)old + 4) & 0x7FFFFF)) {
            fn_800590E4((igObject*)old);
        }
    }
    FIELD(self, 0x18) = obj;
}

/* Row width of a table is the count field (bits 4..7 of the flags word). */
static igU32 rowCount(igU32* flags) {
    return (*flags >> 4) & 0xF;
}

extern "C" {
extern igF32 lbl_801E7458;  // 0.0f
extern igF32 lbl_801E745C;  // 1.0f
extern igF32 lbl_801E7460;  // 0.5f
extern igF32 lbl_801E7464;  // 2.0f
}

extern "C" void fn_800D90DC(void* self, igU32 a, igU32 b, igF32 v) {
    igF32* base = *(igF32**)((char*)self + 0x20);
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    base[a + b * rowCount(flags)] = v;
}

extern "C" igF32 fn_800D9148(void* self, igU32 a, igU32 b) {
    igF32* base = *(igF32**)((char*)self + 0x20);
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    return base[a + b * rowCount(flags)];
}

extern "C" void fn_800D91A8(void* self) {
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    igU32 count = rowCount(flags);
    if (count == 0) {
        return;
    }
    igF32* base = *(igF32**)((char*)self + 0x20);
    igU32 rows = *(igU32*)((char*)self + 0xC);
    for (igU32 i = 0; i < rows; i++) {
        igF32 sum = lbl_801E7458;
        for (igU32 j = 0; j + 1 < count; j++) {
            sum += base[j + i * count];
        }
        igF32 last = lbl_801E745C - sum;
        if (last < lbl_801E7458) {
            last = lbl_801E7458;
        }
        base[count + i * count - 1] = last;
    }
}

extern "C" void fn_800D926C(void* self, igU32 a, igU32 b, igU8 v) {
    igU8* base = *(igU8**)((char*)self + 0x24);
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    base[a + b * rowCount(flags)] = v;
}

extern "C" igU8 fn_800D92CC(void* self, igU32 a, igU32 b) {
    igU8* base = *(igU8**)((char*)self + 0x24);
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    return base[a + b * rowCount(flags)];
}

extern "C" void fn_800D9328(void* self, igU32 idx, igF32 v) {
    igF32* arr = *(igF32**)((char*)*(void**)((char*)self + 8) + 0x3C);
    arr[idx] = lbl_801E7460 * v;
}

extern "C" igF32 fn_800D9348(void* self, igU32 idx) {
    igF32* arr = *(igF32**)((char*)*(void**)((char*)self + 8) + 0x3C);
    return lbl_801E7464 * arr[idx];
}

extern "C" void fn_800D9368(void* self, igU32 idx, igF32* in) {
    igF32* arr = *(igF32**)((char*)*(void**)((char*)self + 8) + 0x3C);
    arr[idx * 2] = in[0] * lbl_801E7460;
    arr[idx * 2 + 1] = in[1] * lbl_801E7460;
}

extern "C" void fn_800D939C(void* self, igU32 idx, igF32* out) {
    igF32* arr = *(igF32**)((char*)*(void**)((char*)self + 8) + 0x3C);
    out[0] = arr[idx * 2];
    out[1] = arr[idx * 2 + 1];
    out[0] *= lbl_801E7464;
    out[1] *= lbl_801E7464;
}

/* Allocates the per-channel blocks of a state object, then sums the sizes of all blocks. */
extern "C" igU32 fn_800D8D14(void* self) {
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    igU32 total = 0;
    if (FIELD(self, 0x18) == 0) {
        setSharedRef(self);
    }
    igU32 f = *flags;
    igU32 n = *(igU32*)((char*)self + 0xC);
    igU32 sz;
    if (f & 1) {
        sz = n * 12;
        SLOT(self, 0) = VFN(VAlloc1, FIELD(self, 0x18), 0xB4)(FIELD(self, 0x18), sz);
        total = sz;
    }
    if (f & 2) {
        sz = n * 12;
        if (f & 0xC00000) {
            sz += n * 24;
        }
        SLOT(self, 1) = VFN(VAlloc1, FIELD(self, 0x18), 0xB4)(FIELD(self, 0x18), sz);
        total += sz;
    }
    if (f & 4) {
        sz = n * 4;
        SLOT(self, 2) = VFN(VAlloc1, FIELD(self, 0x18), 0xB4)(FIELD(self, 0x18), sz);
        total += sz;
    }
    igU32 c = (f >> 4) & 0xF;
    if (c != 0) {
        sz = n * c * 4;
        total += sz;
        if (FIELD(self, 0x20) == 0) {
            FIELD(self, 0x20) = VFN(VAlloc2, FIELD(self, 0x18), 0xB8)(FIELD(self, 0x18), sz, 0x10);
        }
    }
    c = (f >> 8) & 0xF;
    if (c != 0) {
        sz = n * c;
        total += sz;
        if (FIELD(self, 0x24) == 0) {
            FIELD(self, 0x24) = VFN(VAlloc2, FIELD(self, 0x18), 0xB8)(FIELD(self, 0x18), sz, 0x10);
        }
    }
    c = (f >> 16) & 0xF;
    for (igU32 i = 0; i < c; i++) {
        sz = n * 8;
        SLOT(self, i + 11) = VFN(VAlloc1, FIELD(self, 0x18), 0xB4)(FIELD(self, 0x18), sz);
        total += sz;
    }
    total += VFN(VNoArg, self, 0xEC)(self);
    total += VFN(VNoArg, self, 0xF0)(self);
    return total;
}

/* Frees one block slot and clears it. */
static void releaseSlot(void** slot) {
    if (*slot != 0) {
        fn_8004B2E0(*slot);
        *slot = 0;
    }
}

/* Frees the blocks that fn_800D8D14 allocated, then runs the two teardown slots. */
extern "C" void fn_800D8F78(void* self) {
    igU32* flags = VFN(VFlags, self, 0x58)(self);
    igU32 f = *flags;
    if (f & 1) {
        releaseSlot((void**)((char*)FIELD(self, 8) + 0));
    }
    if (f & 2) {
        releaseSlot((void**)((char*)FIELD(self, 8) + 4));
    }
    if (f & 4) {
        releaseSlot((void**)((char*)FIELD(self, 8) + 8));
    }
    releaseSlot((void**)((char*)self + 0x20));
    releaseSlot((void**)((char*)self + 0x24));
    igU32 c = (f >> 16) & 0xF;
    for (igU32 i = 0; i < c; i++) {
        releaseSlot((void**)((char*)FIELD(self, 8) + (i + 11) * 4));
    }
    VFN(VNoArg, self, 0xE4)(self);
    VFN(VNoArg, self, 0xE8)(self);
}

typedef igU32 (*VFour)(void*, igU32, igU32, igU32, igU32);
typedef void (*VVoid)(void*);
typedef void (*VPtrVal)(void*, void*);

static void addRef(void* o) {
    *(igS32*)((char*)o + 4) += 1;
}

static void dropRef(void* o) {
    igS32* rc = (igS32*)((char*)o + 4);
    *rc -= 1;
    if (!(*rc & 0x7FFFFF)) {
        fn_800590E4((igObject*)o);
    }
}

/* Builds a fresh state object, copies the shared refs and tables into this one and
 * retires the temporary. Returns the word from the temporary's slot 0x54. */
extern "C" igU32 fn_800D93E0(void* self, igU32 a2, igU32 a3, igU32 a4, igU32 a5) {
    void* tmp = fn_800D99AC(fn_8005A8B4(self));
    void* old = FIELD(self, 0x18);
    if (old != 0) {
        addRef(old);
    }
    if (FIELD(tmp, 0x18) != 0) {
        dropRef(FIELD(tmp, 0x18));
    }
    FIELD(tmp, 0x18) = old;
    igU32 r31 = VFN(VFour, tmp, 0x54)(tmp, a2, a3, a4, a5);

    igU32 n = *(igU32*)((char*)self + 0xC);
    igU32 count = (n < a3) ? n : a3;
    igU32 sp8 = 0;
    fn_800DE698(&sp8, a2, VFN(VFlags, self, 0x58)(self));
    igU32 spC = sp8;
    for (igU32 i = 0; i < count; i++) {
        fn_800D84C8(tmp, (igS32)i, self, (igS32)i, &spC);
    }
    VFN(VVoid, tmp, 0xB0)(tmp);
    VFN(VPtrVal, tmp, 0x44)(tmp, lbl_8023AD18);
    VFN(VPtrVal, self, 0x44)(self, lbl_8023AD18);

    fn_800D8F78(self);
    fn_8004B2E0(FIELD(self, 8));
    *(igU32*)((char*)self + 0xC) = a3;
    FIELD(self, 8) = FIELD(tmp, 8);
    FIELD(self, 0x20) = FIELD(tmp, 0x20);
    FIELD(self, 0x24) = FIELD(tmp, 0x24);
    FIELD(self, 0x28) = FIELD(tmp, 0x28);
    FIELD(self, 0x1C) = FIELD(tmp, 0x1C);

    void* shared = FIELD(tmp, 0x18);
    if (shared != 0) {
        addRef(shared);
    }
    if (FIELD(self, 0x18) != 0) {
        dropRef(FIELD(self, 0x18));
    }
    FIELD(self, 0x18) = shared;

    *(igU32*)((char*)tmp + 0xC) = 0;
    FIELD(tmp, 8) = 0;
    FIELD(tmp, 0x20) = 0;
    FIELD(tmp, 0x24) = 0;
    FIELD(tmp, 0x28) = 0;
    *(igU32*)((char*)tmp + 0x1C) = 0;

    VFN(VPtrVal, self, 0x48)(self, lbl_8023AD18);
    VFN(VVoid, self, 0xE0)(self);
    if (tmp != 0) {
        dropRef(tmp);
    }
    return r31;
}
