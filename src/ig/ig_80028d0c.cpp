// Engine unit .text 0x80028D0C..0x80029928 (11 functions): the meta field
// registration, the sorted set of object references kept in the two lists at
// +0x8 and +0x10 of the owner, and the string table of the refcounted buffers.
// Literal translation of the retail asm with the list layout used throughout
// this unit: count at +0x8, capacity at +0xC, items at +0x10 (4-byte words, or
// 8-byte pairs for the (key, value) list at +0xC). Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Retail reads that the asm does not pass in C: fn_80028D0C's call to
// fn_80056B18 gets an unrelated r4 (the high half of a lis) that the callee
// ignores, so it is called with the meta object only.

#include "ig/ig_types.h"

// Out-of-line calls: the list helpers must not be inlined into the functions that use them.
#pragma auto_inline off

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define LCOUNT(l) FLD(igS32, l, 8)
#define LCAP(l) FLD(igS32, l, 0xC)
#define LWORDS(l) ((igU32*)FLD(igU8*, l, 0x10))

extern "C" {
void* fn_800254E0(void* pool);
void* fn_8005A8B4(void* self);
void* fn_8005C2D4(void* owner);
void fn_8005BA54(void* list, igU32 value);
void fn_8005B9F8(void* list, void* value);
void fn_8005BE88(void* list, void* value);
void fn_8005BC74(void** out, void* list, void* child, igS32 start);
void fn_800282F4(void* vec, igS32 n, igS32 elem);
void fn_800284A4(void* vec, igS32 index, igS32 elem);
void fn_800286D8(void* container, igS32 index, igS32 count, void* ref);
void fn_8002878C(void* list, igS32 count, void* source);
void fn_800288A4(void* list, igS32 index);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void fn_8006C4C0(void* object, igS32 count);
void fn_80059028(void* self);
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __dl__8igObjectFPv(void* object);
void fn_80055B50(void* self);
void fn_80071258(void);
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
igU32 fn_80046988(igS32 size);
igU32 fn_8004679C(igU32 memory);
void* fn_800468DC(void* pool, const char* text);
void fn_80028DC8(void* self, igU32 key, igU32 flag);
void fn_800290BC(void* self);
void fn_80028F98(void* self);
void fn_800296AC(void* table, igU32* src);
extern void* lbl_80232B50;
extern igU32 lbl_80233D1C;
extern igU32 lbl_802333A8;
extern igU32 lbl_802339D8;
extern igU32 lbl_802339DC;
extern void* lbl_802329D0;
extern char lbl_801F2BF8[];
extern char lbl_801F1534[];
extern char lbl_801F2C80[];
extern char lbl_801F9E10[];
}

// Refcount at +4 of a referenced object, freed through fn_800590E4 when its low 23 bits reach 0.
static void releaseObj(void* p) {
    if (p) {
        FLD(igU32, p, 4) -= 1;
        if (!(FLD(igU32, p, 4) & 0x7FFFFF))
            fn_800590E4(p);
    }
}

// String buffer: the block pointer at p-8, the count at p-4; freed through fn_8006BD54 at 0.
static void releaseBuf(void* p) {
    void* hdr = (igU8*)p - 8;
    FLD(igU32, hdr, 4) -= 1;
    if (FLD(igU32, hdr, 4) == 0)
        fn_8006BD54(FLD(void*, hdr, 0), hdr);
}

// Linear search for an exact word; returns its index or -1.
static igS32 findWord(void* list, igU32 v) {
    igS32 n = LCOUNT(list);
    for (igS32 i = 0; i < n; i++)
        if (LWORDS(list)[i] == v)
            return i;
    return -1;
}

// Lower bound on a sorted word list; an exact hit returns its own index.
static igS32 lowerBound(void* list, const volatile igU32& key) { // retail reads the key only when used
    igS32 n = LCOUNT(list);
    igS32 lo = 0, hi = n - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        if (LWORDS(list)[mid] < key)
            lo = mid + 1;
        else if (LWORDS(list)[mid] > key)
            hi = mid - 1;
        else
            return mid;
    }
    if (n == 0)
        return 0;
    return LWORDS(list)[lo] >= key ? lo : lo + 1;
}

// Exact search in a sorted word list (used by the sweep of fn_800290BC); -1 when absent.
static igS32 findSorted(void* list, igU32 key) {
    igS32 n = LCOUNT(list);
    igS32 lo = 0, hi = n - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igU32 v = LWORDS(list)[mid];
        if (v < key) {
            lo = mid + 1;
        } else if (v == key) {
            return mid;
        } else {
            hi = mid - 1;
        }
    }
    if (n == 0)
        return -1;
    return LWORDS(list)[lo] == key ? lo : -1;
}

// Inserts *key into the sorted list unless it is already there.
static void insertSorted(void* list, igU32* key) {
    igS32 idx = lowerBound(list, *key);
    if (!(idx != LCOUNT(list) && LWORDS(list)[idx] == *key))
        fn_800286D8(list, idx, 1, key);
}

extern "C" void fn_80028D0C(void) {
    void* meta = lbl_80232B50;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, lbl_801F2BF8 + 0xC, 3);
    void* obj = fn_80056674(meta, idx + 2);
    if (!lbl_80233D1C)
        fn_80071258();
    FLD(igU32, obj, 0x3C) = lbl_80233D1C;
    FLD(igU8, obj, 0x35) = 1;
    FLD(igU8, obj, 0x40) = 1;
    FLD(igU8, obj, 0x41) = 1;
    fn_80056738(meta, lbl_801F2BF8 + 0x34, lbl_801F2BF8 + 0x40, lbl_801F2BF8 + 0x4C, idx);
}

// Adds or removes the key in the owner's two lists (self+0x10 holds the indices
// of the keys, self+0x8 the referenced objects). flag != 0 selects the insert
// helper used when the key is new.
extern "C" void fn_80028DC8(void* self, igU32 key, igU32 flag) {
    void* P = FLD(void*, self, 0x10);
    igS32 r9 = findWord(P, key);
    if (r9 < 0) {
        if (flag & 0xFF)
            fn_8005BE88(FLD(void*, self, 8), (void*)key);
        else
            fn_8005B9F8(FLD(void*, self, 8), (void*)key);
        return;
    }
    void* L = FLD(void*, self, 8);
    igS32 a = 0, j = 0;
    while (j < LCOUNT(L)) {
        igU32 r10 = LWORDS(L)[j];
        if ((flag & 0xFF) && r10 == key)
            return;
        while (a < r9 && r10 != LWORDS(P)[a])
            a++;
        if (a >= r9) {
            igU32 local = key;
            if (key)
                FLD(igU32, key, 4) += 1;
            fn_800286D8(L, j, 1, &local);
            return;
        }
        j++;
    }
    fn_8005B9F8(L, (void*)key);
}

// Appends the pair (a, b) to the (key, value) list at self+0xC and rebuilds.
extern "C" void fn_80028F0C(void* self, igU32 a, igU32 b) {
    void* Q = FLD(void*, self, 0xC);
    igS32 n = LCOUNT(Q);
    if (n < LCAP(Q))
        FLD(igS32, Q, 8) = n + 1;
    else
        fn_800282F4(Q, n + 1, 8);
    igU8* e = FLD(igU8*, Q, 0x10) + n * 8;
    FLD(igU32, e, 0) = a;
    FLD(igU32, e, 4) = b;
    fn_800290BC(self);
    fn_80028F98(self);
}

// Clears the owner's object list (releasing its entries) and reinserts the
// keys of the set returned by fn_8005C2D4.
extern "C" void fn_80028F98(void* self) {
    void* W = fn_8005C2D4(fn_8005A8B4(self));
    void* L = FLD(void*, self, 8);
    fn_8005BA54(W, (igU32)L);
    igS32 n = LCOUNT(L);
    for (igS32 i = 0; i < n; i++) {
        void* p = (void*)LWORDS(L)[i];
        if (p)
            releaseObj(p);
    }
    n = LCOUNT(L);
    for (igS32 i = 0; i < n; i++)
        LWORDS(L)[i] = 0;
    FLD(igS32, L, 8) = 0;
    for (igS32 k = 0; k < LCOUNT(W); k++)
        fn_80028DC8(self, LWORDS(W)[k], 0);
    if (W)
        releaseObj(W);
}

// Rebuilds the owner's index list from the (key, value) pairs of self+0xC: the
// keys are merged into a sorted set X, then the set Z is swept against X and
// the owner's list P until X is empty.
extern "C" void fn_800290BC(void* self) {
    FLD(igU8, self, 0x18) = 0;
    FLD(igS32, FLD(void*, self, 0x10), 8) = 0;
    void* X = fn_800254E0(fn_8005A8B4(self));
    void* Q = FLD(void*, self, 0xC);
    igS32 nQ = LCOUNT(Q);
    igU8* qd = FLD(igU8*, Q, 0x10);
    for (igS32 k = 0; k < nQ; k++) {
        igU32* e = (igU32*)(qd + k * 8);
        insertSorted(X, &e[0]);
        insertSorted(X, &e[1]);
    }
    void* Z = fn_800254E0(fn_8005A8B4(self));
    while (LCOUNT(X) > 0) {
        FLD(igS32, Z, 8) = 0;
        fn_8002878C(Z, LCOUNT(X), FLD(void*, X, 0x10));
        for (igS32 k = 0; k < nQ; k++) {
            igU32* e = (igU32*)(qd + k * 8);
            if (findWord(FLD(void*, self, 0x10), e[0]) >= 0)
                continue;
            igS32 j = findWord(Z, e[1]);
            if (j >= 0)
                fn_800288A4(Z, j);
        }
        if (LCOUNT(Z) == 0) {
            FLD(igU8, self, 0x18) = 1;
            igS32 n = LCOUNT(Z);
            if (n < LCAP(Z))
                FLD(igS32, Z, 8) = n + 1;
            else
                fn_800282F4(Z, n + 1, 4);
            LWORDS(Z)[n] = LWORDS(X)[0];
        }
        igS32 nZ = LCOUNT(Z);
        for (igS32 k = 0; k < nZ; k++) {
            igS32 idx = findSorted(X, LWORDS(Z)[k]);
            if (idx >= 0)
                fn_800288A4(X, idx);
        }
        fn_8002878C(FLD(void*, self, 0x10), LCOUNT(Z), FLD(void*, Z, 0x10));
    }
    if (Z)
        releaseObj(Z);
    if (X)
        releaseObj(X);
}

extern "C" void fn_8002943C(void** out, void* obj, void* child) {
    fn_8005BC74(out, FLD(void*, obj, 8), child, 0);
}

// Removes the (a, b) pair from the list at self+0xC and stores the result word
// (success or failure) at *out.
extern "C" void fn_80029470(igU32* out, void* self, igU32 a, igU32 b) {
    void* Q = FLD(void*, self, 0xC);
    igS32 found = -1;
    igS32 n = LCOUNT(Q);
    for (igS32 i = 0; i < n; i++) {
        igU32* e = (igU32*)(FLD(igU8*, Q, 0x10) + i * 8);
        if (a == e[0] && b == e[1]) {
            found = i;
            break;
        }
    }
    igU32 result;
    if (found >= 0) {
        fn_800284A4(Q, found, 8);
        result = lbl_802339D8;
    } else {
        result = lbl_802339DC;
    }
    if (FLD(igU8, self, 0x18)) {
        fn_800290BC(self);
        fn_80028F98(self);
    }
    *out = result;
}

// Removes every entry of the (key, value) list at self+0xC that holds the key.
extern "C" void fn_8002954C(void* self, igU32 key) {
    for (igS32 i = LCOUNT(FLD(void*, self, 0xC)) - 1; i >= 0; i--) {
        void* Q = FLD(void*, self, 0xC);
        igU32* e = (igU32*)(FLD(igU8*, Q, 0x10) + i * 8);
        if (e[0] == key || e[1] == key)
            fn_800284A4(Q, i, 8);
    }
    if (FLD(igU8, self, 0x18)) {
        fn_800290BC(self);
        fn_80028F98(self);
    }
}

// Interns the string (lazily creating the string pool) and stores it in the
// string table of the owner at self+0x14.
extern "C" void fn_800295F0(void* self, const char* name) {
    igU32 tmp;
    if (!name) {
        tmp = 0;
    } else {
        if (!lbl_802333A8) {
            igU32 v = fn_80046988(0x10);
            if (v)
                v = fn_8004679C(v);
            lbl_802333A8 = v;
        }
        tmp = (igU32)fn_800468DC((void*)lbl_802333A8, name);
    }
    fn_800296AC(FLD(void*, self, 0x14), &tmp);
    if (tmp)
        releaseBuf((void*)tmp);
}

// Stores *src in the table slot past the end, keeping the reference counts of
// the old and new strings.
extern "C" void fn_800296AC(void* table, igU32* src) {
    igS32 n = LCOUNT(table);
    fn_8006C4C0(table, n + 1);
    igU32 v = *src;
    if (v)
        FLD(igU32, v, -4) += 1;
    igU32* data = (igU32*)FLD(igU8*, table, 0x10);
    igU32 old = data[n];
    if (old)
        releaseBuf((void*)old);
    data[n] = *src;
}

extern "C" igS32 fn_8002973C(void* list, igU32* key, igS32 start) {
    for (igS32 i = start; i < LCOUNT(list); i++)
        if (LWORDS(list)[i] == *key)
            return i;
    return -1;
}

extern "C" igS32 fn_80029784(void* list, igU32* key) {
    return lowerBound(list, *key);
}

// Creates the 0x38-byte object (the vtable is set in its two forms), releases
// its members and frees it. Returns the word at the context offset 0x390 of
// the object. Retail loads *(0 + off) before testing the allocation for null;
// that value is never used here and the null path returns 0 instead.
extern "C" void* fn_8002980C(void) {
    void* obj = __nw__8igObjectFUlP12igMemoryPool(0x38, 0);
    if (obj) {
        fn_80055B50(obj);
        FLD(void*, obj, 0) = lbl_801F1534;
        FLD(igU32, obj, 0x34) = 0;
        FLD(void*, obj, 0) = lbl_801F2C80;
    }
    igS32 off = FLD(igS32, lbl_802329D0, 0x390);
    void* r30 = FLD(void*, obj, off); // retail loads before the null test
    if (!obj)
        return r30;
    FLD(void*, obj, 0) = lbl_801F2C80;
    FLD(void*, obj, 0) = lbl_801F1534;
    if (FLD(void*, obj, 0x34))
        releaseObj(FLD(void*, obj, 0x34));
    FLD(void*, obj, 0) = lbl_801F9E10;
    if (FLD(void*, obj, 0xC))
        releaseBuf(FLD(void*, obj, 0xC));
    __dl__8igObjectFPv(obj);
    return r30;
}
