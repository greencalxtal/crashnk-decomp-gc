// Engine unit .text 0x80087A38..0x80087B10: binary search of a key in a sorted
// pointer array (returning the found index or its insertion point) and the
// static initializer of the cached global object (2 functions).
// Reconstructed from the retail disassembly. Flags: cflags_engine in
// configure.py (GC/2.7).

#include "ig/ig_object.h"

/* Sorted container: element count at +8, storage at +0x10. */
struct Sorted {
    igU8 _00[8];
    igS32 count;    // 0x08
    igU8 _0C[4];
    void** items;   // 0x10
};

extern "C" igS32 fn_80087A38(Sorted* self, void** key) {
    igS32 count = self->count;
    igS32 lo = 0;
    igS32 hi = count - 1;
    while (lo < hi) {
        igS32 mid = (lo + hi) >> 1;
        void* item = self->items[mid];
        if (item < *key)
            lo = mid + 1;
        else if (item > *key)
            hi = mid - 1;
        else
            return mid;
    }
    if (count == 0)
        return 0;
    if (self->items[lo] >= *key)
        return lo;
    return lo + 1;
}

extern "C" {
extern igObject* lbl_802392A4;
extern void* lbl_80239298;
void fn_80087B10(igObject*);
void __register_global_object(void*, void*, void*);
}

extern "C" void fn_80087AC0();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_80087AC0;
#pragma force_active off

extern "C" void fn_80087AC0() {
    lbl_802392A4 = 0;
    __register_global_object(&lbl_802392A4, (void*)fn_80087B10, &lbl_80239298);
}
