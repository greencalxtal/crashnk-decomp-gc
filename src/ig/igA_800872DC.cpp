// Engine unit .text 0x800872DC..0x800877DC: find a key in the sorted
// containers of an engine object, or create and register it (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. The two binary searches, the reference-count
// bookkeeping and the final list insert follow the retail code exactly.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* fn_8005A8B4(void* self);                       // owner of a new element
void* fn_8008829C(void* owner);                      // element from the owner
igS32 fn_80087A38(void* container, void** ref);     // index of a new slot
void fn_800286D8(void* container, igS32 index, igS32 count, void** ref);
igU8 fn_8005A1C0(void* element, void* key);           // element matches key?
void fn_8005A998(void** out, void* key, igS32 arg);
void fn_8005B9F8(void* list, void* element);         // append to the list
}

// Growable container: element count at +8, element array at +0x10.
struct Cont {
    igU8 _00[8];
    igS32 count;   // 0x08
    igU8 _0C[4];
    void** items;  // 0x10
};

// Object owning the three containers used here.
struct Owner {
    igU8 _00[8];
    Cont* c08;   // 0x08
    Cont* c0C;   // 0x0C
    Cont* c10;   // 0x10
};

static void addRef(void* p) {
    if (p != 0)
        ++*(igU32*)((char*)p + 4);
}

static void release(void* p) {
    if (p == 0)
        return;
    igU32* count = (igU32*)((char*)p + 4);
    *count = *count - 1;
    if ((*count & 0x7FFFFF) == 0)
        fn_800590E4((igObject*)p);
}

// Virtual slot 0x4C (the key object carries its own reference count).
static void* keyOf(void* p) {
    void** vtable = *(void***)p;
    return ((void* (*)(void*))vtable[0x4C / 4])(p);
}

// Binary search exactly as retail: lower/upper bounds over the sorted array,
// then one equality check at the final lower bound (n == 0 gives -1).
static igS32 search(Cont* c, void* key) {
    igS32 n = c->count;
    igS32 lo = 0;
    igS32 hi = n - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igU32 v = (igU32)c->items[mid];
        if (v < (igU32)key) {
            lo = mid + 1;
        } else if (v > (igU32)key) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (n == 0)
        return -1;
    igU32 v = (igU32)c->items[lo];
    if ((igU32)key < v || (igU32)key > v)
        return -1;
    return lo;
}

extern "C" void fn_800872DC(void** out, Owner* self, void** keyRef) {
    void* key = *keyRef;
    if (key == 0) {
        *out = 0;
        addRef(*out);
        return;
    }
    void* k1 = keyOf(key);
    igS32 i1 = search(self->c0C, k1);
    if (i1 != 0) {
        *out = *keyRef;
        addRef(*out);
        return;
    }
    void* k2 = keyOf(*keyRef);
    Cont* c2 = self->c08;
    igS32 i2 = search(c2, k2);
    void* entry = 0;
    if (i2 == -1) {
        void* owner = fn_8005A8B4(self);
        release(entry);
        entry = fn_8008829C(owner);
        void* keyTmp = k2;
        addRef(keyTmp);
        igS32 index = fn_80087A38(self->c08, &keyTmp);
        void* valTmp = entry;
        addRef(valTmp);
        fn_800286D8(self->c08, index, 1, &keyTmp);
        fn_800286D8(self->c10, index, 1, &valTmp);
    } else {
        void* elem = self->c10->items[i2];
        addRef(elem);
        release(entry);
        entry = elem;
    }

    void* p = entry;
    Cont* pc = (Cont*)p;
    igS32 n = pc->count;
    for (igU32 i = 0; i < (igU32)n; ++i) {
        void* elem = pc->items[i];
        addRef(elem);
        if (elem != 0 && fn_8005A1C0(elem, *keyRef) != 0) {
            *out = elem;
            addRef(*out);
            release(elem);
            release(entry);
            return;
        }
        release(elem);
    }

    void* refA = 0;
    fn_8005A998(&refA, *keyRef, 0);
    void* refB = refA;
    addRef(refB);
    release(refA);
    void* refC = refB;
    addRef(refC);
    fn_8005B9F8(entry, refC);
    *out = refC;
    addRef(*out);
    release(refC);
    release(refB);
    release(entry);
}
