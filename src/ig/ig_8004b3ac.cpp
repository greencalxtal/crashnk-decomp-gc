// ig unit .text 0x8004B3AC-0x8004B418
// Engine unit: copies an allocated block within its pool.
#include "ig/ig_types.h"

extern "C" {
igU32 fn_8004B34C(void* p);
void* fn_8004B38C(void* ptr);
void* fn_8004B04C(igU32 size, void* pool);
void* memcpy(void*, const void*, unsigned long);
}

extern "C" void* fn_8004B3AC(void* ptr) {
    void* pool = fn_8004B38C(ptr);
    void* result = fn_8004B04C(fn_8004B34C(ptr), pool);
    memcpy(result, ptr, fn_8004B34C(ptr));
    return result;
}
