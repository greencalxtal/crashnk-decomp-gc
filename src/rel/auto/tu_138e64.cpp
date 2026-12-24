// REL unit .text 0x138E64..0x138F60: release of a handle to a refcounted sync
// object, and its Lock (vtable 0x78) and Unlock (vtable 0x70) calls.
#include "rel/block_heap.h"

extern "C" {
void fn_800590E4(void* p);
void fn_80006E00(void* p);

// slot is the Heap's +0x14 field holding the sync object pointer.
void fn_1_138EF0(void* slot) {
    u32 ret[2];
    void* obj = *(void**)slot;
    HEAP_VCALL(void (*)(void*, void*, u32), obj, 0x78)(ret, obj, 1);
}

void fn_1_138F28(void* slot) {
    u32 ret[2];
    void* obj = *(void**)slot;
    HEAP_VCALL(void (*)(void*, void*), obj, 0x70)(ret, obj);
}

// Drops one reference; the object is freed when its count's low 23 bits reach 0.
// A positive (signed 16-bit) flag frees the handle too.
void* fn_1_138E64(void** handle, s32 flag) {
    if (handle == 0) return 0;
    u32 ret[2];
    HEAP_VCALL(void (*)(void*, void*), *handle, 0x54)(ret, *handle);
    void* obj = *handle;
    s32 count = *(s32*)((u8*)obj + 4) - 1;
    *(s32*)((u8*)obj + 4) = count;
    if ((count & 0x7FFFFF) == 0) fn_800590E4(obj);
    *handle = 0;
    if ((short)flag > 0) fn_80006E00(handle);
    return handle;
}
}
