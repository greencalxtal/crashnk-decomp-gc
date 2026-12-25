// ig unit .text 0x8001FB90-0x80020074
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
void fn_800282F4(void* array, igS32 count, igS32 elementSize);
void fn_8001F758(void* self, void* value);
void* fn_8005A8B4(void* self);
void* fn_8002642C(void* pool);
extern igS32 lbl_801F1050;
}

struct List {
    igU8 _00[8];
    igS32 count;     // 8
    igS32 capacity;  // C
    igU32* data;     // 10
};

struct HashArray {
    igU8 _00[4];
    igU32 refCount;  // 4
    igS32 count;     // 8
    igS32 capacity;  // C
    igS32* slots;    // 10
};

struct StringTable {
    void** vtable;    // 0
    igU8 _04[0xC];
    List* list;       // 10
    HashArray* hash;  // 14
};

typedef igS32 (*HashFn)(StringTable*, const igU32*);
typedef igU8 (*InsertFn)(StringTable*, const igU32*, igS32);
typedef void (*GrowFn)(StringTable*, igS32);

#pragma auto_inline off

// Retail order: the smaller word compares as 1.
static inline int compare(const igU32* a, const igU32* b) {
    while (*a != 0 && *b != 0 && *a == *b) {
        a++;
        b++;
    }
    if (*a < *b)
        return 1;
    if (*a > *b)
        return -1;
    return 0;
}

static inline igS32 length(const igU32* s) {
    igS32 n = 0;
    while (s[n] != 0)
        n++;
    return n;
}

// Returns the word offset of the key in the table, or -1.
extern "C" igS32 fn_8001FB90(StringTable* self, const igU32* key) {
    if (self->hash && self->hash->count != 0) {
        igS32 idx = ((HashFn)self->vtable[0x68 / 4])(self, key);
        HashArray* h = self->hash;
        igS32 count = h->count;
        igS32 tries = 0;
        do {
            igS32 offset = h->slots[idx];
            if (offset == -1)
                return -1;
            if (compare(self->list->data + offset, key) == 0)
                return offset;
            if (++idx >= count)
                idx = 0;
        } while (++tries < count);
        return -1;
    }
    List* list = self->list;
    igU32* data = list->data;
    igU32* end = data + list->count;
    for (igU32* p = data; p < end; p += length(p) + 1) {
        if (compare(key, p) == 0)
            return p - data;
    }
    return -1;
}

// Sum of the words modulo the hash size.
extern "C" igU32 fn_8001FD70(StringTable* self, const igU32* str) {
    igU32 sum = 0;
    HashArray* h = self->hash;
    igS32 size = h ? h->count : 0;
    if (str && h && size != 0) {
        while (*str != 0)
            sum += *str++;
        return sum % (igU32)size;
    }
    return 0;
}

// Linear-probe insert; grows the hash and fails when half of it is probed.
extern "C" igU8 fn_8001FDD8(StringTable* self, const igU32* key, igS32 offset) {
    igS32 count = self->hash->count;
    igS32 tries = 0;
    igS32 half = count / 2;
    if (count == 0)
        return 1;
    igS32 idx = ((HashFn)self->vtable[0x68 / 4])(self, key);
    HashArray* h = self->hash;
    do {
        if (h->slots[idx] == -1) {
            if (h->count != 0 && idx >= 0 && idx < h->count)
                h->slots[idx] = offset;
            return 1;
        }
        if (++idx >= count)
            idx = 0;
    } while (++tries < half);
    ((GrowFn)self->vtable[0x70 / 4])(self, count * 2);
    return 0;
}

static inline void releaseHash(HashArray* h) {
    if (h) {
        h->refCount--;
        if ((h->refCount & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)h);
    }
}

// Sets the hash size (0 drops the hash) and reinserts every string.
extern "C" void fn_8001FEB4(StringTable* self, igS32 n) {
    fn_8001F758(self, (void*)n);
    if (n != 0) {
        if (!self->hash) {
            void* pool = fn_8005A8B4(self);
            releaseHash(self->hash);
            self->hash = (HashArray*)fn_8002642C(pool);
        }
        if (n >= self->hash->count)
            fn_800281F0(self->hash, n, 4);
        HashArray* h = self->hash;
        if (n >= 0) {
            if (n <= h->capacity)
                h->count = n;
            else
                fn_800282F4(h, n, 4);
        }
        h = self->hash;
        igS32 count = h->count;
        for (igS32 i = 0; i < count; i++)
            h->slots[i] = lbl_801F1050;
        List* list = self->list;
        igU32* data = list->data;
        igU32* end = data + list->count;
        for (igU32* p = data; p < end; p += length(p) + 1) {
            if (!((InsertFn)self->vtable[0x6C / 4])(self, p, p - data))
                break;
        }
    } else if (self->hash) {
        releaseHash(self->hash);
        self->hash = 0;
    }
}
