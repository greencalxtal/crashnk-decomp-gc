// Engine unit .text 0x8006C338..0x8006C5D8: one class registration and the
// destroy/resize pair of a string-pointer array backed by the interned-string
// pool (3 functions). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_80233B10;
extern void* lbl_802333A8;   /* interned-string pool, created on first use */
extern char lbl_801FC858[];   /* registration data of this class */

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
char* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80071A18(char* field, igS32 value);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);

void* fn_80046988(igS32 size);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, igS32 value);

void fn_80058A5C(void* self);
void fn_800282F4(void* self, igS32 count, igS32 size);
void* memset(void* dst, int value, unsigned long size);
}

static inline void ensurePool() {
    if (lbl_802333A8 == 0) {
        void* pool = fn_80046988(0x10);
        if (pool)
            pool = fn_8004679C(pool);
        lbl_802333A8 = pool;
    }
}

static inline void releaseString(char* p) {
    if (p) {
        igStringHeader* h = (igStringHeader*)(p - 8);
        if (--h->count == 0)
            fn_8006BD54(h->block, h);
    }
}

extern "C" void fn_8006C338() {
    igMetaObject* meta = lbl_80233B10;
    char* base = lbl_801FC858;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 3);
    char* field = fn_80056674(meta, n);
    field[0x26] = 0;
    fn_80071A18(fn_80056674(meta, n + 1), 0x4000);
    fn_80071A18(fn_80056674(meta, n + 2), 0x400);
    fn_80056738(meta, base + 0x48, base + 0x54, base + 0x60, n);
}

/* Releases every string of the array and clears its count. */
extern "C" void fn_8006C3EC(void* self) {
    igS32 count = *(igS32*)((char*)self + 8);
    for (igS32 i = 0; i < count; i++) {
        ensurePool();
        char* interned = fn_800468DC(lbl_802333A8, 0);
        char** slot = (char**)(*(char**)((char*)self + 0x10) + i * 4);
        releaseString(*slot);
        *slot = interned;
    }
    *(igS32*)((char*)self + 8) = 0;
    fn_80058A5C(self);
}

/* Resizes the array: shrinks release the dropped strings, growth zeroes the
 * new region after the capacity check. */
extern "C" void fn_8006C4C0(void* self, igS32 newCount) {
    igS32 oldCount = *(igS32*)((char*)self + 8);
    if (newCount <= oldCount) {
        for (igS32 i = newCount; i < oldCount; i++) {
            ensurePool();
            char* interned = fn_800468DC(lbl_802333A8, 0);
            char** slot = (char**)(*(char**)((char*)self + 0x10) + i * 4);
            releaseString(*slot);
            *slot = interned;
        }
        *(igS32*)((char*)self + 8) = newCount;
    } else {
        if (newCount >= 0) {
            if (newCount <= *(igS32*)((char*)self + 0xC))
                *(igS32*)((char*)self + 8) = newCount;
            else
                fn_800282F4(self, newCount, 4);
        }
        memset(*(char**)((char*)self + 0x10) + oldCount * 4, 0,
               (newCount - oldCount) * 4);
    }
}
