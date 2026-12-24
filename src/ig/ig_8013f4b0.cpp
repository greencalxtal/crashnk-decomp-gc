// fn_8013F4B0: default-value factory of the 0x9CC-byte random number object.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
extern char lbl_8021E71C[];
extern char lbl_8021E678[];
}

extern "C" igU32 fn_8013F4B0() {
    char* p = (char*)__nw__8igObjectFUlP12igMemoryPool(0x9CC, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)p = lbl_8021E71C;
        *(void**)p = lbl_8021E678;
    }
    igU32 value = *(igU32*)(p + lbl_802329D0->_390);
    __dl__8igObjectFPv(p);
    return value;
}
