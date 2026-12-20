// Engine unit .text 0x800281F0..0x80028AD4: growable array ("data list")
// helpers (14 functions). Layout: vtable at 0, count at 8, capacity at 0xC,
// element storage at 0x10. fn_800281F0 reallocates the storage, fn_800282F4
// grows the capacity (doubling up to 0x400, then +0x400), fn_8002836C /
// fn_80028424 insert and fn_800284A4 removes elements of a given byte size;
// the 4-byte (pointer list) variants are fn_80028604..fn_800288A4; the rest
// are binary and linear searches through a comparator callback.
// Every call's arguments were traced in the asm. fn_80053480 writes the new
// storage pointer into the list itself (its result buffer at sp+8 is never
// read back).
#include "ig/ig_object.h"

// The list helpers call each other out of line.
#pragma auto_inline off

extern "C" {
void* memcpy(void* dst, const void* src, igU32 n);
void* memmove(void* dst, const void* src, igU32 n);
}

class igDataList : public igObject {
public:
    igS32 count; // 8
    igS32 cap;   // 0xC
    char* data;  // 0x10
};

struct igPoolInfo {
    igU8 _00[0x12];
    igS16 poolIndex;  // 0x12
};

// Slot 0x58 of the vtable: size of one allocation unit (slots 0x50/0x54 unused here).
class igSizeObj : public igObject {
public:
    virtual void vf17();
    virtual void vf18();
    virtual igU32 getUnit();
};

struct igPoolEntry {
    igU8 _00[0x3C];
    igSizeObj* sizer; // 0x3C
};

typedef igS32 (*CompareFn)(void* element, void* key);

extern "C" {
extern igPoolInfo* lbl_80232B5C;
void fn_8005A814(void* self, void* block);
void* fn_80056674(igMetaObject* pools, igS16 index);
void* fn_8005A8B4(void* self);
void fn_80053480(void* out, void* entry, void* self, igU32 bytes, void* pool);
void fn_800282F4(igDataList* self, igS32 need, igS32 elemSize);
}

// Reallocate to `cap` elements of `elemSize` bytes, keeping the old contents.
extern "C" void fn_800281F0(void* list, igS32 cap, igS32 elemSize) {
    igDataList* self = (igDataList*)list;
    if (cap == 0) {
        fn_8005A814(self, self->data);
        self->data = 0;
    } else {
        char* old = self->data;
        igS32 idx = lbl_80232B5C->poolIndex;
        igMetaObject* pools = self->getMeta();
        igPoolEntry* entry = (igPoolEntry*)fn_80056674(pools, (igS16)idx);
        igSizeObj* sizer = entry->sizer;
        void* pool = fn_8005A8B4(self);
        igU32 unit = sizer->getUnit() & 0xFFFF;
        igU32 out[2];
        fn_80053480(out, entry, self, (igU32)(cap * elemSize) / unit, pool);
        if (old != 0) {
            igS32 n = cap;
            if (self->cap < cap)
                n = self->cap;
            memcpy(self->data, old, n * elemSize);
            fn_8005A814(self, old);
        }
    }
    self->cap = cap;
}

// Grow so that at least `need` elements fit, then set the count.
static inline igS32 igMax(igS32 a, igS32 b) { return a > b ? a : b; }
extern "C" void fn_800282F4(igDataList* self, igS32 need, igS32 elemSize) {
    igS32 cap = igMax(self->cap, 4);
    while (cap < need) {
        if (cap < 0x400)
            cap *= 2;
        else
            cap += 0x400;
    }
    fn_800281F0(self, cap, elemSize);
    self->count = need;
}

// Insert `n` elements from `src` at index `idx`.
extern "C" void fn_8002836C(igDataList* self, igS32 idx, igS32 n, void* src, igS32 es) {
    if (idx >= 0) {
        igS32 old = self->count;
        if (idx <= old && n >= 0 && n != 0) {
            igS32 total = old + n;
            if (total <= self->cap)
                self->count = total;
            else
                fn_800282F4(self, total, es);
            char* p = self->data + idx * es;
            igS32 bytes = n * es;
            igS32 tail = old - idx;
            char* dst = p + bytes;
            if (tail != 0)
                memmove(dst, p, tail * es);
            memcpy(p, src, bytes);
        }
    }
}

// Append `n` elements from `src`.
extern "C" void fn_80028424(igDataList* self, igS32 n, void* src, igS32 es) {
    if (n >= 0 && n != 0) {
        igS32 old = self->count;
        igS32 total = old + n;
        if (total <= self->cap)
            self->count = total;
        else
            fn_800282F4(self, total, es);
        memcpy(self->data + old * es, src, n * es);
    }
}

// Remove the element at `idx`.
extern "C" void fn_800284A4(igDataList* self, igS32 idx, igS32 es) {
    igS32 count = self->count;
    if (count > 0 && idx >= 0 && idx < count) {
        if (idx != count - 1) {
            char* p = self->data + idx * es;
            memmove(p, p + es, es * (count - (idx + 1)));
        }
        self->count--;
    }
}

// Binary search for `key`; the comparator gets (element, key). -1 if absent.
extern "C" igS32 fn_80028528(igDataList* self, void* key, CompareFn cmp, igS32 es) {
    igS32 lo = 0;
    igS32 hi = self->count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igS32 r = cmp(self->data + es * mid, key);
        if (r < 0)
            lo = mid + 1;
        else if (r > 0)
            hi = mid - 1;
        else
            return mid;
    }
    if (self->count == 0)
        return -1;
    return cmp(self->data + es * lo, key) == 0 ? lo : -1;
}

// Push one 4-byte element.
extern "C" void fn_80028604(igDataList* self, void* value) {
    igS32 n = self->count;
    fn_800282F4(self, n + 1, 4);
    ((void**)self->data)[n] = value;
}

// Linear search from `start`; the comparator gets (&element, key).
extern "C" igS32 fn_80028654(igDataList* self, void* key, CompareFn cmp, igS32 start) {
    void** p = (void**)self->data + start;
    igS32 count = self->count;
    while (start < count) {
        if (cmp(p, key) == 0)
            return start;
        start++;
        p++;
    }
    return -1;
}

// Insert `n` 4-byte elements at `idx`.
extern "C" void fn_800286D8(igDataList* self, igS32 idx, igS32 n, void* src) {
    if (idx >= 0) {
        igS32 old = self->count;
        if (idx <= old && n >= 0 && n != 0) {
            igS32 total = old + n;
            if (total <= self->cap)
                self->count = total;
            else
                fn_800282F4(self, total, 4);
            char* p = self->data + idx * 4;
            igS32 bytes = n * 4;
            igS32 tail = old - idx;
            char* dst = p + bytes;
            if (tail != 0)
                memmove(dst, p, tail * 4);
            memcpy(p, src, bytes);
        }
    }
}

// Append `n` 4-byte elements.
extern "C" void fn_8002878C(igDataList* self, igS32 n, void* src) {
    if (n >= 0 && n != 0) {
        igS32 old = self->count;
        igS32 total = old + n;
        if (total <= self->cap)
            self->count = total;
        else
            fn_800282F4(self, total, 4);
        memcpy(self->data + old * 4, src, n * 4);
    }
}

// Remove `n` 4-byte elements starting at `idx`.
extern "C" void fn_80028808(igDataList* self, igS32 idx, igS32 n) {
    igS32 count = self->count;
    if (count > 0 && idx >= 0 && idx < count && n >= 0 && idx + n <= count && n != 0) {
        igS32 tail = count - (idx + n);
        if (tail > 0) {
            char* p = self->data + idx * 4;
            memmove(p, p + n * 4, tail * 4);
        }
        self->count = count - n;
    }
}

// Remove the 4-byte element at `idx`.
extern "C" void fn_800288A4(igDataList* self, igS32 idx) {
    igS32 count = self->count;
    if (count > 0 && idx >= 0 && idx < count) {
        if (idx != count - 1) {
            char* p = self->data + idx * 4;
            memmove(p, p + 4, (count - (idx + 1)) * 4);
        }
        self->count--;
    }
}

// Binary search of a 4-byte element list; the comparator gets (&element, key).
extern "C" igS32 fn_80028924(igDataList* self, void* key, CompareFn cmp) {
    igS32 lo = 0;
    igS32 hi = self->count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igS32 r = cmp(self->data + mid * 4, key);
        if (r < 0)
            lo = mid + 1;
        else if (r > 0)
            hi = mid - 1;
        else
            return mid;
    }
    if (self->count == 0)
        return -1;
    return cmp(self->data + lo * 4, key) == 0 ? lo : -1;
}

// Same search, but returns the insertion index when the key is absent.
extern "C" igS32 fn_800289FC(igDataList* self, void* key, CompareFn cmp) {
    igS32 lo = 0;
    igS32 hi = self->count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        igS32 r = cmp(self->data + mid * 4, key);
        if (r < 0)
            lo = mid + 1;
        else if (r > 0)
            hi = mid - 1;
        else
            return mid;
    }
    if (self->count == 0)
        return 0;
    return cmp(self->data + lo * 4, key) >= 0 ? lo : lo + 1;
}
