// Engine unit .text 0x8016A3A0..0x8016A450: three small helpers, each reading
// the list object at self+8 (fn_8016A3A0, fn_8016A3C8) or searching its
// pointer array (fn_8016A3F4). Retail: fn_8016A3A0, fn_8016A3C8, fn_8016A3F4.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" void fn_80028DC8(void* obj, igU32 a, igS32 flag);
extern "C" void fn_8002943C(void* out, void* obj, igU32 a);

extern "C" void fn_8016A3A0(void* self, igU32 a1) {
    fn_80028DC8(*(void**)((char*)self + 0x8), a1, 1);
}

extern "C" void fn_8016A3C8(void* self, igU32 a1) {
    igU32 tmp[2];  // out-parameter, the result is not read back (retail)
    fn_8002943C(tmp, *(void**)((char*)self + 0x8), a1);
}

/* Returns 1 when `key` is in the pointer array of self->8->8 (count at +8,
 * items at +0x10), 0 otherwise. */
extern "C" igS32 fn_8016A3F4(void* self, void* key) {
    char* list = *(char**)(*(char**)((char*)self + 0x8) + 0x8);
    igS32 n = *(igS32*)(list + 0x8);
    void** items = *(void***)(list + 0x10);
    igS32 i = 0;
    for (; i < n; i++) {
        if (items[i] == key)
            break;
    }
    return i < n;
}
